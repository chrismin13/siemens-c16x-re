// fuel_pump_on_count @ 0d53d8  (34 bytes)

/* Every 10 ms after the pump came on (task 8): 0xCBD7 + 1 until an injector has given its first
   pulse and its output was read back (0xCD27) or 1 s is over; then sets FD78.2 and stops. FD78.2 is
   what the misfire monitor waits for (0c6b72) */

void fuel_pump_on_count(void)

{
  if ((v_inj_out_seen == '\0') && (v_pump_on_10ms < 100)) {
    v_pump_on_10ms = v_pump_on_10ms + 1;
    v_odrv_fault4 = 0;
    return;
  }
  DAT_00fd78 = DAT_00fd78 | 4;
  DAT_00f5f4 = 0;
  return;
}


/* ---- disassembly ----
0d53d8  movb RL1,0xcd27
0d53dc  jmpr cc_NE,0x0d53f2
0d53de  movb RL2,0xcbd7
0d53e2  cmpb RL2,#0x64
0d53e6  jmpr cc_NC,0x0d53f2
0d53e8  subb 0xcbd7,0xff1e
0d53ec  movb 0xcd50,0xff1c
0d53f0  rets
0d53f2  LAB_0d53f2: bset 0xfd78.0x2
0d53f4  mov 0xf5f4,0xff1c
0d53f8  rets
*/
