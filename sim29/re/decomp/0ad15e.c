// FUN_0ad15e @ 0ad15e  (76 bytes)

void FUN_0ad15e(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  
  bVar1 = DAT_00e11c;
  if (bVar1 < 4) {
    cVar2 = DAT_00e11c;
    DAT_00e11c = cVar2 + '\x01';
  }
  else {
    DAT_00e11c = 0;
    uVar3 = DAT_00fd32;
    DAT_00fd32 = uVar3 | 0x400;
  }
  DAT_00f800 = 2;
  *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x3e;
  DAT_00f433 = DAT_00f433 + 1 & 0x7f;
  if (DAT_00f433 == DAT_00f432) {
    uVar3 = DAT_00fd96;
    DAT_00fd96 = uVar3 | 0x80;
    DAT_00f432 = DAT_00f432 + 1 & 0x7f;
  }
  return;
}


/* ---- disassembly ----
0ad15e  movb RL4,0xe11c
0ad162  cmpb RL4,#0x4
0ad164  jmpr cc_C,0x0ad16e
0ad166  movb 0xe11c,0xff1c
0ad16a  bset 0xfd32.0xa
0ad16c  jmpr cc_UC,0x0ad172
0ad16e  LAB_0ad16e: subb 0xe11c,0xff1e
0ad172  LAB_0ad172: mov r4,#0x2
0ad174  mov 0xf800,r4
0ad178  movb RL4,#0x3e
0ad17c  movbz r5,0xf433
0ad180  movb [r5+#0xf456],RL4
0ad184  movb RL4,0xf433
0ad188  addb RL4,#0x1
0ad18a  andb RL4,#0x7f
0ad18e  movb 0xf433,RL4
0ad192  cmpb RL4,0xf432
0ad196  jmpr cc_NE,0x0ad1a8
0ad198  bset 0xfd96.0x7
0ad19a  movb RL5,0xf432
0ad19e  addb RL5,#0x1
0ad1a0  andb RL5,#0x7f
0ad1a4  movb 0xf432,RL5
0ad1a8  LAB_0ad1a8: rets
*/
