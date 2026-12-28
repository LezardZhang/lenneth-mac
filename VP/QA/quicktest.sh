set -eu
cd "$(dirname "$0")/.."
export DYLD_LIBRARY_PATH="$PWD/Runtime"
tmp=$(mktemp -d /tmp/lenneth-test.XXXXXXXX)
QA/quicktest "$tmp"
QA/quicktest "$tmp" restart
