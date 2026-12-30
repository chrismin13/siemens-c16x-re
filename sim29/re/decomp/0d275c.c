// sys_task_0a_seg_c @ 0d275c  (26 bytes)

/* Task 0x0A (segment Q1 group C): coil diag DTC 0b412e, 0aff9a, spark angle 0b28a4/0b2d82, cyl-cut
   torque eff 0d8f0c, 09d18e */

void sys_task_0a_seg_c(void)

{
  ign_coil_diag_dtc();
  ign_start_adv();
  ign_cyl_angle_final();
  ign_cyl_angle_final_lo();
  tq_cyl_cut_eff();
  ac_pulse_seg_dec();
  return;
}


/* ---- disassembly ----
0d275c  calls 0x0b412e
0d2760  calls 0x0aff9a
0d2764  calls 0x0b28a4
0d2768  calls 0x0b2d82
0d276c  calls 0x0d8f0c
0d2770  calls 0x09d18e
0d2774  rets
*/
