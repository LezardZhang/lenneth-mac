set -eu
cd "$(dirname "$0")/.."
export DYLD_LIBRARY_PATH="/Applications/北欧女神·蕾娜斯.app/Contents/Frameworks"
clang -O3 QA4/cross.c "$DYLD_LIBRARY_PATH/Core.dylib" -o QA4/cross/test
QA4/cross/test 0 300:8 1270:5 1360:8 1745:8 1860:8 1975:5 2090:8 2170:6 2260:8 >QA4/cross/a &
pid=$!
QA4/cross/test 1 300:8 1360:8 1590:8 1850:8 1920:6 2000:8 >QA4/cross/b
wait "$pid"
QA4/cross/test 2 300:8 1360:8 1590:8 1740:5 1850:8 1920:6 2000:8 >QA4/cross/c &
pid=$!
QA4/cross/test 3 300:8 1360:8 1590:8 1850:8 1920:6 2000:8 >QA4/cross/d
wait "$pid"
