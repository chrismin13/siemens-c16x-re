// cam_evt_enable @ 0bfcda  (6 bytes)

/* enable scheduler events 5 and 6 (v_sched_evt_enable |= 0x60) at startup */

void cam_evt_enable(void)

{
  v_sched_evt_enable = v_sched_evt_enable | 0x60;
  return;
}


/* ---- disassembly ----
0bfcda  bset 0xfdf6.0x6
0bfcdc  bset 0xfdf6.0x5
0bfcde  rets
*/
