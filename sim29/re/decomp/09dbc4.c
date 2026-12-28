// FUN_09dbc4 @ 09dbc4  (56 bytes)

void FUN_09dbc4(void)

{
  ushort uVar1;
  
  DAT_00f7ea = 3;
  *(undefined1 *)(uint3)(DAT_00f435 - 0xb2a) = 0x4e;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == DAT_00f434) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    DAT_00f434 = DAT_00f434 + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
09dbc4  mov r4,#0x3
09dbc6  mov 0xf7ea,r4
09dbca  movb RL4,#0x4e
09dbce  movbz r5,0xf435
09dbd2  movb [r5+#0xf4d6],RL4
09dbd6  movb RL4,0xf435
09dbda  addb RL4,#0x1
09dbdc  andb RL4,#0x1f
09dbe0  movb 0xf435,RL4
09dbe4  cmpb RL4,0xf434
09dbe8  jmpr cc_NE,0x09dbfa
09dbea  bset 0xfd96.0x8
09dbec  movb RL5,0xf434
09dbf0  addb RL5,#0x1
09dbf2  andb RL5,#0x1f
09dbf6  movb 0xf434,RL5
09dbfa  LAB_09dbfa: rets
*/
