// sys_sched_div_init @ 097918  (20 bytes)

/* init dividers: CED4=1, CED5=2, F990=1 (first 10 ms and 1 s slots on 1st tick, first 100 ms slot
   on 2nd) */

void sys_sched_div_init(void)

{
  v_sched_div10ms = 1;
  v_sched_div100ms = 2;
  v_sched_div1s = 1;
  return;
}


/* ---- disassembly ----
097918  movb RL1,#0x1
09791a  movb 0xced4,RL1
09791e  movb RL2,#0x2
097920  movb 0xced5,RL2
097924  mov r12,#0x1
097926  mov 0xf990,r12
09792a  rets
*/
