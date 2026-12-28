set -eu
cd "$(dirname "$0")/.."
export DYLD_LIBRARY_PATH="/Applications/北欧女神·蕾娜斯.app/Contents/Frameworks"
clang -O3 QA4/check.c "$DYLD_LIBRARY_PATH/Core.dylib" -o QA4/check
QA4/check 0 300:8 1270:5 1360:8 1745:8 1860:8 1975:8 2073:6 2090:8 2205:8 2320:8 2435:8 2550:8 2665:8 2780:8 2895:8 2550:9 3005:9 3290:3 3410:8 3520:0 3730:9:1400 $(for t in $(seq 3710 43 5150) $(seq 5190 40 6300);do echo "$t:8";done) 5183:9:1300 8620:8 8870:9 9050:6 9090:5 9170:8 9280:8 9380:8 9515:5 9605:8 9800:8 >QA4/run1.log
QA4/check 1 300:8 1360:8 1590:8 1740:5 1850:8 1920:6 2000:8 2701:8 2870:4:500 2980:7:220 3420:9 >QA4/run2.log
