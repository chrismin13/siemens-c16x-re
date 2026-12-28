// thr_limp_timer_start @ 0ad0e8  (16 bytes)

/* key-off with the engine running: if cal 70349 is not 0, sets FD28.14 and starts timer F640 with
   it, so the throttle follows run-down curve 720FE; called from 0dfc12 */

void thr_limp_timer_start(void)

{
  if (c_thr_keyoff_time != 0) {
    v_mon_faults_c = v_mon_faults_c | 0x4000;
    DAT_00f640 = (ushort)c_thr_keyoff_time;
  }
  return;
}


/* ---- disassembly ----
0ad0e8  movb RL1,0x349
0ad0ec  jmpr cc_EQ,0x0ad0f6
0ad0ee  bset 0xfd28.0xe
0ad0f0  movbz r12,RL1
0ad0f2  mov 0xf640,r12
0ad0f6  LAB_0ad0f6: rets
*/
