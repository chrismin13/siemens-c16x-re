#!/bin/bash
# ghq.sh <worker-id> <Script.java> [args...]
# Run a Ghidra script read-only on a private copy of the Simtec 75 project, so several workers can query at once.
# The master project (~/Code/ghidra/simtec75/proj) is only changed by the coordinator (ApplySymbols / DumpAll).
set -eo pipefail
id=$1; shift; script=$1; shift
here=$(cd "$(dirname "$0")" && pwd)
w=~/Code/ghidra/simtec75/work/$id
if [ ! -d "$w/proj" ]; then mkdir -p "$w"; cp -r ~/Code/ghidra/simtec75/proj "$w/proj"; fi
flatpak run --command=/app/lib/ghidra/support/analyzeHeadless org.ghidra_sre.Ghidra "$w/proj" simtec \
  -process simtec75_dh_768.bin -noanalysis -readOnly -scriptPath "$here/ghidra_scripts" -postScript "$script" "$@" 2>&1 \
  | awk -v prefix="INFO  ${script%.java}.java> " '
      index($0, prefix) == 1 { printing = 1; $0 = substr($0, length(prefix) + 1) }
      printing {
        if (sub(/ \(GhidraScript\)[[:space:]]*$/, "")) printing = 0
        if (printing || length($0)) print
      }
      /^ERROR / { print > "/dev/stderr"; failed = 1 }
      END { if (failed) exit 1 }
    '
