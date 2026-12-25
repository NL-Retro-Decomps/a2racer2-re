#!/usr/bin/env python3
"""funcs.py: the function starts of a game's own code (everything in .text before the C library).

usage: funcs.py PROG [--tsv FILE]

A start is any of:
  call    the 16-byte-aligned target of a `call rel32` anywhere in .text
  ptr     a 32-bit value in .rdata/.data that points at a 16-byte-aligned address in the code
          (vtables, function-pointer tables, callbacks), when a function ends or padding stands
          before it (text can look like an address: "ALPHA" for 0x414850)
  imm     an immediate operand (push/mov) in the code that is a 16-byte-aligned code address:
          tables of callbacks filled in code, like the AI state machine's (0x409447),
          found by a linear disassembly of the code
  pad     a 16-byte-aligned address right after 0x90 padding that follows a ret or a jmp:
          VC 5.0 /O2 pads only between functions; not when its first dword is a code address
          (a switch's jump table, 0x404e50)
  ret     a 16-byte-aligned address where a function's ret ends exactly, with no jump before
          it in that function going past it, and not a switch's jump table (a first dword
          that is a code address): no padding was needed (0x43c340, 0x447540)
  entry   the program's entry point, and the first byte of .text
Each function runs to the next start. Writes 'address<TAB>size<TAB>evidence' rows.
"""
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pe import Image, ROOT     # noqa: E402
import libmatch                # noqa: E402

LIBS = os.path.join(ROOT, '.work', 'toolchains', 'vc50', 'lib')


def lib_start(prog):
    found = libmatch.match(prog, os.path.join(LIBS, 'LIBC.LIB'))
    return found[0][0] if found else None


# Microsoft's own data in .text, from DINPUT.LIB: DirectInput's device formats (each a DIDATAFORMAT,
# whose first dwords are its size 0x18 and its objects' size 0x10). They are in the table so that the
# function before them ends in the right place, and load() leaves them out.
DATA = {'spel': (0x43f1d0, 0x43f260, 0x43f540)}


def ends_function(text, i):
    """True when the bytes before offset i are padding or the end of a ret or jmp."""
    return text[i - 1] in (0x90, 0xcc, 0xc3) or text[i - 3] == 0xc2 or text[i - 2] == 0xeb or text[i - 5] == 0xe9


def starts(prog, end=None):
    img = Image(prog)
    tva, text = img.text
    end = end or lib_start(prog)
    ev = {}

    def add(a, why):
        if tva <= a < end:
            ev.setdefault(a, set()).add(why)

    add(tva, 'entry')
    add(img.entry, 'entry')
    for m in re.finditer(b'\xe8', text[:end - tva]):
        i = m.start()
        if i + 5 <= len(text):
            a = tva + i + 5 + struct.unpack_from('<i', text, i + 1)[0]
            # VC 5.0 puts each function on 16 bytes; another target is an e8 inside an instruction or
            # in data (0x432356 is in the middle of 0x432150)
            if a % 16 == 0:
                add(a, 'call')
    for name in ('.rdata', '.data'):
        try:
            _, va, _, data = img.section(name)
        except KeyError:
            continue
        for i in range(0, len(data) - 3, 4):
            v = struct.unpack_from('<I', data, i)[0]
            # after a ret, a jmp or padding only: "ALPHA" in the texture formats' names reads as 0x414850
            if v % 16 == 0 and tva < v < end and ends_function(text, v - tva):
                add(v, 'ptr')
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    o = 0
    code = text[:end - tva]
    imm = re.compile(r'(?:^|, )(0x[0-9a-f]{6,8})$')
    while o < len(code):
        n = 0
        for ins in md.disasm(code[o:], tva + o):
            n = ins.address + ins.size - tva
            if ins.mnemonic in ('push', 'mov'):
                m = imm.search(ins.op_str)
                if m:
                    v = int(m.group(1), 16)
                    if v % 16 == 0:
                        add(v, 'imm')
        o = max(n, o) + 1 if n <= o else n
    for i in range(16, end - tva, 16):
        if text[i - 1] != 0x90:
            continue
        j = i - 1
        while j > i - 16 and text[j] == 0x90:
            j -= 1
        # the byte before the padding ends a ret (c3), ret n (c2 xx xx) or jmp (eb xx / e9 rel32)
        if text[j] == 0xc3 or (j >= 2 and text[j - 2] == 0xc2) or (j >= 1 and text[j - 1] == 0xeb) \
                or (j >= 4 and text[j - 4] == 0xe9) or (j >= 5 and text[j - 5:j - 3] == b'\xff\x25'):
            # not a switch's jump table placed after the function (0x404e50)
            if not tva <= struct.unpack_from('<I', text, i)[0] < end:
                add(tva + i, 'pad')
    # a function that ends exactly on a 16-byte boundary leaves no padding behind it
    for _ in range(2):
        out = sorted(ev)
        for k, a in enumerate(out):
            b = out[k + 1] if k + 1 < len(out) else end
            far = 0
            for ins in md.disasm(code[a - tva:b - tva], a):
                e = ins.address + ins.size
                if ins.mnemonic[0] == 'j' or ins.mnemonic.startswith('loop'):
                    try:
                        far = max(far, int(ins.op_str, 16))
                    except ValueError:
                        pass
                if ins.mnemonic == 'ret' and e % 16 == 0 and e < b and far < e:
                    first = struct.unpack_from('<I', code, e - tva)[0]
                    if not tva <= first < end:
                        add(e, 'ret')
                    far = 0
    for a in DATA.get(prog, ()):
        ev[a] = {'data'}
    out = sorted(ev)
    return [(a, (out[k + 1] if k + 1 < len(out) else end) - a, ','.join(sorted(ev[a])))
            for k, a in enumerate(out)]


def load(prog):
    """[(address, size, evidence)] from reverse-engineering/analysis/PROG_funcs.tsv."""
    out = []
    for line in open(os.path.join(ROOT, 'reverse-engineering', 'analysis', prog + '_funcs.tsv')):
        if line.startswith('0x'):
            a, n, e = line.rstrip('\n').split('\t')[:3]
            if e != 'data':
                out.append((int(a, 16), int(n), e))
    return out


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    prog = sys.argv[1]
    fs = starts(prog)
    if '--tsv' in sys.argv:
        with open(sys.argv[sys.argv.index('--tsv') + 1], 'w') as f:
            f.write('# address\tsize\tevidence (reverse-engineering/tools/msvc/funcs.py %s)\n' % prog)
            for a, n, e in fs:
                f.write('0x%06x\t%d\t%s\n' % (a, n, e))
    print('%s: %d functions, 0x%06x-0x%06x' % (prog, len(fs), fs[0][0], fs[-1][0] + fs[-1][1]))


if __name__ == '__main__':
    sys.exit(main())
