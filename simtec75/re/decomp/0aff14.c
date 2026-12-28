// can_tx_init @ 0aff14  (48 bytes)

/* Boot of the HS-CAN application, from sys_app_init 0dcf36: start values for the gearbox, ESP and
   body signals (0b0c06, 0b2be0, 0b0f98), then 0xD132 = 300 / 10 = 30 (10 = period of message 0x410
   in 10 ms steps, program 0x93356), so the first 3 s of 0x410 are marked as start, and CAN1 on
   (code 0x13) (0aff14). CORRECTS "300/cal": the 10 is in the program */

void can_tx_init(void)

{
  can_rx_init_a();
  can_esp_rx_defaults();
  can_rx_init_b();
  DAT_00d132 = 300 / DAT_093356;
  DAT_00d120 = 0x13;
  can_api_request(0xd120,DAT_00d132);
  return;
}


/* ---- disassembly ----
0aff14  calls 0x0b0c06
0aff18  calls 0x0b2be0
0aff1c  calls 0x0b0f98
0aff20  movbz r12,0xb356
0aff24  mov 0xfe0e,#0x12c
0aff28  div r12
0aff2a  mov 0xd132,0xfe0e
0aff2e  mov r13,0xfe0e
0aff32  movb RL1,#0x13
0aff36  movb 0xd120,RL1
0aff3a  mov r12,#0xd120
0aff3e  calls 0x0981f2
0aff42  rets
*/
