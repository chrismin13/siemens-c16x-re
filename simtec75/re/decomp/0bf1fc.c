// cam_diag_init @ 0bf1fc  (118 bytes)

/* init cam diagnostic inhibit flags, heal ids 0x60..0x66, init v_cam_diag_temp_fac */

void cam_diag_init(void)

{
  DAT_00d4f4 = 1;
  DAT_00d629 = 1;
  DAT_00d62a = 1;
  v_cam_flags = v_cam_flags | 0x40;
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
  v_cam_diag_temp_fac = lib_map1d_u8_x8(0x9c7a,v_oil_temp);
  return;
}


/* ---- disassembly ----
0bf1fc  movb RL1,#0x1
0bf1fe  movb 0xd4f4,RL1
0bf202  movb 0xd629,RL1
0bf206  movb 0xd62a,RL1
0bf20a  bset 0xfd50.0x6
0bf20c  mov r12,#0x61
0bf210  calls 0x0b7548
0bf214  bmov 0xfdaa.0x1,0xfd9c.0x1
0bf218  mov r12,#0x60
0bf21c  calls 0x0b7548
0bf220  bmov 0xfdaa.0x0,0xfd9c.0x1
0bf224  mov r12,#0x64
0bf228  calls 0x0b7548
0bf22c  bmov 0xfdaa.0x4,0xfd9c.0x1
0bf230  mov r12,#0x62
0bf234  calls 0x0b7548
0bf238  bmov 0xfdaa.0x2,0xfd9c.0x1
0bf23c  mov r12,#0x63
0bf240  calls 0x0b7548
0bf244  bmov 0xfdaa.0x3,0xfd9c.0x1
0bf248  mov r12,#0x66
0bf24c  calls 0x0b7548
0bf250  bmov 0xfdaa.0x6,0xfd9c.0x1
0bf254  mov r12,#0x65
0bf258  calls 0x0b7548
0bf25c  bmov 0xfdaa.0x5,0xfd9c.0x1
0bf260  mov r12,#0x9c7a
0bf264  movbz r13,0xcb19
0bf268  calls 0x0a349a
0bf26c  movb 0xc952,RL4
0bf270  rets
*/
