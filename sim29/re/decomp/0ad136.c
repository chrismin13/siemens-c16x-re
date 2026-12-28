// FUN_0ad136 @ 0ad136  (40 bytes)

void FUN_0ad136(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = DAT_00e11f;
  if (cVar1 == DAT_001e95) {
    uVar2 = DAT_00fd32;
    DAT_00fd32 = uVar2 & 0xff7f;
  }
  cVar1 = DAT_00e11f;
  if ((cVar1 != -1) && (uVar2 = DAT_00fd30, (uVar2 & 0x1000) != 0)) {
    DAT_00e11f = cVar1 + '\x01';
    return;
  }
  DAT_00f7fe = 0;
  return;
}


/* ---- disassembly ----
0ad136  movb RL4,0xe11f
0ad13a  cmpb RL4,0x1e95
0ad13e  jmpr cc_NE,0x0ad142
0ad140  bclr 0xfd32.0x7
0ad142  LAB_0ad142: movb RL4,0xe11f
0ad146  cmpb RL4,#0xff
0ad14a  jmpr cc_NC,0x0ad158
0ad14c  jnb 0xfd30.0xc,0x0ad158
0ad150  addb RL4,#0x1
0ad152  movb 0xe11f,RL4
0ad156  rets
0ad158  LAB_0ad158: mov 0xf7fe,0xff1c
0ad15c  rets
*/
