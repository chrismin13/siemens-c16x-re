// can1_diag_tx_7e8_cb @ 0a2c14  (1 bytes)

/* *GAP* CAN1 MO13 (0x7E8) OBD/KWP ISO-TP TX completion callback (desc table 0x904C6[23]) */

void can1_diag_tx_7e8_cb(void)

{
  v_kwp_buf_ptr = 0xc170;
  v_kwp_rx_ptr_sav = 0xc170;
  v_kwp_msg_len = 0;
  return;
}


/* ---- disassembly ----
*/
