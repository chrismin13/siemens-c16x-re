// obd_blink_timers_dec @ 0b69ce  (22 bytes)

/* Every 100 ms (0d522a): counts down 0xC812, the 4 s after ignition on during which blink codes and
   the output checks wait, and 0xC819, the lamp time from 70341 (0 here) */

void obd_blink_timers_dec(void)

{
  if (DAT_00c812 != '\0') {
    DAT_00c812 = DAT_00c812 + -1;
  }
  if (DAT_00c819 != '\0') {
    DAT_00c819 = DAT_00c819 + -1;
  }
  return;
}


/* ---- disassembly ----
0b69ce  movb RL1,0xc812
0b69d2  jmpr cc_EQ,0x0b69d8
0b69d4  addb 0xc812,0xff1e
0b69d8  LAB_0b69d8: movb RL1,0xc819
0b69dc  jmpr cc_EQ,0x0b69e2
0b69de  addb 0xc819,0xff1e
0b69e2  LAB_0b69e2: rets
*/
