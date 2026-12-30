// inj_hw_init @ 0e6586  (174 bytes)

/* 4-cylinder injection HW init: configures injector channels 0..3 (P2.5/CC5, P2.6/CC6, P2.1/CC1,
   P2.4/CC4), clears skip/cut state 0xF8FC..0xF904, 0xF557..0xF55A, sets 0xFDD0 bits (S75 095eda) */

void inj_hw_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 | 0x400;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xfdff;
  DAT_00f8fe = 0;
  v_inj_skip_rot = 8;
  DAT_00f54a = 0xf;
  uVar1 = v_inj_fired_flags;
  v_inj_fired_flags = uVar1 | 1;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xefff;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xdfff;
  DAT_00f900 = 0;
  v_inj_cyl_state = 0;
  uVar1 = v_inj_fired_flags;
  v_inj_fired_flags = uVar1 | 2;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0xbfff;
  uVar1 = DAT_00fda2;
  DAT_00fda2 = uVar1 & 0x7fff;
  DAT_00f902 = 0;
  DAT_00f558 = 0;
  uVar1 = v_inj_fired_flags;
  v_inj_fired_flags = uVar1 | 4;
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xfffe;
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xfffd;
  DAT_00f904 = 0;
  DAT_00f559 = 0;
  uVar1 = v_inj_fired_flags;
  v_inj_fired_flags = uVar1 | 8;
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xfffb;
  uVar1 = DAT_00fda4;
  DAT_00fda4 = uVar1 & 0xfff7;
  DAT_00f906 = 0;
  DAT_00f55a = 0;
  CC25 = 0xfff;
  SSCTIC = 0x5a;
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xffaf | 0xf0;
  SSCEIC = 0;
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xfff;
  SSCEIC = 0x4a;
  CC5IC = 0;
  CC5 = 0xfff;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf0;
  CC5IC = 0x5c;
  CC6IC = 0;
  CC6 = 0xfff;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xf0ff;
  CC6IC = 0x5d;
  CC1IC = 0;
  CC1 = 0xfff;
  uVar1 = CCM0;
  CCM0 = uVar1 | 0xf0;
  CC1IC = 0x5e;
  CC4IC = 0;
  CC4 = 0xfff;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf;
  CC4IC = 0x5f;
  return;
}


/* ---- disassembly ----
0e6586  bset 0xfda2.0xa
0e6588  bclr 0xfda2.0xb
0e658a  bclr 0xfda2.0x9
0e658c  mov 0xf8fe,0xff1c
0e6590  mov r4,#0x8
0e6592  mov 0xf8fc,r4
0e6596  movb RL4,#0xf
0e6598  movb 0xf54a,RL4
0e659c  bset 0xfdd0.0x0
0e659e  bclr 0xfda2.0xc
0e65a0  bclr 0xfda2.0xd
0e65a2  mov 0xf900,0xff1c
0e65a6  movb 0xf557,0xff1c
0e65aa  bset 0xfdd0.0x1
0e65ac  bclr 0xfda2.0xe
0e65ae  bclr 0xfda2.0xf
0e65b0  mov 0xf902,0xff1c
0e65b4  movb 0xf558,0xff1c
0e65b8  bset 0xfdd0.0x2
0e65ba  bclr 0xfda4.0x0
0e65bc  bclr 0xfda4.0x1
0e65be  mov 0xf904,0xff1c
0e65c2  movb 0xf559,0xff1c
0e65c6  bset 0xfdd0.0x3
0e65c8  bclr 0xfda4.0x2
0e65ca  bclr 0xfda4.0x3
0e65cc  mov 0xf906,0xff1c
0e65d0  movb 0xf55a,0xff1c
0e65d4  mov 0xfe72,#0xfff
0e65d8  extr #0x1
0e65da  mov 0xff72,#0x5a
0e65de  bfldl 0xff26,#0x50,#0xf0
0e65e2  extr #0x1
0e65e4  mov 0xff76,#0x0
0e65e8  bfldh 0xff26,#0xf0,#0x0
0e65ec  extr #0x1
0e65ee  mov 0xff76,#0x4a
0e65f2  mov 0xff82,#0x0
0e65f6  mov 0xfe8a,#0xfff
0e65fa  bfldl 0xff54,#0x0,#0xf0
0e65fe  mov 0xff82,#0x5c
0e6602  mov 0xff84,#0x0
0e6606  mov 0xfe8c,#0xfff
0e660a  bfldh 0xff54,#0xf,#0x0
0e660e  mov 0xff84,#0x5d
0e6612  mov 0xff7a,#0x0
0e6616  mov 0xfe82,#0xfff
0e661a  bfldl 0xff52,#0x0,#0xf0
0e661e  mov 0xff7a,#0x5e
0e6622  mov 0xff80,#0x0
0e6626  mov 0xfe88,#0xfff
0e662a  bfldl 0xff54,#0x0,#0xf
0e662e  mov 0xff80,#0x5f
0e6632  rets
*/
