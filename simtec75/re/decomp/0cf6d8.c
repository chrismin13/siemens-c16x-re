// sens_ect_plaus_swtmr @ 0cf6d8  (18 bytes)

/* 100 ms soft-timer 18 callback: ECT plausibility timer expired -> reports P0115 (0x07) sym 4 */

void sens_ect_plaus_swtmr(void)

{
  v_temp_flags = v_temp_flags & 0xfffd;
  obd_fault_report(7,4);
  v_flt_present_bits = v_flt_present_bits & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  v_temp_flags = v_temp_flags & 0xfffe;
  return;
}


/* ---- disassembly ----
0cf6d8  bclr 0xfd68.0x1
0cf6da  mov r12,#0x7
0cf6dc  mov r13,#0x4
0cf6de  calls 0x0b6f98
0cf6e2  bmov 0xfd9e.0x7,0xfd9c.0x1
0cf6e6  bclr 0xfd68.0x0
0cf6e8  rets
*/
