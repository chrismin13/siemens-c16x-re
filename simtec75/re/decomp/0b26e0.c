// can_busoff_indication @ 0b26e0  (28 bytes)

/* Bus status of the HS-CAN (R12): 3 = bus-off: 0xC7AE = 11 (sending stopped), 0xFD38.2 and 0xFDA8.2
   on; 0 = fine again: 0xFD38.2 off; 1 and 2 do nothing (0b26e0). Called by can_drv_ctrl_sm code
   0x22 */

void can_busoff_indication(char param_1)

{
  if (param_1 != '\x03') {
    if (param_1 == '\0') {
      v_can_rx_flags = v_can_rx_flags & 0xfffb;
    }
    return;
  }
  v_can_busoff_hold = 0xb;
  v_can_rx_flags = v_can_rx_flags | 4;
  v_flt_active_50 = v_flt_active_50 | 4;
  return;
}


/* ---- disassembly ----
0b26e0  mov r1,r12
0b26e2  cmpb RL1,#0x3
0b26e4  jmpr cc_EQ,0x0b26ec
0b26e6  cmpb RL1,#0x0
0b26e8  jmpr cc_EQ,0x0b26f8
0b26ea  jmpr cc_UC,0x0b26fa
0b26ec  LAB_0b26ec: movb RL1,#0xb
0b26ee  movb 0xc7ae,RL1
0b26f2  bset 0xfd38.0x2
0b26f4  bset 0xfda8.0x2
0b26f6  rets
0b26f8  LAB_0b26f8: bclr 0xfd38.0x2
0b26fa  LAB_0b26fa: rets
*/
