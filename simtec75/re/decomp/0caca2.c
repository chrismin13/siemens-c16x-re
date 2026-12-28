// misf_adapt_delay_100ms @ 0caca2  (12 bytes)

/* task 0x64 (100 ms): decrements crank-wheel adaptation re-enable delay 0xCB04 */

void misf_adapt_delay_100ms(void)

{
  if (v_misf_adapt_delay != '\0') {
    v_misf_adapt_delay = v_misf_adapt_delay + -1;
  }
  return;
}


/* ---- disassembly ----
0caca2  movb RL1,0xcb04
0caca6  jmpr cc_EQ,0x0cacac
0caca8  addb 0xcb04,0xff1e
0cacac  LAB_0cacac: rets
*/
