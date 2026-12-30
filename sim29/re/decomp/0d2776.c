// sys_task_0b_seg_d @ 0d2776  (22 bytes)

/* Task 0x0B (segment Q1 group D): 09feee, per-cyl wall-wetting 0d4bd0, segment fuel coord 0d3ca2,
   0adb8a */

void sys_task_0b_seg_d(void)

{
  undefined1 uVar1;
  
  eng_time_seg_cnt();
  uVar1 = DAT_00e2c3;
  fuel_cyl_wallfilm_seg(uVar1);
  fuel_task_seg_coord();
  fuel_cons_seg_integ();
  return;
}


/* ---- disassembly ----
0d2776  calls 0x09feee
0d277a  movbz r12,0xe2c3
0d277e  calls 0x0d4bd0
0d2782  calls 0x0d3ca2
0d2786  calls 0x0adb8a
0d278a  rets
*/
