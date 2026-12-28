// drv_brake_plaus_init @ 0af112  (50 bytes)

/* ECU start (from 0dcd76): clears brake light / brake test switch faults 8 and 9, the switch
   comparison state and counts 0xC74F..0xC755, and asks for a fresh check of both switches
   (FD2C.11/.12) */

void drv_brake_plaus_init(void)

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
0af112  mov r12,#0x8
0af114  calls 0x0b7548
0af118  bmov 0xfd9e.0x8,0xfd9c.0x1
0af11c  mov r12,#0x9
0af11e  calls 0x0b7548
0af122  bmov 0xfd9e.0x9,0xfd9c.0x1
0af126  movb 0xc755,0xff1c
0af12a  bset 0xfd2c.0xc
0af12c  bset 0xfd2c.0xb
0af12e  bclr 0xfd2c.0x9
0af130  bclr 0xfd2c.0xa
0af132  movb 0xc74f,0xff1c
0af136  movb 0xc753,0xff1c
0af13a  movb 0xc750,0xff1c
0af13e  movb 0xc754,0xff1c
0af142  rets
*/
