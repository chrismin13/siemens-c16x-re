// ac_pulse_20ms_task @ 09d19e  (16 bytes)

/* Task 0x2A (20 ms Q2): decrements A/C cold-start pulse timer 0xE019 down to 0 */

void ac_pulse_20ms_task(void)

{
  char cVar1;
  
  cVar1 = v_ac_pulse_tick_cnt;
  if (cVar1 != '\0') {
    v_ac_pulse_tick_cnt = cVar1 + -1;
  }
  return;
}


/* ---- disassembly ----
09d19e  movb RL4,0xe019
09d1a2  cmpb RL4,#0x0
09d1a4  jmpr cc_ULE,0x09d1ac
09d1a6  subb RL4,#0x1
09d1a8  movb 0xe019,RL4
09d1ac  LAB_09d1ac: rets
*/
