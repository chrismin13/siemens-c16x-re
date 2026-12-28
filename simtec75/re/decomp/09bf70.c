// can2_nm_init @ 09bf70  (32 bytes)

/* Boot: network manager state 0xFB74 and the two mode states 0xFB70/0xFB72 = 0, 0xFD92.9 = 0
   (calibration tool may not be answered yet), error counters 0xCC52 to 0xCC54 = 0, send buffers
   emptied (09bf70) */

void can2_nm_init(void)

{
  DAT_00fb70 = 0;
  DAT_00fb72 = 0;
  v_can2_nm_state = 0;
  DAT_00fd92 = DAT_00fd92 & 0xfdff;
  DAT_00cc54 = 0;
  DAT_00cc53 = 0;
  DAT_00cc52 = 0;
  can2_buf_reset_entry();
  return;
}


/* ---- disassembly ----
09bf70  mov 0xfb70,0xff1c
09bf74  mov 0xfb72,0xff1c
09bf78  mov 0xfb74,0xff1c
09bf7c  bclr 0xfd92.0x9
09bf7e  movb 0xcc54,0xff1c
09bf82  movb 0xcc53,0xff1c
09bf86  movb 0xcc52,0xff1c
09bf8a  calls 0x09c362
09bf8e  rets
*/
