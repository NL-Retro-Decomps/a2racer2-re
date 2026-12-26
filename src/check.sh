#!/bin/sh
# Compile each module of src/spel/ (src/spel/*.cpp, sharing src/spel/spel.h) with the game's
# compiler and options (Visual C++ 5.0, cl /O2 /Ob2 /ML; docs/COMPILER.md) into
# .work/src/spel/<module>.obj, and compare every annotated function with spel.dat
# (tools/msvc/objmatch.py).     src/check.sh [-v]
#
# __FILE__ is the path the compiler is given, and the game's asserts carry the original
# paths, so each file is compiled as C:\work\A2racII\Game\<file> (the Wine prefix maps that
# directory to .work/src/spel). A file that came from elsewhere names its path in a line
# "// COMPILED AS: <path>" (e.g. MESH.CPP for the 3D library, compiled from its own directory).
# The files that keep every copy of their strings were built with /Ox /Ob2 /Gy instead of /O2 /Ob2;
# they say so in a line "// COMPILED WITH: <options>" (docs/MATCHING.md, "Options").
set -eu
cd "$(dirname "$0")/.."
# The 3D library's headers come from its directory on the original machine (array.hpp's
# __FILE__ is n:\libraries\a2racerii\win3ddp\versie_1\include\array.hpp): drive n: in the Wine
# prefix holds that path, linked to .work/src/win3ddp.
CFLAGS="/nologo /c /GX /O2 /Ob2 /ML /In:\\libraries\\a2racerii\\win3ddp\\versie_1\\include"
top=$(pwd)
w=.work/src/spel; mkdir -p $w; rm -f $w/*
cp src/spel/*.h src/spel/*.cpp $w/
w3=.work/src/win3ddp; rm -rf $w3; mkdir -p $w3; cp -r src/win3ddp/include $w3/
pfx=.work/toolchains/wineprefix-vc50
if [ ! -d $pfx/dosdevices ]; then       # the first time: make the Wine prefix
    mkdir -p $pfx
    WINEPREFIX="$top/$pfx" WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" wineboot -i >/dev/null 2>&1
    WINEPREFIX="$top/$pfx" wineserver -w
fi
game=$pfx/drive_c/work/A2racII
mkdir -p $game
[ -L $game/Game ] || ln -sfn "$top/$w" $game/Game
mkdir -p $pfx/drive_n/libraries/a2racerii/win3ddp
[ -L $pfx/dosdevices/n: ] || ln -sfn ../drive_n $pfx/dosdevices/n:
[ -L $pfx/drive_n/libraries/a2racerii/win3ddp/versie_1 ] || ln -sfn "$top/$w3" $pfx/drive_n/libraries/a2racerii/win3ddp/versie_1
cd $w
# Three compilers at a time, a new one as soon as one is done; the messages are printed in the
# files' order afterwards. Wine's name of the compiler's directory is looked up only once.
export top CFLAGS
export WINEPREFIX="$top/$pfx" WINEDEBUG=-all
MSVC5_WIN=$(winepath -w "$top/.work/toolchains/vc50"); export MSVC5_WIN
ls -S *.cpp | xargs -P 3 -n 1 sh -c '
    f=$1; m=${f%.cpp}
    as=$(sed -n "s/^\/\/ COMPILED AS: *//p" "$f" | head -1 | tr -d "\r")
    [ -n "$as" ] || as="C:\\work\\A2racII\\Game\\$f"
    with=$(sed -n "s/^\/\/ COMPILED WITH: *//p" "$f" | head -1 | tr -d "\r")
    [ -n "$with" ] || with="/O2 /Ob2"
    "$top/tools/msvc5.sh" cl $(printf "%s\n" "$CFLAGS" | sed "s#/O2 /Ob2#$with#") /Fo$m.obj "$as" > $m.out 2>&1 < /dev/null || true
' sh
for f in *.cpp; do
    m=${f%.cpp}
    grep -E 'error|warning' $m.out || true
    [ -f $m.obj ] || { echo "src/check.sh: no object for src/spel/$f (see $w/$m.out)"; exit 1; }
done
cd "$top"
.work/venv/bin/python -I tools/msvc/objmatch.py spel src/spel $w/*.obj "$@"
