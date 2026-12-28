// crk_sensor_faults_heal @ 0b2f8a  (42 bytes)

/* heals fault ids 1 (P0335), 2 (P0340), 3 (P0365); clears FD8C.15, 0xCE0C.5 */

void crk_sensor_faults_heal(void)

{
  obd_fault_heal(1);
  v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
  obd_fault_heal(2);
  v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  obd_fault_heal(3);
  v_flt_present_bits = v_flt_present_bits & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  v_crk_flags = v_crk_flags & 0x7fff;
  v_sys_mode = v_sys_mode & 0xdf;
  return;
}


/* ---- disassembly ----
0b2f8a  mov r12,#0x1
0b2f8c  calls 0x0b7548
0b2f90  bmov 0xfd9e.0x1,0xfd9c.0x1
0b2f94  mov r12,#0x2
0b2f96  calls 0x0b7548
0b2f9a  bmov 0xfd9e.0x2,0xfd9c.0x1
0b2f9e  mov r12,#0x3
0b2fa0  calls 0x0b7548
0b2fa4  bmov 0xfd9e.0x3,0xfd9c.0x1
0b2fa8  bclr 0xfd8c.0xf
0b2faa  movb RL1,#0xdf
0b2fae  andb 0xce0c,RL1
0b2fb2  rets
*/
