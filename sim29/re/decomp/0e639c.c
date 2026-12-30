// ign_coil_diag_init @ 0e639c  (68 bytes)

/* Boot init for 2-coil primary-current/burn-time diagnostic: loads cal scalars 0xF1F75..0xF1F86
   into 0xF546..0xF547 and 0xF8BE..0xF8C6, initializes flags 0xFDA2/0xFD9E */

void ign_coil_diag_init(void)

{
  ushort uVar1;
  
  DAT_00f547 = DAT_0f1f76;
  DAT_00f546 = DAT_0f1f75;
  DAT_00f8be = DAT_0f1f86;
  DAT_00f8c0 = DAT_0f1f78;
  DAT_00f8c2 = DAT_0f1f7a;
  DAT_00f8c4 = DAT_0f1f7c;
  DAT_00f8c6 = DAT_0f1f7e;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xfffd;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 | 0x10;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xffdf;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xfbff;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0e639c  movb RL4,0x1f76
0e63a0  movb 0xf547,RL4
0e63a4  movb RL5,0x1f75
0e63a8  movb 0xf546,RL5
0e63ac  mov r4,0x1f86
0e63b0  mov 0xf8be,r4
0e63b4  mov r5,0x1f78
0e63b8  mov 0xf8c0,r5
0e63bc  mov r2,0x1f7a
0e63c0  mov 0xf8c2,r2
0e63c4  mov r3,0x1f7c
0e63c8  mov 0xf8c4,r3
0e63cc  mov r1,0x1f7e
0e63d0  mov 0xf8c6,r1
0e63d4  bclr 0xfda2.0x1
0e63d6  bset 0xfda2.0x4
0e63d8  bclr 0xfda2.0x5
0e63da  bclr 0xfd9e.0xa
0e63dc  bclr 0xfd9e.0xb
0e63de  rets
*/
