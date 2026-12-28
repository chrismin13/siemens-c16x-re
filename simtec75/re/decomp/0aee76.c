// ac_relay_on_cb @ 0aee76  (10 bytes)

/* end of the switch-on delay (10 ms timer 0xF5FA, c_ac_relay_on_delay): closes the compressor relay
    */

void ac_relay_on_cb(void)

{
  ac_relay_set(1);
  v_ac_flags = v_ac_flags & 0xfbff;
  return;
}


/* ---- disassembly ----
0aee76  mov r12,#0x1
0aee78  calls 0x0aefc6
0aee7c  bclr 0xfd9a.0xa
0aee7e  rets
*/
