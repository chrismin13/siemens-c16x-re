// cam_faults_heal @ 0b2ff0  (24 bytes)

/* heals fault ids 2, 3 */

void cam_faults_heal(void)

{
  obd_fault_heal(2);
  v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  v_cru_flags = v_cru_flags & 0xfffd;
  obd_fault_heal(3);
  v_flt_present_bits = v_flt_present_bits & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
  return;
}


/* ---- disassembly ----
0b2ff0  mov r12,#0x2
0b2ff2  calls 0x0b7548
0b2ff6  bmov 0xfd9e.0x2,0xfd9c.0x1
0b2ffa  bclr 0xfd3c.0x1
0b2ffc  mov r12,#0x3
0b2ffe  calls 0x0b7548
0b3002  bmov 0xfd9e.0x3,0xfd9c.0x1
0b3006  rets
*/
