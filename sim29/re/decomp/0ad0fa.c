// eng_overrun_dly_cb @ 0ad0fa  (4 bytes)

/* 10 ms timer 5 callback (0xF7DC): clears overrun fuel-cut entry delay active bit 0xFD32.6 */

void eng_overrun_dly_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_wot_io_flags;
  v_eng_wot_io_flags = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0ad0fa  bclr 0xfd32.0x6
0ad0fc  rets
*/
