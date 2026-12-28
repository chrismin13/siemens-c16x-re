// sens_ect2_plaus_swtmr @ 0cf6ea  (20 bytes)

/* 100 ms soft-timer 19 callback: ECT2 plausibility timer expired -> reports P2182 (0x67) sym 4 */

void sens_ect2_plaus_swtmr(void)

{
  v_temp_flags = v_temp_flags & 0xdfff;
  obd_fault_report(0x67,4);
  DAT_00fdaa = DAT_00fdaa & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  v_temp_flags = v_temp_flags & 0xfbff;
  return;
}


/* ---- disassembly ----
0cf6ea  bclr 0xfd68.0xd
0cf6ec  mov r12,#0x67
0cf6f0  mov r13,#0x4
0cf6f2  calls 0x0b6f98
0cf6f6  bmov 0xfdaa.0x7,0xfd9c.0x1
0cf6fa  bclr 0xfd68.0xa
0cf6fc  rets
*/
