// cam_diag_heal_all @ 0bf28c  (86 bytes)

/* heal all 7 cam mechanical/tracking fault ids (0x60..0x66) and update FDAA bits */

void cam_diag_heal_all(void)

{
  obd_fault_heal(0x61);
  DAT_00fdaa = DAT_00fdaa & 0xfffd | v_flt_status_tmp & 2;
  obd_fault_heal(0x60);
  DAT_00fdaa = DAT_00fdaa & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  obd_fault_heal(100);
  DAT_00fdaa = DAT_00fdaa & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  obd_fault_heal(0x62);
  DAT_00fdaa = DAT_00fdaa & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  obd_fault_heal(99);
  DAT_00fdaa = DAT_00fdaa & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  obd_fault_heal(0x66);
  DAT_00fdaa = DAT_00fdaa & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  obd_fault_heal(0x65);
  DAT_00fdaa = DAT_00fdaa & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  return;
}


/* ---- disassembly ----
0bf28c  mov r12,#0x61
0bf290  calls 0x0b7548
0bf294  bmov 0xfdaa.0x1,0xfd9c.0x1
0bf298  mov r12,#0x60
0bf29c  calls 0x0b7548
0bf2a0  bmov 0xfdaa.0x0,0xfd9c.0x1
0bf2a4  mov r12,#0x64
0bf2a8  calls 0x0b7548
0bf2ac  bmov 0xfdaa.0x4,0xfd9c.0x1
0bf2b0  mov r12,#0x62
0bf2b4  calls 0x0b7548
0bf2b8  bmov 0xfdaa.0x2,0xfd9c.0x1
0bf2bc  mov r12,#0x63
0bf2c0  calls 0x0b7548
0bf2c4  bmov 0xfdaa.0x3,0xfd9c.0x1
0bf2c8  mov r12,#0x66
0bf2cc  calls 0x0b7548
0bf2d0  bmov 0xfdaa.0x6,0xfd9c.0x1
0bf2d4  mov r12,#0x65
0bf2d8  calls 0x0b7548
0bf2dc  bmov 0xfdaa.0x5,0xfd9c.0x1
0bf2e0  rets
*/
