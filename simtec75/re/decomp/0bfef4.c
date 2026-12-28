// knk_sensor_fault_rep @ 0bfef4  (44 bytes)

/* report knock sensor circuit fault id 0x16 (P0325 sym 4/0) on cyl 0 -> FDA0.6 */

void knk_sensor_fault_rep(void)

{
  if (v_knk_cyl_slot == '\0') {
    if (((v_knk_flags & 0x10) == 0) && ((v_knk_flags & 4) == 0)) {
      obd_fault_report_deb(0x16,0);
    }
    else {
      obd_fault_report_deb(0x16,4);
    }
    DAT_00fda0 = DAT_00fda0 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
    v_knk_flags = v_knk_flags | 0x10;
  }
  return;
}


/* ---- disassembly ----
0bfef4  movb RL1,0xca5e
0bfef8  jmpr cc_NE,0x0bff1e
0bfefa  jb 0xfdae.0x4,0x0bff02
0bfefe  jnb 0xfdae.0x2,0x0bff0e
0bff02  caseD_ae: mov r12,#0x16
0bff06  mov r13,#0x4
0bff08  calls 0x0b6b68
0bff0c  jmpr cc_UC,0x0bff18
0bff0e  LAB_0bff0e: mov r12,#0x16
0bff12  mov r13,#0x0
0bff14  calls 0x0b6b68
0bff18  LAB_0bff18: bmov 0xfda0.0x6,0xfd9c.0x1
0bff1c  bset 0xfdae.0x4
0bff1e  LAB_0bff1e: rets
*/
