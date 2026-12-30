// can1_diag_rx_7df_cb @ 0a2c5c  (1 bytes)

/* *GAP* CAN1 MO15 (0x7DF) functional broadcast OBD/KWP ISO-TP RX callback (desc table 0x904C6[25]):
   queues task 0x20 (0a2a16) onto Q1 */

void can1_diag_rx_7df_cb(void)

{
  ushort uVar1;
  
  *(undefined1 *)((uint3)DAT_00f431 + 0xf436) = 0x20;
  DAT_00f431 = DAT_00f431 + 1 & 0x1f;
  if (DAT_00f431 == v_sched_q1_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x40;
    v_sched_q1_head = v_sched_q1_head + 1 & 0x1f;
  }
  return;
}


/* ---- disassembly ----
*/
