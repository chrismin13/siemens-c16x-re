// drv_brake_plaus_init_b @ 0af144  (50 bytes)

/* Same as 0af112, run when the ignition is switched on again (0dfd7c) while the ECU was still awake
    */

void drv_brake_plaus_init_b(void)

{
  obd_fault_heal(8);
  v_flt_present_bits = v_flt_present_bits & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  obd_fault_heal(9);
  v_flt_present_bits = v_flt_present_bits & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  v_brake_pair_state = 0;
  DAT_00fd2c = DAT_00fd2c & 63999 | 0x1800;
  DAT_00c74f = 0;
  DAT_00c753 = 0;
  DAT_00c750 = 0;
  DAT_00c754 = 0;
  return;
}


/* ---- disassembly ----
0af144  mov r12,#0x8
0af146  calls 0x0b7548
0af14a  bmov 0xfd9e.0x8,0xfd9c.0x1
0af14e  mov r12,#0x9
0af150  calls 0x0b7548
0af154  bmov 0xfd9e.0x9,0xfd9c.0x1
0af158  movb 0xc755,0xff1c
0af15c  bset 0xfd2c.0xc
0af15e  bset 0xfd2c.0xb
0af160  bclr 0xfd2c.0x9
0af162  bclr 0xfd2c.0xa
0af164  movb 0xc74f,0xff1c
0af168  movb 0xc753,0xff1c
0af16c  movb 0xc750,0xff1c
0af170  movb 0xc754,0xff1c
0af174  rets
*/
