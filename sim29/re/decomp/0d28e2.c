// sys_task_17_10ms_can_tx @ 0d28e2  (18 bytes)

/* Task 0x17 (10 ms Q1 2nd task): CAN1 TX scheduler & app signals 0a1086, 0a6ac8 */

void sys_task_17_10ms_can_tx(void)

{
  char cVar1;
  
  cVar1 = DAT_00e072;
  if (cVar1 == '\0') {
    can1_tx_sched_10ms();
    can_diag_en_10ms();
  }
  return;
}


/* ---- disassembly ----
0d28e2  movb RL4,0xe072
0d28e6  cmpb RL4,#0x0
0d28e8  jmpr cc_NE,0x0d28f2
0d28ea  calls 0x0a1086
0d28ee  calls 0x0a6ac8
0d28f2  LAB_0d28f2: rets
*/
