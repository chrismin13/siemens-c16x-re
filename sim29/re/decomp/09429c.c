// FUN_09429c @ 09429c  (74 bytes)

void FUN_09429c(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00e0f2 = 0;
  DAT_00e0f5 = 0xff;
  cVar1 = DAT_00e0f2;
  if (cVar1 != '\0') {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  uVar2 = DAT_00fd2c;
  DAT_00fd2c = uVar2 & 0xf7ff;
  uVar2 = DAT_00fd2c;
  DAT_00fd2c = uVar2 | 0x1000;
  uVar2 = DAT_00fd2c;
  if ((uVar2 & 0x800) != 0) {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  DAT_00e0f3 = 0;
  DAT_00e0f6 = 0xff;
  cVar1 = DAT_00e0f3;
  if (cVar1 != '\0') {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  DAT_00e0f4 = 0;
  DAT_00e0f7 = 0xff;
  cVar1 = DAT_00e0f4;
  if (cVar1 != '\0') {
    uVar2 = DAT_00fd9a;
    DAT_00fd9a = uVar2 | 0x80;
    uVar2 = DAT_00fdf0;
    DAT_00fdf0 = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09429c  movb 0xe0f2,0xff1c
0942a0  movb 0xe0f5,0xff1e
0942a4  movb RL4,0xe0f2
0942a8  cmpb RL4,#0x0
0942aa  jmpr cc_EQ,0x0942b0
0942ac  bset 0xfd9a.0x7
0942ae  bclr 0xfdf0.0xe
0942b0  LAB_0942b0: bclr 0xfd2c.0xb
0942b2  bset 0xfd2c.0xc
0942b4  jnb 0xfd2c.0xb,0x0942bc
0942b8  bset 0xfd9a.0x7
0942ba  bclr 0xfdf0.0xe
0942bc  LAB_0942bc: movb 0xe0f3,0xff1c
0942c0  movb 0xe0f6,0xff1e
0942c4  movb RL4,0xe0f3
0942c8  cmpb RL4,#0x0
0942ca  jmpr cc_EQ,0x0942d0
0942cc  bset 0xfd9a.0x7
0942ce  bclr 0xfdf0.0xe
0942d0  LAB_0942d0: movb 0xe0f4,0xff1c
0942d4  movb 0xe0f7,0xff1e
0942d8  movb RL4,0xe0f4
0942dc  cmpb RL4,#0x0
0942de  jmpr cc_EQ,0x0942e4
0942e0  bset 0xfd9a.0x7
0942e2  bclr 0xfdf0.0xe
0942e4  LAB_0942e4: rets
*/
