// ac_req_hold_timer_cb @ 09d744  (4 bytes)

/* 100 ms soft-timer 4 callback (0xF80E, table 0x90802): clears A/C request hold bit
   v_mon_flags_fd18.4 */

void ac_req_hold_timer_cb(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd18;
  v_mon_flags_fd18 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09d744  bclr 0xfd18.0x4
09d746  rets
*/
