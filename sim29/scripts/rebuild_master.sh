#!/bin/bash
# Apply all sim29/re/symbols/*.tsv to the master Ghidra project and refresh functions.tsv + decomp/*.c
set -euo pipefail
REPO=/home/chrismin13/siemens-c16x-re
GH=~/Code/ghidra/sim29
shopt -s nullglob
TSVS=("$REPO"/sim29/re/symbols/*.tsv)
if [ ${#TSVS[@]} -eq 0 ]; then
  echo "No TSV files in $REPO/sim29/re/symbols/" >&2
  exit 1
fi
flatpak run --command=/app/lib/ghidra/support/analyzeHeadless org.ghidra_sre.Ghidra "$GH/proj" sim29 \
  -process 7M51BBC.bin -noanalysis \
  -scriptPath "$REPO/common/ghidra_scripts" \
  -postScript ApplySymbols.java "${TSVS[@]}" \
  -postScript Inventory.java "$GH/functions.tsv" \
  -postScript DumpAll.java "$GH/decomp" \
  -max-cpu 4 > "$GH/apply.log" 2>&1
cp "$GH/functions.tsv" "$REPO/sim29/re/functions.tsv"
cp "$GH/decomp/"*.c "$REPO/sim29/re/decomp/"
rm -rf "$GH/work"
grep -E 'ApplySymbols|DumpAll' "$GH/apply.log"
echo "Synced $(ls "$REPO/sim29/re/decomp/"*.c | wc -l) decomp files and $(wc -l < "$REPO/sim29/re/functions.tsv") function rows."
