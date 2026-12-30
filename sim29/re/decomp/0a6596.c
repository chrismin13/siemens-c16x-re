// can_rx_abs_defaults @ 0a6596  (86 bytes)

/* Resets all ABS/ESP RX signals (0x4B0/0x211/0x212) including 0xC95C/0xC95E and fault/intervention
   flags in 0xC946/0xC94A/0xC966 to safe timeout defaults */

void can_rx_abs_defaults(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 | 8;
  uVar1 = v_can_rx_flags_c;
  v_can_rx_flags_c = uVar1 | 4;
  v_can_abs_vss = 0xffff;
  v_can_esp_tq_req = 0xffff;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xf7ff;
  DAT_00e0b9 = 0;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfeff;
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 & 0xfdff;
  uVar1 = v_can_tx_flags;
  v_can_tx_flags = uVar1 & 0xffef;
  uVar1 = v_can_tx_flags;
  v_can_tx_flags = uVar1 & 0xffdf;
  uVar1 = v_can_tx_flags;
  v_can_tx_flags = uVar1 & 0xffbf;
  DAT_00e0ba = 0;
  uVar1 = v_can_rx_flags_a;
  v_can_rx_flags_a = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0a6596  mov r4,#0x8
0a6598  or 0xc94a,r4
0a659c  mov r4,#0x4
0a659e  or 0xc94a,r4
0a65a2  mov 0xc95c,0xff1e
0a65a6  mov 0xc95e,0xff1e
0a65aa  mov r4,#0xf7ff
0a65ae  and 0xc946,r4
0a65b2  movb 0xe0b9,0xff1c
0a65b6  mov r4,#0xfeff
0a65ba  and 0xc948,r4
0a65be  mov r4,#0xfdff
0a65c2  and 0xc948,r4
0a65c6  mov r4,#0xffef
0a65ca  and 0xc966,r4
0a65ce  mov r4,#0xffdf
0a65d2  and 0xc966,r4
0a65d6  mov r4,#0xffbf
0a65da  and 0xc966,r4
0a65de  movb 0xe0ba,0xff1c
0a65e2  mov r4,#0xfdff
0a65e6  and 0xc946,r4
0a65ea  rets
*/
