// thr_diag_hbridge_5ms @ 0c7b78  (54 bytes)

/* task 0x42 (5 ms Q1 via 0d540a): reports throttle H-bridge/actuator current fault 0x40 (P2118)
   from 0xFD92.0 via obd_fault_report_deb, then clears 0xFD92.0 */

void thr_diag_hbridge_5ms(void)

{
  if (((((v_pwr_flags & 0x800) != 0) && ((v_eng_flags & 1) == 0)) && ((v_eng_flags & 2) == 0)) &&
     (((v_eng_flags2 & 0x100) == 0 && ((v_mon_faults_c & 0x40) == 0)))) {
    if ((DAT_00fd92 & 1) == 0) {
      obd_fault_report_deb(0x40,0);
    }
    else {
      obd_fault_report_deb(0x40,4);
    }
    DAT_00fda6 = DAT_00fda6 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  }
  DAT_00fd92 = DAT_00fd92 & 0xfffe;
  return;
}


/* ---- disassembly ----
0c7b78  jnb 0xfd8a.0xb,0x0c7baa
0c7b7c  jb 0xfdbe.0x0,0x0c7baa
0c7b80  jb 0xfdbe.0x1,0x0c7baa
0c7b84  jb 0xfdc2.0x8,0x0c7baa
0c7b88  jb 0xfd28.0x6,0x0c7baa
0c7b8c  jb 0xfd92.0x0,0x0c7b9c
0c7b90  mov r12,#0x40
0c7b94  mov r13,#0x0
0c7b96  calls 0x0b6b68
0c7b9a  jmpr cc_UC,0x0c7ba6
0c7b9c  LAB_0c7b9c: mov r12,#0x40
0c7ba0  mov r13,#0x4
0c7ba2  calls 0x0b6b68
0c7ba6  LAB_0c7ba6: bmov 0xfda6.0x0,0xfd9c.0x1
0c7baa  LAB_0c7baa: bclr 0xfd92.0x0
0c7bac  rets
*/
