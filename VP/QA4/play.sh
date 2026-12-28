set -e
clang -O3 QA4/play.c Runtime/pcsx_rearmed_libretro.dylib -o QA4/play
DYLD_LIBRARY_PATH="$PWD/Runtime" QA4/play "$@" > QA4/trace
tail -6 QA4/trace
