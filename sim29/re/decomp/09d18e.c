// ac_pulse_seg_dec @ 09d18e  (16 bytes)

/* Segment hook (task 0x0A 0d275c): decrements A/C cold-start pulse segment counter 0xE018 down to 0
    */

void ac_pulse_seg_dec(void)

{
  char cVar1;
  
  cVar1 = v_ac_pulse_seg_cnt;
  if (cVar1 != '\0') {
    v_ac_pulse_seg_cnt = cVar1 + -1;
  }
  return;
}


/* ---- disassembly ----
09d18e  movb RL4,0xe018
09d192  cmpb RL4,#0x0
09d194  jmpr cc_ULE,0x09d19c
09d196  subb RL4,#0x1
09d198  movb 0xe018,RL4
09d19c  LAB_09d19c: rets
*/
