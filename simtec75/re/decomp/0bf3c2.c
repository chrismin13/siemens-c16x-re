// cam_ex_track_fault_rep @ 0bf3c2  (42 bytes)

/* report exhaust cam tracking fault id 0x62 (P0014 sym 6) -> FDAA.2 */

void cam_ex_track_fault_rep(byte param_1)

{
  if (param_1 != 0) {
    if ((param_1 & 0x20) == 0) {
      obd_fault_report_deb(0x62,0);
    }
    else {
      obd_fault_report_deb(0x62,6);
    }
    DAT_00fdaa = DAT_00fdaa & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  }
  PSW = PSW & 0xffbf | ((DAT_00fdaa & 4) >> 2) << 6;
  return;
}


/* ---- disassembly ----
0bf3c2  mov r1,r12
0bf3c4  cmpb RL1,#0x0
0bf3c6  jmpr cc_EQ,0x0bf3e6
0bf3c8  jb r1.0x5,0x0bf3d8
0bf3cc  mov r12,#0x62
0bf3d0  mov r13,#0x0
0bf3d2  calls 0x0b6b68
0bf3d6  jmpr cc_UC,0x0bf3e2
0bf3d8  LAB_0bf3d8: mov r12,#0x62
0bf3dc  mov r13,#0x6
0bf3de  calls 0x0b6b68
0bf3e2  LAB_0bf3e2: bmov 0xfdaa.0x2,0xfd9c.0x1
0bf3e6  LAB_0bf3e6: bmov 0xff10.0x6,0xfdaa.0x2
0bf3ea  rets
*/
