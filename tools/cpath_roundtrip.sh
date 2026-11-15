#!/usr/bin/env bash
# Prove the C-path slot: link one function from build/src/<module>/<fn>.o (built from a copy of
# its asm at src/<module>/<fn>.s) instead of the asm object, check the image still matches, and
# restore the tree. Usage: tools/cpath_roundtrip.sh [function]   (default print_number, 2 mod 4)
set -euo pipefail
cd "$(dirname "$0")/.."
fn=${1:-print_number}
mod=$(awk -F'\t' -v f="$fn" '$1 == f { print $2 }' asm/game_functions.tsv)
[ -n "$mod" ] || { echo "$fn: not in asm/game_functions.tsv"; exit 1; }
src=src/$mod/$fn.s
[ ! -e "$src" ] || { echo "$src exists already; not touching it"; exit 1; }
cp config/c_functions.txt build/c_functions.txt.bak
cleanup() { cp build/c_functions.txt.bak config/c_functions.txt; rm -f build/c_functions.txt.bak; rm -f "$src" "build/src/$mod/$fn".{o,d} "build/objdiff/src/$mod/$fn.o"; rmdir -p "src/$mod" 2>/dev/null || true; }
trap cleanup EXIT
mkdir -p "src/$mod" && cp "asm/$mod/$fn.s" "$src"
echo "$fn" >> config/c_functions.txt
make --no-print-directory
grep -q "build/src/$mod/$fn.o" build/1ST_READ.map || { echo "FAIL: $fn not linked from the C path"; exit 1; }
grep -q "build/asm/$mod/$fn.o" build/1ST_READ.map && { echo "FAIL: asm object still linked"; exit 1; }
echo "OK: $fn linked from build/src/$mod/$fn.o, image matches"
if command -v objdiff-cli >/dev/null; then
    make --no-print-directory -s "build/objdiff/asm/$mod/$fn.o" "build/objdiff/src/$mod/$fn.o"
    objdiff-cli diff -1 "build/objdiff/asm/$mod/$fn.o" -2 "build/objdiff/src/$mod/$fn.o" -o - "$fn" |
        python3 -c 'import json,sys; f=sys.argv[1]; d=json.load(sys.stdin)
print("objdiff %s: %s%% match" % (f, [s.get("match_percent") for s in d["right"]["symbols"] if s["name"] == f][0]))' "$fn"
fi
