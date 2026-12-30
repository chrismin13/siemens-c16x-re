// io_cc3_alt_mon_init @ 0e319c  (64 bytes)

/* Init CC3 (P2.3) Smart Charge ALT_MON input capture on T1: edge polarity from P2.3 into
   CCM0[15:12] (0xA/0x9), CC3IC=0x58, timeout 0xF930=T1+7500 (20 ms), 0xF92E=3000 (8 ms), 0xF563=4
    */

void io_cc3_alt_mon_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xefff;
  sVar3 = T1;
  DAT_00f930 = (short)&DAT_0f1d4c + sVar3;
  v_alt_mon_per = 3000;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfff7;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfff7;
  v_alt_mon_cap_st = 4;
  uVar4 = P2;
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xdfff | ((uVar4 & 8) >> 3) << 0xd;
  uVar2 = DAT_00fda4;
  if (((byte)((ushort)uVar2 >> 8) & 0x20) == 0x20) {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xfff | 0xa000;
  }
  else {
    uVar1 = CCM0;
    CCM0 = uVar1 & 0xfff | 0x9000;
  }
  CC3IC = 0x58;
  return;
}


/* ---- disassembly ----
0e319c  bclr 0xfda4.0xc
0e319e  mov r4,0xfe52
0e31a2  add r4,#0x1d4c
0e31a6  mov 0xf930,r4
0e31aa  mov r5,#0xbb8
0e31ae  mov 0xf92e,r5
0e31b2  extr #0x1
0e31b4  bclr 0xffc2.0x3
0e31b6  bclr 0xffc2.0x3
0e31b8  movb RL4,#0x4
0e31ba  movb 0xf563,RL4
0e31be  bmov 0xfda4.0xd,0xffc0.0x3
0e31c2  movb RL5,#0x0
0e31c4  bmov r5.0x0,0xfda4.0xd
0e31c8  cmpb RL5,#0x1
0e31ca  jmpr cc_NE,0x0e31d2
0e31cc  bfldh 0xff52,#0xf0,#0xa0
0e31d0  jmpr cc_UC,0x0e31d6
0e31d2  LAB_0e31d2: bfldh 0xff52,#0xf0,#0x90
0e31d6  LAB_0e31d6: mov 0xff7e,#0x58
0e31da  rets
*/
