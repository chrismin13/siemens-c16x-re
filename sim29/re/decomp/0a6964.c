// can_rx_flag_set_init @ 0a6964  (8 bytes)

/* Sets CAN RX initialization flag bit 0xC948.3 (called from 0a6a04 and 0a6a30) */

void can_rx_flag_set_init(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_b;
  v_can_rx_flags_b = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0a6964  mov r4,#0x8
0a6966  or 0xc948,r4
0a696a  rets
*/
