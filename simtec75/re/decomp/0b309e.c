// cam_ex_monitor_task @ 0b309e  (14 bytes)

/* Task 0x37, two times per engine cycle: checks the exhaust cam sensor (0b32d2) and updates the cam
   fault summary (0b336c), once crk_cam_monitor has run after a start (0xFD8E.1) */

void cam_ex_monitor_task(void)

{
  if ((v_crk_flags2 & 2) != 0) {
    cam_ex_monitor();
    cam_fault_summary();
  }
  return;
}


/* ---- disassembly ----
0b309e  jnb 0xfd8e.0x1,0x0b30aa
0b30a2  calls 0x0b32d2
0b30a6  calls 0x0b336c
0b30aa  LAB_0b30aa: rets
*/
