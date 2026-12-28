// can_rx_timeout_set @ 0b26b4  (24 bytes)

/* A supervised CAN message did not come for 250 ms: message 2 (0x382, gearbox) sets 0xFD38.4,
   message 3 (0x380, body) sets 0xFD38.5, only once 0xFD36.13 is on (0b26b4). Called by
   can_drv_ctrl_sm code 0x2F */

void can_rx_timeout_set(char param_1)

{
  if ((v_can_flags & 0x2000) != 0) {
    if (param_1 == '\x02') {
      v_can_rx_flags = v_can_rx_flags | 0x10;
      return;
    }
    if (param_1 == '\x03') {
      v_can_rx_flags = v_can_rx_flags | 0x20;
    }
  }
  return;
}


/* ---- disassembly ----
0b26b4  jnb 0xfd36.0xd,0x0b26ca
0b26b8  mov r1,r12
0b26ba  cmpb RL1,#0x2
0b26bc  jmpr cc_EQ,0x0b26c4
0b26be  cmpb RL1,#0x3
0b26c0  jmpr cc_EQ,0x0b26c8
0b26c2  jmpr cc_UC,0x0b26ca
0b26c4  LAB_0b26c4: bset 0xfd38.0x4
0b26c6  rets
0b26c8  LAB_0b26c8: bset 0xfd38.0x5
0b26ca  LAB_0b26ca: rets
*/
