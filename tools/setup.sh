#!/bin/sh
# Check what this computer has for building the port and for the matching decompilation. Changes nothing.
#
#   tools/setup.sh [--port]      --port: only what the port needs
#
# Exit 0 when everything is there. docs/COMPILER.md explains how to get the compiler.
set -u
cd "$(dirname "$0")/.."
missing=0
ok()   { echo "  ok       $1"; }
miss() { echo "  MISSING  $1"; echo "           $2"; missing=1; }
have() { command -v "$1" >/dev/null 2>&1; }
file() { if [ -e "$1" ]; then ok "$1"; else miss "$1" "$2"; fi; }

echo "The port:"
if have cmake; then ok cmake; else miss cmake "install CMake 3.16 or newer"; fi
if have cc; then ok "a C compiler"; else miss "a C compiler" "install gcc or clang"; fi
if have sdl2-config || pkg-config --exists sdl2 2>/dev/null; then ok SDL2
else miss SDL2 "install its development files (Debian and Ubuntu: libsdl2-dev)"; fi
if pkg-config --exists gl 2>/dev/null || [ -e /usr/include/GL/gl.h ]; then ok OpenGL
else miss OpenGL "install its development files (Debian and Ubuntu: libgl-dev)"; fi

if [ "${1:-}" != --port ]; then
    echo "The matching decompilation:"
    if have wine && have winepath; then ok wine; else miss wine "it runs the 1997 compiler"; fi
    if .work/venv/bin/python -c 'import capstone, PIL' 2>/dev/null; then ok "Python packages in .work/venv"
    else miss "Python packages in .work/venv" \
        "python3 -m venv .work/venv && .work/venv/bin/pip install capstone pillow"; fi
    for f in bin/CL.EXE bin/MSPDB50.DLL include/WINDOWS.H lib/LIBC.LIB; do
        file ".work/toolchains/vc50/$f" "Visual C++ 5.0 (docs/COMPILER.md)"
    done
    echo "The game (data/original.sha256):"
    while read -r sum name; do
        if [ ! -f "$name" ]; then miss "$name" "copy the CD's data folder to .work/game"
        elif [ "$(sha256sum "$name" | cut -d' ' -f1)" = "$sum" ]; then ok "$name"
        else miss "$name" "this is another version, or it was changed: copy it again from the CD"; fi
    done < data/original.sha256
fi
[ $missing -eq 0 ] && echo "Everything is there."
exit $missing
