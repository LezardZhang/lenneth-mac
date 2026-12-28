set -e
clang -O3 QA/play.c Runtime/pcsx_rearmed_libretro.dylib -o QA/play
DYLD_LIBRARY_PATH="$PWD/Runtime" QA/play "$@" > QA/trace
tail -6 QA/trace
