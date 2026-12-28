// diag_ae_cpid35 @ 0b9766  (44 bytes)

/* Tester $AE 35: fixes the spark angle of all cylinders to value (CC1D, 0.375 deg per count, 63 =
   top dead centre), idle only, WITHOUT any range check. Used at 0dc0a6/0dc43a through FD82.12.
   Danger: only '35 give back' at idle clears FD82.12; AE 00 and the 5 s timeout do not, and off
   idle the last fixed angle stays in use while the ECU sends E3. Stores nothing */

void diag_ae_cpid35(void)

{
  if (DAT_00c736 == '\a') {
    DAT_00cc1d = DAT_00c73a;
    DAT_00fd82 = DAT_00fd82 | 0x1000;
    return;
  }
  if (DAT_00c736 != '\0') {
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
    return;
  }
  DAT_00fd82 = DAT_00fd82 & 0xefff;
  return;
}


/* ---- disassembly ----
0b9766  movb RL1,0xc736
0b976a  cmpb RL1,#0x7
0b976c  jmpr cc_NE,0x0b977a
0b976e  movb RL2,0xc73a
0b9772  movb 0xcc1d,RL2
0b9776  bset 0xfd82.0xc
0b9778  rets
0b977a  LAB_0b977a: movb RL1,0xc736
0b977e  jmpr cc_NE,0x0b9784
0b9780  bclr 0xfd82.0xc
0b9782  rets
0b9784  LAB_0b9784: movb RL1,#0x31
0b9788  movb 0xf435,RL1
0b978c  calls 0x0b908a
0b9790  rets
*/
