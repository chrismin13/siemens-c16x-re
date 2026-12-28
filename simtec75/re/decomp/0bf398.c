// cam_in_track_fault_rep @ 0bf398  (42 bytes)

/* report intake cam tracking fault id 0x64 (P0011 sym 6) -> FDAA.4 */

void cam_in_track_fault_rep(byte param_1)

{
  if (param_1 != 0) {
    if ((param_1 & 0x20) == 0) {
      obd_fault_report_deb(100,0);
    }
    else {
      obd_fault_report_deb(100,6);
    }
    DAT_00fdaa = DAT_00fdaa & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  }
  PSW = PSW & 0xffbf | ((DAT_00fdaa & 0x10) >> 4) << 6;
  return;
}


/* ---- disassembly ----
0bf398  mov r1,r12
0bf39a  cmpb RL1,#0x0
0bf39c  jmpr cc_EQ,0x0bf3bc
0bf39e  jb r1.0x5,0x0bf3ae
0bf3a2  mov r12,#0x64
0bf3a6  mov r13,#0x0
0bf3a8  calls 0x0b6b68
0bf3ac  jmpr cc_UC,0x0bf3b8
0bf3ae  LAB_0bf3ae: mov r12,#0x64
0bf3b2  mov r13,#0x6
0bf3b4  calls 0x0b6b68
0bf3b8  LAB_0bf3b8: bmov 0xfdaa.0x4,0xfd9c.0x1
0bf3bc  LAB_0bf3bc: bmov 0xff10.0x6,0xfdaa.0x4
0bf3c0  rets
*/
