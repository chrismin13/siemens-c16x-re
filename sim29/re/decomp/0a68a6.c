// can_rx_tcm_defaults @ 0a68a6  (190 bytes)

/* Resets all TCM RX signals (0x220/0x222/0x3E9) including 0xC94E..5A/6E/70 and 0xE09D..A5/BB/BC to
   safe timeout defaults */

void can_rx_tcm_defaults(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 | 0x400;
  DAT_00c94e = 0x200;
  DAT_00c950 = 0;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 | 0x1000;
  DAT_00c952 = 0;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 | 0x2000;
  DAT_00c954 = 0;
  v_can_tcm_gear_ratio = 0xfff;
  DAT_00e09d = 0;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xffbf;
  DAT_00c956 = 0;
  DAT_00c958 = 0x1fff;
  DAT_00e0bb = 0xff;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xffdf;
  DAT_00e09f = 0;
  DAT_00e09e = 0;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0x7fff;
  DAT_00c95a = 0;
  DAT_00c970 = 0;
  uVar1 = v_can_tx_flags;
  v_can_tx_flags = uVar1 & 0xff7f;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfbff;
  uVar1 = v_baro_hist_flags;
  v_baro_hist_flags = uVar1 & 0x7fff;
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 & 0xffef;
  DAT_00e0a0 = 0xf;
  DAT_00e0a1 = 0x10;
  DAT_00e0a2 = 0x2f;
  DAT_00e0a3 = 0x82;
  DAT_00e0bc = 0xff;
  DAT_00e0a4 = 0xff;
  DAT_00e0a5 = 0xff;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 | 0x2000;
  return;
}


/* ---- disassembly ----
0a68a6  mov r4,#0x400
0a68aa  or 0xc946,r4
0a68ae  mov r4,#0x200
0a68b2  mov 0xc94e,r4
0a68b6  mov 0xc950,0xff1c
0a68ba  mov r5,#0x1000
0a68be  or 0xc946,r5
0a68c2  mov 0xc952,0xff1c
0a68c6  mov r2,#0x2000
0a68ca  or 0xc946,r2
0a68ce  mov 0xc954,0xff1c
0a68d2  mov r2,#0xfff
0a68d6  mov 0xc96e,r2
0a68da  movb 0xe09d,0xff1c
0a68de  mov r3,#0xffbf
0a68e2  and 0xc948,r3
0a68e6  mov 0xc956,0xff1c
0a68ea  mov r1,#0x1fff
0a68ee  mov 0xc958,r1
0a68f2  movb 0xe0bb,0xff1e
0a68f6  mov r2,#0xffdf
0a68fa  and 0xc948,r2
0a68fe  movb 0xe09f,0xff1c
0a6902  movb 0xe09e,0xff1c
0a6906  mov r2,#0x7fff
0a690a  and 0xc946,r2
0a690e  mov 0xc95a,0xff1c
0a6912  mov 0xc970,0xff1c
0a6916  mov r2,#0xff7f
0a691a  and 0xc966,r2
0a691e  mov r2,#0xfbff
0a6922  and 0xc948,r2
0a6926  bclr 0xfd1c.0xf
0a6928  mov r2,#0xffef
0a692c  and 0xc94a,r2
0a6930  movb RL4,#0xf
0a6932  movb 0xe0a0,RL4
0a6936  movb RL5,#0x10
0a693a  movb 0xe0a1,RL5
0a693e  movb RL3,#0x2f
0a6942  movb 0xe0a2,RL3
0a6946  movb RL2,#0x82
0a694a  movb 0xe0a3,RL2
0a694e  movb 0xe0bc,0xff1e
0a6952  movb 0xe0a4,0xff1e
0a6956  movb 0xe0a5,0xff1e
0a695a  mov r4,#0x2000
0a695e  or 0xc948,r4
0a6962  rets
*/
