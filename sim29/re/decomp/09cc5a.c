// ac_pulse_crank_init @ 09cc5a  (24 bytes)

/* Crank-start hook (0ddd88): arms 10 ms soft-timer 1 (0xF7D4=2 -> 20 ms) and reloads A/C anti-seize
   pulse counters 0xE018=0xF196C (segments) & 0xE019=0xF17C3 (20 ms ticks) */

void ac_pulse_crank_init(void)

{
  DAT_00f7d4 = 2;
  v_ac_pulse_seg_cnt = DAT_0f196c;
  v_ac_pulse_tick_cnt = DAT_0f17c3;
  return;
}


/* ---- disassembly ----
09cc5a  mov r4,#0x2
09cc5c  mov 0xf7d4,r4
09cc60  movb RL4,0x196c
09cc64  movb 0xe018,RL4
09cc68  movb RL5,0x17c3
09cc6c  movb 0xe019,RL5
09cc70  rets
*/
