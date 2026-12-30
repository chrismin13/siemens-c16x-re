// can_rx_defaults_reset @ 0a4ebe  (14 bytes)

/* Resets all 3 Ford HS-CAN1 RX node groups to safe defaults: ABS/ESP (0a6596), IPC/BCM (0a61d0),
   and TCM (0a68a6) */

void can_rx_defaults_reset(void)

{
  can_rx_abs_defaults();
  can_rx_ipc_defaults();
  can_rx_tcm_defaults();
  return;
}


/* ---- disassembly ----
0a4ebe  calls 0x0a6596
0a4ec2  calls 0x0a61d0
0a4ec6  calls 0x0a68a6
0a4eca  rets
*/
