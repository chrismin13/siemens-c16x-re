// sens_pedal_faults_heal @ 0ce05a  (26 bytes)

/* called by sys_pwr_hook_kl15_on: heals P2120/P2125 pedal sensor faults 0x39 and 0x3B */

void sens_pedal_faults_heal(void)

{
  obd_fault_heal(0x39);
  DAT_00fda4 = DAT_00fda4 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  obd_fault_heal(0x3b);
  DAT_00fda4 = DAT_00fda4 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  return;
}


/* ---- disassembly ----
0ce05a  mov r12,#0x39
0ce05e  calls 0x0b7548
0ce062  bmov 0xfda4.0x9,0xfd9c.0x1
0ce066  mov r12,#0x3b
0ce06a  calls 0x0b7548
0ce06e  bmov 0xfda4.0xb,0xfd9c.0x1
0ce072  rets
*/
