// ac_relay_off_cb @ 0aee80  (10 bytes)

/* end of the switch-off delay (10 ms timer 0xF5FC, c_ac_relay_off_delay): OPENS the compressor
   relay. CORRECTS ac_relay_on_cb2 in 05_0aa.tsv: it calls ac_relay_set(0) */

void ac_relay_off_cb(void)

{
  ac_relay_set(0);
  v_ac_flags = v_ac_flags & 0xf7ff;
  return;
}


/* ---- disassembly ----
0aee80  mov r12,#0x0
0aee82  calls 0x0aefc6
0aee86  bclr 0xfd9a.0xb
0aee88  rets
*/
