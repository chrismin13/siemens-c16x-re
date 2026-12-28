// cam_sync_lost_check @ 0b328e  (68 bytes)

/* CORRECTS the older row. Would report the intake cam sensor fault P0340 (symptom 3 or 4) and set
   0xCE0C bit 5 when the cam level at the gap did not fit several times (0xCD44 not 0 and at least
   0xCD45, 0b3292). It never reports anything: 0xCD44 always stays 0, see crk_ang_gap_search 09ce14.
   P0340 can still come from the other check, cam_in_monitor 0b3198 */

void cam_sync_lost_check(void)

{
  if ((((v_flt_present_bits & 2) == 0) && (DAT_00cd45 <= v_crk_cam_gap_cnt)) &&
     (v_crk_cam_gap_cnt != 0)) {
    if ((v_crk_flags & 0x800) == 0) {
      obd_fault_report_deb(2,3);
      v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
    }
    else {
      obd_fault_report_deb(2,4);
      v_flt_present_bits = v_flt_present_bits & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
      v_crk_flags = v_crk_flags & 0xf7ff;
    }
    if ((v_flt_present_bits & 4) != 0) {
      v_sys_mode = v_sys_mode | 0x20;
    }
  }
  return;
}


/* ---- disassembly ----
0b328e  jb 0xfd9e.0x1,0x0b32d0
0b3292  movb RL1,0xcd44
0b3296  cmpb RL1,0xcd45
0b329a  jmpr cc_C,0x0b32d0
0b329c  movb RL1,0xcd44
0b32a0  cmpb RL1,#0x0
0b32a2  jmpr cc_EQ,0x0b32d0
0b32a4  jnb 0xfd8c.0xb,0x0b32b8
0b32a8  mov r12,#0x2
0b32aa  mov r13,#0x4
0b32ac  calls 0x0b6b68
0b32b0  bmov 0xfd9e.0x2,0xfd9c.0x1
0b32b4  bclr 0xfd8c.0xb
0b32b6  jmpr cc_UC,0x0b32c4
0b32b8  LAB_0b32b8: mov r12,#0x2
0b32ba  mov r13,#0x3
0b32bc  calls 0x0b6b68
0b32c0  bmov 0xfd9e.0x2,0xfd9c.0x1
0b32c4  LAB_0b32c4: jnb 0xfd9e.0x2,0x0b32d0
0b32c8  movb RL1,#0x20
0b32cc  orb 0xce0c,RL1
0b32d0  LAB_0b32d0: rets
*/
