# MATCHING: rebuilding spel.dat's C++ byte for byte

The method is wacky-re's and redcat-rrr-re's (after fnv_decomp, sam-re and the LEGO Island
decompilation's reccmp), adapted to a 1998 Visual C++ 5.0 game in a Win32 PE executable:

1. pin one exact binary;
2. recover the exact toolchain;
3. match the libraries first (they are free matches);
4. keep one list of every function: the plan and the progress meter;
5. one check nobody can argue with: a function is byte-identical or it is not;
6. rewrite functions one at a time in C++ until each compiles to the same bytes;
7. name things with their evidence, and say what is known about every near miss.

This file is the workflow. The numbers live in `PROGRESS.md` (written by
`reverse-engineering/tools/msvc/progress.py`); do not copy them here.

## 0. The target (CONFIRMED)

`data/spel.dat` from the CD (669,696 bytes, MD5 556416bf..., `reverse-engineering/executables.md`),
a PE32 program with a `.dat` name. Addresses are virtual addresses (image base 0x400000). The
program has no relocation table and no debug directory.

| Range | What | Rebuilt from |
|---|---|---|
| 0x401000-0x47007F | **the game's own code**: `C:\work\A2racII\Game\*.cpp`, `C:\work\winlib\*.cpp`, the 3D library (`D3DLIB.CPP`, `MESH.CPP`, ...) and the input library (`di_*.cpp`), objects in alphabetical order of file name | `src/spel/*.cpp` with `src/spel/spel.h` (this file's subject) |
| 0x470080-0x47D95F | VC 5.0's `LIBC.LIB`, the modules the linker pulled in | the library as it is |
| 0x47D960-0x47E0B4 | not identified yet | |

`menu.dat` has the same structure (its own code 0x401000-0x411C8F, LIBC from 0x411C90) and
comes later; it shares `C:\work\winlib\` with spel.dat.

## 1. The toolchain

- **Compiler: Visual C++ 5.0 as first released**, `cl` 11.00.7022 and `LINK` 5.00.7022.
  CONFIRMED: a program linked with this LINK has spel.dat's linker version (5.00), no Rich header
  and the same DOS stub; and `WinMainCRTStartup` from its LIBC.LIB equals spel.dat's entry in all
  111 instructions (discoveries "Build toolchain").
- **C library: `LIBC.LIB` (`/ML`)**, CONFIRMED by the same start-up code (LIBCMT's has an extra
  `_mtinit` check).
- **Options: `/O2 /Ob2`, or `/Ox /Ob2 /Gy` for some files** (with `/ML`, and `/GX`, see below).
  Each part has its evidence:
  - optimised for speed, frame pointers omitted, `__cdecl`: CONFIRMED. `CalculateStearing`
    (0x401230) does not match with `/O1`, `/Od`, `/Oy-` or `/Gr`.
  - intrinsics on (`/Oi`), no `/Op`: CONFIRMED by `ai_speed_control` (0x4012c0, `abs` inline).
  - string pooling depends on the file: CONFIRMED. The files whose `__FILE__` is a full path in
    `C:\work\` (the game's own and the window library's) have one copy of it in spel.dat, as VC 5.0's
    `/O2` gives; `draw_mouse` (0x46e260), `save_under_mouse` (0x46dfe0) and `set_sample_volume`
    (0x467950) match only so, since the compiler then joins the ends of equal calls. The files with a
    bare name keep every copy ("MESH.CPP" 81 times, "cam_main.cpp" 11), as `/Ox` does, and 0x442b00
    (`rd_main.cpp`) and 0x463ca0 (`D3DINFO.CPP`) match only with `/Ox`. Such a file has a line
    `// COMPILED WITH: /Ox /Ob2 /Gy`; the others get `/O2 /Ob2`.
  - `/Ob2` (inline any suitable function): STRONGLY SUPPORTED. `ai_drive` (0x4013c0) has
    `CalculateStearing` inlined, which other files call out of line (0x40a30a, 0x40a7cb,
    0x40abdb), so it is not an `inline` function; `/Ob1` does not inline it, `/Ob2` matches.
    So a function is inlined into the ones after it in its file: keep the address order.
  - `/Gy` (a section per function): CONFIRMED by where the linker put the compiler's vector
    constructor iterator, between `ai_fsm.cpp`'s two initialisers (discoveries). It changes no
    function's bytes, only the layout, which the per-function check does not see.
  - `/GX` (C++ exceptions): CONFIRMED by the frames around `new T[n]` in `T_ARRAY::init`.
    Not for every file: `change_lane` (0x403660, `ai_lane.cpp`) has a local array with a destructor and no frame
    for it, and matches only without `/GX` (`/GX-` in its `COMPILED WITH:` line).
  - not told apart yet: `/G3` `/G4` `/G5` `/GB`, `/Zp` (open question 62).
