// fuel_warmup_run_start @ 0d49b0  (12 bytes)

/* Crank-to-run hook (0dde06): enables warmup enrichment 0xFD76.15 if not done (0xFD78.0) and calls
   0d49bc */

void fuel_warmup_run_start(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd78;
  if ((uVar1 & 1) == 0) {
    uVar1 = DAT_00fd76;
    DAT_00fd76 = uVar1 | 0x8000;
  }
  fuel_warmup_ect_1s();
  return;
}


/* ---- disassembly ----
0d49b0  jb 0xfd78.0x0,0x0d49b6
0d49b4  bset 0xfd76.0xf
0d49b6  LAB_0d49b6: calls 0x0d49bc
0d49ba  rets
*/
