// inj_hw_off @ 0e6634  (100 bytes)

/* All 4 injectors off: disables CC5IC, CC6IC, CC1IC, CC4IC, CC25IC, CC27IC, drives
   P2.5/P2.6/P2.1/P2.4 high (closed), sets injector states 0xF557..0xF55A=0x0E (S75 095f7e) */

void inj_hw_off(void)

{
  ushort uVar1;
  
  CC5IC = 0;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf0;
  uVar1 = DP2;
  DP2 = uVar1 & 0xffdf;
  uVar1 = P2;
  P2 = uVar1 | 0x20;
  uVar1 = DP2;
  DP2 = uVar1 | 0x20;
  v_inj_cyl_state = 0xe;
  CC6IC = 0;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xf0ff;
  uVar1 = DP2;
  DP2 = uVar1 & 0xffbf;
  uVar1 = P2;
  P2 = uVar1 | 0x40;
  uVar1 = DP2;
  DP2 = uVar1 | 0x40;
  DAT_00f558 = 0xe;
  CC1IC = 0;
  uVar1 = CCM0;
  CCM0 = uVar1 | 0xf0;
  uVar1 = DP2;
  DP2 = uVar1 & 0xfffd;
  uVar1 = P2;
  P2 = uVar1 | 2;
  uVar1 = DP2;
  DP2 = uVar1 | 2;
  DAT_00f559 = 0xe;
  CC4IC = 0;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf;
  uVar1 = DP2;
  DP2 = uVar1 & 0xffef;
  uVar1 = P2;
  P2 = uVar1 | 0x10;
  uVar1 = DP2;
  DP2 = uVar1 | 0x10;
  DAT_00f55a = 0xe;
  SSCTIC = 0;
  uVar1 = CCM6;
  CCM6 = uVar1 | 0xf0;
  SSCEIC = 0;
  return;
}


/* ---- disassembly ----
0e6634  mov 0xff82,#0x0
0e6638  bfldl 0xff54,#0x0,#0xf0
0e663c  extr #0x1
0e663e  bclr 0xffc2.0x5
0e6640  bset 0xffc0.0x5
0e6642  bset 0xffc2.0x5
0e6644  movb RL4,#0xe
0e6646  movb 0xf557,RL4
0e664a  mov 0xff84,#0x0
0e664e  bfldh 0xff54,#0xf,#0x0
0e6652  extr #0x1
0e6654  bclr 0xffc2.0x6
0e6656  bset 0xffc0.0x6
0e6658  bset 0xffc2.0x6
0e665a  movb 0xf558,RL4
0e665e  mov 0xff7a,#0x0
0e6662  bfldl 0xff52,#0x0,#0xf0
0e6666  extr #0x1
0e6668  bclr 0xffc2.0x1
0e666a  bset 0xffc0.0x1
0e666c  bset 0xffc2.0x1
0e666e  movb 0xf559,RL4
0e6672  mov 0xff80,#0x0
0e6676  bfldl 0xff54,#0x0,#0xf
0e667a  extr #0x1
0e667c  bclr 0xffc2.0x4
0e667e  bset 0xffc0.0x4
0e6680  bset 0xffc2.0x4
0e6682  movb 0xf55a,RL4
0e6686  extr #0x1
0e6688  mov 0xff72,#0x0
0e668c  bfldl 0xff26,#0x0,#0xf0
0e6690  extr #0x1
0e6692  mov 0xff76,#0x0
0e6696  rets
*/
