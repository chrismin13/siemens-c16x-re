// can_busoff_recover_task @ 0e5dba  (18 bytes)

/* Task 0x22: sends code 0x28 (start/reinit) to can_drv_process 0e4e46 for CAN1 bus-off recovery */

void can_busoff_recover_task(void)

{
  DAT_00f9d0 = 0x28;
  can_drv_process(0xf9d0);
  return;
}


/* ---- disassembly ----
0e5dba  movb RL4,#0x28
0e5dbe  movb 0xf9d0,RL4
0e5dc2  mov r12,#0xf9d0
0e5dc6  calls 0x0e4e46
0e5dca  rets
*/
