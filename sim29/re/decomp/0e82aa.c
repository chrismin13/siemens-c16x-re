// io_cc28_app1_init @ 0e82aa  (64 bytes)

/* Init CC28 (P7.4) Ford APP1 accelerator-pedal PWM capture on T8 (edge polarity from P7.4 ->
   CCM7[3:0]=0xA/0x9, ESFR CC28IC=0x60), clears 0xF42B and snapshots T8 into 0xF790/0xF78E */

void io_cc28_app1_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd94;
  DAT_00fd94 = uVar2 & 0xff7f;
  uVar2 = DAT_00fd94;
  DAT_00fd94 = uVar2 & 0xffbf;
  uVar2 = DAT_00fd94;
  DAT_00fd94 = uVar2 | 0x100;
  uVar2 = DAT_00fd94;
  DAT_00fd94 = uVar2 & 0xfbff;
  DAT_00f42b = 0;
  uVar1 = T1;
  DAT_00f790 = uVar1;
  uVar1 = DAT_00f790;
  DAT_00f78e = uVar1;
  uVar2 = DP7;
  DP7 = uVar2 & 0xffef;
  uVar2 = DP7;
  DP7 = uVar2 & 0xffef;
  uVar3 = P7;
  uVar2 = DAT_00fd94;
  DAT_00fd94 = uVar2 & 0xfdff | ((uVar3 & 0x10) >> 4) << 9;
  uVar1 = DAT_00fd94;
  if (((byte)((ushort)uVar1 >> 8) & 2) == 2) {
    uVar2 = CCM7;
    CCM7 = uVar2 & 0xfff5 | 0xf;
  }
  else {
    uVar2 = CCM7;
    CCM7 = uVar2 & 0xfff6 | 0xf;
  }
  CC0IC = 0x60;
  return;
}


/* ---- disassembly ----
0e82aa  bclr 0xfd94.0x7
0e82ac  bclr 0xfd94.0x6
0e82ae  bset 0xfd94.0x8
0e82b0  bclr 0xfd94.0xa
0e82b2  movb 0xf42b,0xff1c
0e82b6  extr #0x1
0e82b8  mov 0xf790,0xfe52
0e82bc  mov r4,0xf790
0e82c0  mov 0xf78e,r4
0e82c4  extr #0x1
0e82c6  bclr 0xffd2.0x4
0e82c8  bclr 0xffd2.0x4
0e82ca  bmov 0xfd94.0x9,0xffd0.0x4
0e82ce  movb RL4,#0x0
0e82d0  bmov r4.0x0,0xfd94.0x9
0e82d4  cmpb RL4,#0x1
0e82d6  jmpr cc_NE,0x0e82de
0e82d8  bfldl 0xff28,#0xa,#0xf
0e82dc  jmpr cc_UC,0x0e82e2
0e82de  LAB_0e82de: bfldl 0xff28,#0x9,#0xf
0e82e2  LAB_0e82e2: extr #0x1
0e82e4  mov 0xff78,#0x60
0e82e8  rets
*/
