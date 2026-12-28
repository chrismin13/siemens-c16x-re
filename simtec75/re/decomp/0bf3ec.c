// cam_ex_slow_fault_rep @ 0bf3ec  (42 bytes)

/* report exhaust cam slow-response fault id 0x63 (P0014 sym 7) -> FDAA.3 */

void cam_ex_slow_fault_rep(byte param_1)

{
  if (param_1 != 0) {
    if ((param_1 & 0x20) == 0) {
      obd_fault_report_deb(99,0);
    }
    else {
      obd_fault_report_deb(99,7);
    }
    DAT_00fdaa = DAT_00fdaa & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  }
  PSW = PSW & 0xffbf | ((DAT_00fdaa & 8) >> 3) << 6;
  return;
}


/* ---- disassembly ----
0bf3ec  mov r1,r12
0bf3ee  cmpb RL1,#0x0
0bf3f0  jmpr cc_EQ,0x0bf410
0bf3f2  jb r1.0x5,0x0bf402
0bf3f6  mov r12,#0x63
0bf3fa  mov r13,#0x0
0bf3fc  calls 0x0b6b68
0bf400  jmpr cc_UC,0x0bf40c
0bf402  LAB_0bf402: mov r12,#0x63
0bf406  mov r13,#0x7
0bf408  calls 0x0b6b68
0bf40c  LAB_0bf40c: bmov 0xfdaa.0x3,0xfd9c.0x1
0bf410  LAB_0bf410: bmov 0xff10.0x6,0xfdaa.0x3
0bf414  rets
*/