- **Set-up and Wine:** `reverse-engineering/msvc5.md`.
- **Driver:** `reverse-engineering/tools/msvc5.sh cl|link|dumpbin|lib ...` runs a VC 5.0 tool under
  Wine in the current directory, with `INCLUDE` and `LIB` set.

## 2. Libraries first

`reverse-engineering/tools/msvc/libmatch.py PROG LIB [-v] [--tsv FILE]` searches the game's `.text`
for every code section of every member of a COFF library, equal except for the relocation bytes.
LIBC.LIB's functions are compiled with `/Gy` (one section each), so the matches are per function.
They need no source. The libraries are linked after the game's objects, so a lone early hit is
dropped (spel.dat 0x448d70 equals `exception::exception`, 32 bytes, by chance).

Davilex's own libraries (`winlib`, the 3D library, the input library) were C++ of the same
compiler, and are part of the game's code here: they are rebuilt like the rest. Whether they
came from prebuilt `.lib` files built with other options is part of open question 62.

## 3. The list of work

- `reverse-engineering/analysis/spel_funcs.tsv` (`tools/msvc/funcs.py spel --tsv ...`): every
  function start in the game's own code, with its evidence: `call` (the 16-byte-aligned target of a
  `call rel32`), `ptr` (a 16-byte-aligned code address in `.rdata`/`.data` that the end of a function
  or padding stands before: vtables, tables of callbacks), `pad` (a
  16-byte boundary after a `ret`/`jmp` and 0x90 padding; VC 5.0 `/O2` pads only between
  functions), `ret` (a 16-byte boundary where a `ret` ends exactly, so no padding was
  needed, and no jump before it in that function goes past it). A `pad` or `ret` start whose
  first dword is a code address is a switch's jump table, not a function, and is left out.
  Each function runs to the next start. All 1,107 starts of the older
  `analysis/funcs2.txt` in this range are in it. `data` marks three pieces of DINPUT.LIB's data in the
  code (DirectInput's device formats); they are not functions and do not count.
  The total was 1,699 until 34 starts turned out not to be functions: 33 `call` targets inside other
  functions (bytes that look like a call but are part of another instruction, at unaligned addresses) and
  0x414850 (the text "ALPHA" read as an address). With the three pieces of data that leaves 1,662.
- `reverse-engineering/analysis/spel_modules.tsv` (`tools/msvc/modules.py spel --tsv ...`): the
  source file of each function when it is known. `string`: the function uses that file's
  `__FILE__` string (from an assert or an error message). `between`: it lies between two
  functions of the same file. The objects are linked in alphabetical order of their names
  (`ai_cfun`, `ai_cops`, `ai_fsm`, `ai_lane`, ... in address order), so a file is one run of
  functions.

## 4. The check: `src/check.sh`

```sh
src/check.sh        # compile src/spel/*.cpp (one object per file), compare every annotated function
src/check.sh -v     # also the differing offsets, the reference problems and the inferred addresses
```

Each `src/spel/*.cpp` is compiled with `cl /nologo /c /GX /O2 /Ob2 /ML` (or its `COMPILED WITH:` line) into `.work/src/spel/`, and
`tools/msvc/objmatch.py` compares each function the objects define with the game at the address
its annotation gives. Annotations are comments in the style of reccmp (isledecomp):

```cpp
// FUNCTION: SPEL 0x401230          before a definition: compared; before a prototype: where it is
void CalculateStearing(int idx, const float *point)

// GLOBAL: SPEL 0x4a55a0            before a variable: where it is
extern AIRecord ai_records[15];
```

A function is **MATCH** only when:

- its bytes equal the game's everywhere except the 4 bytes of each relocation, and the game
  has only 0x90 padding after it up to the next 16-byte boundary;
- every relocation's target, read from the game's bytes, is right: a call or a global must be
  at the address its annotation gives; a string literal (`??_C@...`, `$SG...`) or a constant
  (`$T...`, `__real@...`) must have the same bytes at that address in the game; a symbol with no
  annotation must point at one address everywhere it is used (`-v` lists these as "inferred").

Tested both ways: a wrong string, a wrong call target and a wrong float constant (0.25 for
0.5) each make the match fail.

## 5. Matching one function

1. Find the function in `PROGRESS.md` or `docs/SPELPROGRESS.HTML`, its file in
   `spel_modules.tsv`, and what is known about it in `research/discoveries.md` and the port
   (`port/src` comments name the addresses they come from).
2. Write it in the `src/spel/<file>.cpp` its source file names (`unplaced.cpp` while the file is
   not known), with a `// FUNCTION: SPEL 0x...` line. Put the types, globals and the functions
   it calls in `spel.h` with their annotations.
3. `src/check.sh -v`. For a near miss:
   `.work/venv/bin/python -I reverse-engineering/tools/msvc/fndiff.py spel .work/src/spel/FILE.obj NAME`
   aligns the game's instructions (left) with ours (right).
4. When it matches, rerun `reverse-engineering/tools/msvc/progress.py`.

The other tools:

- `tools/msvc/show.py spel 0xADDR...` (or `--module FILE.cpp`): the game's function with its
  strings, float constants and annotated names resolved.
- `tools/msvc/variants.py spel FILE.cpp NAME VARIANTS.txt`: compile several spellings of one
  piece of the file and count the differing rows of each (blocks separated by `====` lines;
  the first is the text to replace).
- `tools/msvc/optvar.sh spel FILE.cpp "/Ox" "/O2" ...`: the check under other options.
- `src/check.sh` also warns when an object defines functions in another order than the game
  has them: within one file the linker keeps the source order.

What the first match taught (`CalculateStearing`, 0x401230):

- An uninitialised local can be part of the original. On an index of 15 or more the game reports
  the error and reads the argument's stack slot as the object: the compiler gave the local the
  argument's home. Writing it uninitialised in the same place gives the same code.
- `x > a ? c1 : x < b ? c2 : expr` loads the float constants with `fld`/`fstp`; the same choice as
  `if`/`else if`/`else` stores them as integer immediates (`mov dword ptr [...], 42C80000h`). Both
  are plausible C; only the bytes decide.
- `/O2` pools string literals (`/GF`) into COMDAT symbols named `??_C@...`; the game was not
  built that way (`/Ox`, literals are `$SG...`).

What the next nine taught (0x401000-0x4019ef, `src/spel/unplaced.cpp`):

- A pointer formed before a call keeps its place: `C3dObject *o = &...; o->y = f(x);` computes
  the address before the call, `d3d_objects.data[...].y = f(x);` after it.
- Where a pointer is formed matters in other places too: `bearing` (0x401690) needs it after
  the two subtractions that index the array themselves.
- `a *= 4096` as its own statement keeps two multiplies; in one expression the compiler folds
  the constants.
- `fld x; fcomp st(1)` and `fcompp` compares, and a `fld`/`fstp` copy, come from values
  computed in double (`handle_adac_ai` 0x401000). Plain float source gives `fcom [mem]` and
  an integer `mov` copy.
- `__FILE__` is the path the compiler is given. `src/check.sh` compiles each file as
  `C:\work\A2racII\Game\<file>` (a link in the Wine prefix) unless the file names another
  path in a `// COMPILED AS:` line. `__LINE__` uses are put on the game's lines with `#line`.
- `fabs(a) + fabs(b) < 7` compares in double; the game's float compare came from summing into
  a `float` local, which stays unrounded on the FPU stack. Which field the compiler loads first
  depended on reading both into locals first (ai_target_caught 0x4019f0).
- Functions reached only from tables filled in code (`mov [...], offset fn`) and placed right
  after a `ret` were missing from the function list; `funcs.py` now also takes code addresses
  from immediate operands.
- Headers keep their own `__FILE__` too. The 3D library's `array.hpp` (T_ARRAY, all inline)
  is in `src/win3ddp/include/`; `src/check.sh` links it to drive `n:` in the Wine prefix
  and compiles with `/In:\libraries\a2racerii\win3ddp\versie_1\include`, the original path.
- A float copied with `fld`/`fstp` where plain `a = b` gives an integer `mov`: the value came
  back from an inline function (`HANDLE_COP_AI` 0x40292b). `1.0 * x` and casts are folded.
- Which variable gets the argument's stack slot, and which register a load goes through,
  follow the order of the statements: `ret = 1` after `cop = ...` in `HANDLE_COP_AI`.
- Compiler-made functions are annotated `// SYNTHETIC: SPEL 0xADDR` with their symbol on the
  next line as a comment: `$E4` (the file's dynamic initialiser), `$E2` (the destructor it
  hands to `atexit`). They are compared like the others; their names are per file.
- A start-up function that only jumps or calls (`jmp 0x45ecd0`; `call`, then `jmp`) is a
  global's initialiser in a file without `/Ob2`: `$E1` constructs, `$E3` registers `$E2` with
  `atexit`, `$E4` calls both. A type without a destructor has only the first and the jump.
- The numbers follow the element type of a `T_ARRAY` global: with a constructor the four are
  `$E6` (calls both), `$E1`, `$E5` and `$E4`; without one `$E4`, `$E1`, `$E3` and `$E2`.
- C++ exceptions were on (`/GX`): CONFIRMED by the frames the game sets up around `new T[n]` in
  `T_ARRAY::init` (0x44c600 and seven more), which come out byte for byte with it. Nothing that
  matched without it changed.
- Two blocks that differ only in which register holds an index: give the index a local of its own
  in each (`rceng_check_chunk_triggers`). A local that swaps two registers can also come from code
  written twice in two `case`s, which the compiler joins (`String::operator=`).
- Functions of the same name (overloads) are annotated the same way, each with its whole symbol
  (`??0DIMouse@@QAE@XZ`, `??0DIMouse@@QAE@UGUID@@@Z`): the short name cannot tell them apart.
- The input library's files (`di_*.cpp`) match with `#pragma auto_inline(off)`: they call their
  own small functions, which `/Ob2` would take in. So do the 3D library (`cam_main.cpp`,
  `D3DEVDSC.CPP`, `STR.CPP`, the road engine) and `C:\work\winlib`. Their `__FILE__` is the bare name, so they
  were compiled from their own directory.
- A base pointer kept across several stores or a call (`lea ecx, [...]` then `[ecx]`,
  `[ecx+4]`, ...) where plain `a.b[i].x = ...` lines give `[reg + disp]` each time: an inline
  member function or inline helper (its `this` or reference): `AIRecord::clear` in
  `ai_free_cop` 0x4035b0, `cop_state()` in `cop_pursuit` 0x402b40. A local pointer variable
  does not do it; the compiler folds it.
- A member function is reached with `this` in `ecx`: `0x401200` is `AIControl::reset` on the
  record's +0x30, which made the second half of `AIRecord` a nested struct.

What ai_lane.cpp taught (0x404150-0x4058ff):

- Vector code is Direct3D's `D3DVECTOR` with the DirectX 5 SDK's `D3D_OVERLOADS` (LIKELY):
  `Magnitude(a - b)`, with `operator-` building its result through the three-float
  constructor, gives find_obstacle's spilled `fst`/`fmul [mem]` squares; plain float
  arithmetic and hand-written vector structs do not. VC 5.0 ships only DirectX 3's headers, so
  `spel.h` carries the few members used.
- A struct returned by value (a hidden pointer) and assigned to a local declared earlier goes
  through a temporary and is copied; initialising the local in its declaration (with a
  constructor) builds it in place. The game copies (`is_ahead` 0x404510).
- `fld a; fld b; fcompp` where `fld a; fcomp [b]` is expected: one side is a double.
  `f24 > (double)range` gives it (adjust_speed 0x4055c0, pick_lane); which double the original
  had is not known.
- Locals are laid out in declaration order, and a chain `a = b = -1` stores `b` first: both
  matter for the stack offsets.

What ai_main.cpp taught (0x405960-0x4084a3):

- Small inline getters are everywhere, and the traces name some of them (`bh_top_speed(p_behavior)`,
  `ai_chosen_speed(l_ai)`, `ai_max_speed_allowed`). A float that comes back from one is copied with
  `fld`/`fstp`, a plain read with an integer `mov` (`ai_reset_triggers` 0x406bf0), and as an argument
  it is loaded before the others (`ai_read_triggers` 0x407fc0).
- Two floats compared with `fld a; fld b; fcompp`, or with other registers than the game's: write
  the comparison the other way round with a getter for the limit (`range > bh_f1c(b)`, not
  `behaviour.f1c < range`). A `(double)` cast that seems to help is a sign of this (`pick_lane`
  0x404960).
- The game computes an element's address again where ours still has it in a register: the index is
  another variable there. Two loops that share one counter, the first one's result saved before
  the second (`int cop = i;`), give this (`ai_start_chase` 0x4034a0).
- An argument that is in a register for the first switch and is read from the stack again for a
  later one: the later part is an inline function (`ai_trigger` 0x407ba0).
- `D3DVECTOR wp = a.pos; D3DVECTOR d = wp - b;` copies the position to the stack first, as the game
  does; `a.pos - b` reads it in place (`check_for_new_target_waypoint` 0x406e10).
- An array index kept in a local (`int o = vehicles.data[object].d3d;`), not a pointer to the
  element, gives the game's order of loads (`yaw_rate_to` 0x406fd0).
- `x = (8 - d) / 8; x = 1 - x * -0.5f;` keeps two multiplies; one expression folds them into one.
- A global used twice, read into a local first (`int n = chunk_count;`): the first jump then skips
  a compare it has already made (`chunk_after` 0x407660).
- `if (a) { if (b) ...; else i++; } else i++;` is not the same as `if (a && b) ...; else i++;`: the
  two `i++` become one again, but the registers differ (`ai_fsm_step` 0x403380).
- Another scale on an array index (`shl eax, 5` for the game's `lea eax, [eax+eax*2]` and `*8`)
  means that the struct has the wrong size. Correct the struct; do not write the address
  arithmetic with casts (`mapper_waypoint` 0x40bf70: 24 bytes, not 32).
- The same call at the end of several branches: which branches share one call in the source shows
  in the registers, even though the compiler joins the calls again. `ai_state_cop_ahead`
  (0x409f60) has one `ai_drive` after the inner `if` and one in the failure branch; one per branch
  or one for all differ.
- A product that waits on the stack during a call is a local (`float d = *v * 3.0f;`). The address
  computed between the load and the multiply: load and scale are two statements (`d = *v;
  d *= 3.0f;`, the last part of `ai_state_coast_down` 0x40a4f0).
- A block that several places jump to after the function's normal `return`, is a `goto` to a label
  at the end (`backtrack_speed_trigger` 0x408080).

## 6. Names, after the match, with their evidence

A name is given when there is evidence for it: the game's own strings ("Function:
CalculateStearing"), the debug log's messages, or what the code is shown to do (in
`research/discoveries.md`). Names without evidence keep the address (`fn_401000`). A name
that is ours, not the original's, says so in a comment.

## 7. An outside reference: jaenster/a2racer2-decomp

[github.com/jaenster/a2racer2-decomp](https://github.com/jaenster/a2racer2-decomp) is a Ghidra
reconstruction of both programs. It does not compile and its function bodies are decompiler
output, so it is no shortcut to matching bytes. What it is good for is a second reading of the
same binaries: a source file and a name for many functions, each with its evidence (`name:`
from a string in the game, `name?:` inferred), and struct layouts recovered from T_ARRAY's
element-type strings. Its `t_lane_info` agrees with ours field for field, and its source files
agree with `spel_modules.tsv` wherever both place a function (514 times; the 4 differences
are header inlines). It also pointed at four functions `funcs.py` had missed, which led to
its `ret` rule. It carries no licence: take facts from it (with credit, and checked against
the game's bytes), not its text. Its `winlib/` merges the copies in both programs, so its
winlib addresses can be menu.dat's.

## 8. What is left

Most of spel.dat and all of menu.dat; the numbers are in PROGRESS.md. Next: a source file at a
time in address order, starting with the files the module map already places (`ai_cfun.cpp`,
`ai_cops.cpp`, ...), and the options still open (question 62).
