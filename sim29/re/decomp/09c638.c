// FUN_09c638 @ 09c638  (60 bytes)

void FUN_09c638(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd14;
  if ((uVar1 & 0x40) == 0) {
    *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x3f;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == DAT_00f432) {
      uVar1 = DAT_00fd96;
      DAT_00fd96 = uVar1 | 0x80;
      DAT_00f432 = DAT_00f432 + 1 & 0x7f;
    }
    DAT_00f82a = 1;
  }
  return;
}


/* ---- disassembly ----
09c638  jb 0xfd14.0x6,0x09c672
09c63c  movb RL4,#0x3f
09c640  movbz r5,0xf433
09c644  movb [r5+#0xf456],RL4
09c648  movb RL4,0xf433
09c64c  addb RL4,#0x1
09c64e  andb RL4,#0x7f
09c652  movb 0xf433,RL4
09c656  cmpb RL4,0xf432
09c65a  jmpr cc_NE,0x09c66c
09c65c  bset 0xfd96.0x7
09c65e  movb RL5,0xf432
09c662  addb RL5,#0x1
09c664  andb RL5,#0x7f
09c668  movb 0xf432,RL5
09c66c  LAB_09c66c: mov r4,#0x1
09c66e  mov 0xf82a,r4
09c672  LAB_09c672: rets
*/
