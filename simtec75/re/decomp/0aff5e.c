// can_rx_state_clear @ 0aff5e  (50 bytes)

/* Clears the error counters and fault latches of the received CAN messages (0xC77E..0xC7B3,
   0xFD34.1, 0xFD32.4) when the ignition is switched off; this is the only place where the latch of
   message 0x380 is released (called from 0dfe20) */

void can_rx_state_clear(void)

{
  v_esp_msg_error = 0;
  DAT_00c7b1 = 0;
  DAT_00c7b2 = 0;
  DAT_00c7b3 = 0;
  DAT_00c785 = 0;
  DAT_00c783 = 0;
  DAT_00c77e = 0;
  DAT_00c784 = 0;
  DAT_00c789 = 0;
  DAT_00c788 = 0;
  DAT_00fd34 = DAT_00fd34 & 0xfffd;
  DAT_00fd32 = DAT_00fd32 & 0xffef;
  DAT_00c78a = 0;
  return;
}


/* ---- disassembly ----
0aff5e  movb 0xc7af,0xff1c
0aff62  movb 0xc7b1,0xff1c
0aff66  movb 0xc7b2,0xff1c
0aff6a  movb 0xc7b3,0xff1c
0aff6e  movb 0xc785,0xff1c
0aff72  movb 0xc783,0xff1c
0aff76  movb 0xc77e,0xff1c
0aff7a  movb 0xc784,0xff1c
0aff7e  movb 0xc789,0xff1c
0aff82  movb 0xc788,0xff1c
0aff86  bclr 0xfd34.0x1
0aff88  bclr 0xfd32.0x4
0aff8a  movb 0xc78a,0xff1c
0aff8e  rets
*/
