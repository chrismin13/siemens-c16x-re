#!/bin/bash
# Disassembles the patched places of a built program with Ghidra, as an independent check of tools/simtec_emu/asm.py.
#   ecu/simtec75/program/ghidra_check.sh ecu/simtec75/program/out/O758301C_p2.BIN 0c588a 0c588d 0e0d00 0e0d8d
set -eo pipefail
bin=$(realpath "$1"); shift
here=$(cd "$(dirname "$0")" && pwd); w=~/Code/ghidra/simtec75/work/patched; mkdir -p "$w"
rm -rf "$w/p"; mkdir "$w/p"
flatpak run --command=/app/lib/ghidra/support/analyzeHeadless org.ghidra_sre.Ghidra "$w/p" t -import "$bin" -processor C166:CS:LE:16:default \
  -loader BinaryLoader -loader-baseAddr 0x90010 -noanalysis -deleteProject -scriptPath "$here/../re/ghidra_scripts" -postScript Dis.java "$@" 2>&1 | grep -E "^[0-9a-f]{6,} |===|ERROR" 
