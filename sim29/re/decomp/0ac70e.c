// FUN_0ac70e @ 0ac70e  (90 bytes)

void FUN_0ac70e(void)

{
  ushort uVar1;
  
  DAT_00e113 = 0;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xefff;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 | 0x2000;
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 | 0x4000;
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 | 0x2000;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fdc4;
    DAT_00fdc4 = uVar1 | 0x1000;
  }
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 | 0x200;
  *(undefined1 *)(uint3)(DAT_00f431 - 0xbca) = 0x44;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == DAT_00f430) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    DAT_00f430 = DAT_00f430 + 1 & 0x1f;
  }
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0xfbff;
  DAT_00e114 = DAT_001960;
  DAT_00e115 = DAT_001956;
  return;
}


/* ---- disassembly ----
0ac70e  movb 0xe113,0xff1c
0ac712  bclr 0xfd2e.0xb
0ac714  bclr 0xfd2e.0xc
0ac716  bset 0xfd2e.0xd
0ac718  bset 0xfd2e.0xe
0ac71a  bset 0xfd9c.0xd
0ac71c  jb 0xfd9c.0xc,0x0ac722
0ac720  bset 0xfdc4.0xc
0ac722  LAB_0ac722: bset 0xfd2e.0x9
0ac724  movb RL4,#0x44
0ac728  movbz r5,0xf431
0ac72c  movb [r5+#0xf436],RL4
0ac730  movb RL4,0xf431
0ac734  addb RL4,#0x1
0ac736  andb RL4,#0x1f
0ac73a  movb 0xf431,RL4
0ac73e  cmpb RL4,0xf430
0ac742  jmpr cc_NE,0x0ac754
0ac744  bset 0xfd96.0x6
0ac746  movb RL5,0xf430
0ac74a  addb RL5,#0x1
0ac74c  andb RL5,#0x1f
0ac750  movb 0xf430,RL5
0ac754  LAB_0ac754: bclr 0xfd2e.0xa
0ac756  movb RL4,0x1960
0ac75a  movb 0xe114,RL4
0ac75e  movb RL5,0x1956
0ac762  movb 0xe115,RL5
0ac766  rets
*/
