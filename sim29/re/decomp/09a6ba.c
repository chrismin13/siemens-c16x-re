// sys_sched_init @ 09a6ba  (24 bytes)

/* Initializes scheduler dividers from sys_main 0e9882: v_sched_div10=2, v_sched_div100=21,
   v_sched_div1s=200 (S75 097918) */

void sys_sched_init(void)

{
  v_sched_div10 = 2;
  v_sched_div100 = 0x15;
  v_sched_div1s = 200;
  return;
}


/* ---- disassembly ----
09a6ba  movb RL4,#0x2
09a6bc  movb 0xf42d,RL4
09a6c0  movb RL5,#0x15
09a6c4  movb 0xf42e,RL5
09a6c8  movb RL3,#0xc8
09a6cc  movb 0xf42f,RL3
09a6d0  rets
*/
