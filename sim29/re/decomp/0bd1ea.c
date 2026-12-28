// FUN_0bd1ea @ 0bd1ea  (246 bytes)

void FUN_0bd1ea(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  
  cVar2 = DAT_00e1af;
  DAT_00e1af = cVar2 + '\x01';
  uVar5 = DAT_00e2c0;
  bVar7 = FUN_09836c(0x6fb0,uVar5);
  bVar3 = DAT_00e1af;
  bVar4 = DAT_00e1af;
  if (bVar7 == bVar4 || bVar7 < bVar3) {
    uVar6 = DAT_00fd44;
    DAT_00fd44 = uVar6 | 0x400;
    DAT_00e1af = 0;
  }
  else {
    uVar6 = DAT_00fd44;
    DAT_00fd44 = uVar6 & 0xfbff;
  }
  uVar6 = DAT_00fd44;
  if ((uVar6 & 0x400) != 0) {
    FUN_0bca1a();
  }
  FUN_0b83da();
  FUN_0b868c();
  uVar6 = DAT_00fd44;
  if ((uVar6 & 0x400) != 0) {
    FUN_0bd39c();
    FUN_0bd476();
    FUN_0b86b6();
    FUN_0bb5ae();
  }
  FUN_0bbe6a();
  cVar2 = DAT_00cb7e;
  if (cVar2 == '\0') {
    DAT_00cdaa = 0xcc6c;
    DAT_00cdac = 0xcb7e;
    FUN_0bb85e(0x6f5c);
  }
  cVar2 = DAT_00cc94;
  if (cVar2 == '\0') {
    DAT_00cdaa = 0xcd82;
    DAT_00cdac = 0xcc94;
    FUN_0bb85e(0x6f66);
  }
  sVar1 = DAT_00cb58;
  if ((sVar1 == 3) && (uVar6 = DAT_00fd42, (uVar6 & 0x80) != 0)) {
    *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x38;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == DAT_00f432) {
      uVar6 = DAT_00fd96;
      DAT_00fd96 = uVar6 | 0x80;
      DAT_00f432 = DAT_00f432 + 1 & 0x7f;
    }
    *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 0x39;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == DAT_00f432) {
      uVar6 = DAT_00fd96;
      DAT_00fd96 = uVar6 | 0x80;
      DAT_00f432 = DAT_00f432 + 1 & 0x7f;
    }
  }
  return;
}


/* ---- disassembly ----
0bd1ea  subb 0xe1af,0xff1e
0bd1ee  mov r12,#0x6fb0
0bd1f2  movbz r13,0xe2c0
0bd1f6  calls 0x09836c
0bd1fa  cmpb RL4,0xe1af
0bd1fe  jmpr cc_UGT,0x0bd208
0bd200  bset 0xfd44.0xa
0bd202  movb 0xe1af,0xff1c
0bd206  jmpr cc_UC,0x0bd20a
0bd208  LAB_0bd208: bclr 0xfd44.0xa
0bd20a  LAB_0bd20a: jnb 0xfd44.0xa,0x0bd212
0bd20e  calls 0x0bca1a
0bd212  LAB_0bd212: calls 0x0b83da
0bd216  calls 0x0b868c
0bd21a  jnb 0xfd44.0xa,0x0bd22e
0bd21e  calls 0x0bd39c
0bd222  calls 0x0bd476
0bd226  calls 0x0b86b6
0bd22a  calls 0x0bb5ae
0bd22e  LAB_0bd22e: calls 0x0bbe6a
0bd232  movb RL4,0xcb7e
0bd236  cmpb RL4,#0x0
0bd238  jmpr cc_NE,0x0bd252
0bd23a  mov r4,#0xcc6c
0bd23e  mov 0xcdaa,r4
0bd242  mov r5,#0xcb7e
0bd246  mov 0xcdac,r5
0bd24a  mov r12,#0x6f5c
0bd24e  calls 0x0bb85e
0bd252  LAB_0bd252: movb RL4,0xcc94
0bd256  cmpb RL4,#0x0
0bd258  jmpr cc_NE,0x0bd272
0bd25a  mov r4,#0xcd82
0bd25e  mov 0xcdaa,r4
0bd262  mov r5,#0xcc94
0bd266  mov 0xcdac,r5
0bd26a  mov r12,#0x6f66
0bd26e  calls 0x0bb85e
0bd272  LAB_0bd272: mov r4,0xcb58
0bd276  cmp r4,#0x3
0bd278  jmpr cc_NE,0x0bd2de
0bd27a  jnb 0xfd42.0x7,0x0bd2de
0bd27e  movb RL4,#0x38
0bd282  movbz r5,0xf433
0bd286  movb [r5+#0xf456],RL4
0bd28a  movb RL4,0xf433
0bd28e  addb RL4,#0x1
0bd290  andb RL4,#0x7f
0bd294  movb 0xf433,RL4
0bd298  cmpb RL4,0xf432
0bd29c  jmpr cc_NE,0x0bd2ae
0bd29e  bset 0xfd96.0x7
0bd2a0  movb RL5,0xf432
0bd2a4  addb RL5,#0x1
0bd2a6  andb RL5,#0x7f
0bd2aa  movb 0xf432,RL5
0bd2ae  LAB_0bd2ae: movb RL4,#0x39
0bd2b2  movbz r5,0xf433
0bd2b6  movb [r5+#0xf456],RL4
0bd2ba  movb RL4,0xf433
0bd2be  addb RL4,#0x1
0bd2c0  andb RL4,#0x7f
0bd2c4  movb 0xf433,RL4
0bd2c8  cmpb RL4,0xf432
0bd2cc  jmpr cc_NE,0x0bd2de
0bd2ce  bset 0xfd96.0x7
0bd2d0  movb RL5,0xf432
0bd2d4  addb RL5,#0x1
0bd2d6  andb RL5,#0x7f
0bd2da  movb 0xf432,RL5
0bd2de  LAB_0bd2de: rets
*/
