// can_rx_timeout_clear @ 0b26cc  (20 bytes)

/* A supervised CAN message is back: clears 0xFD38.4 (0x382) or 0xFD38.5 (0x380) (0b26cc). Called by
   can_drv_ctrl_sm code 0x30 */

void can_rx_timeout_clear(char param_1)

{
  if (param_1 != '\x02') {
    if (param_1 == '\x03') {
      v_can_rx_flags = v_can_rx_flags & 0xffdf;
    }
    return;
  }
  v_can_rx_flags = v_can_rx_flags & 0xffef;
  return;
}


/* ---- disassembly ----
0b26cc  mov r1,r12
0b26ce  cmpb RL1,#0x2
0b26d0  jmpr cc_EQ,0x0b26d8
0b26d2  cmpb RL1,#0x3
0b26d4  jmpr cc_EQ,0x0b26dc
0b26d6  jmpr cc_UC,0x0b26de
0b26d8  LAB_0b26d8: bclr 0xfd38.0x4
0b26da  rets
0b26dc  LAB_0b26dc: bclr 0xfd38.0x5
0b26de  LAB_0b26de: rets
*/
