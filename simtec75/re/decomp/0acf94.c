// thr_dyn_detect @ 0acf94  (144 bytes)

/* Every 10 ms (task 0x3E): keeps the throttle angle of the last 40 ms in steps of 0.467 degrees
   (0xC1F6 to 0xC1FA; 0xC1F5 = change over 40 ms, read by the checks 0c6764, 0c9a4e, 0cac76,
   0d77f6). Sets 0xFD28.13 at 26 steps (12.1 degrees) or more and clears it at 21 (9.8 degrees) or
   less: curve 0x7312A (flat) with hysteresis cal 0x703D7 = 5. FD28.13 is one condition for full
   load (0d56b4). It also sets 0xFD28.11, which lets the engine state machine run once in the next
   segment (0d5cd2). It never moves the throttle */

void thr_dyn_detect(void)

{
  byte bVar1;
  
  bVar1 = DAT_00c1fa;
  v_mon_faults_c = v_mon_faults_c | 0x800;
  DAT_00c1f7 = DAT_00c1fa;
  DAT_00c1fa = DAT_00c1f9;
  DAT_00c1f9 = DAT_00c1f8;
  DAT_00c1f8 = v_thr_angle_b;
  v_thr_angle_b = (byte)(v_thr_angle >> 6);
  v_thr_angle_delta = lib_absdiff_u8(v_thr_angle >> 6 & 0xff,bVar1);
  if (v_thr_angle_b < DAT_00c1f7) {
    v_mon_faults_c = v_mon_faults_c & 0xefff;
  }
  else {
    v_mon_faults_c = v_mon_faults_c | 0x1000;
  }
  tq_idle_exit_check();
  lib_axis_idx_a_u16((short)&c_thr_dyn_rpm_axis,0x1c,v_rpm);
  bVar1 = lib_split1d_step_u8((short)&m_thr_dyn_rpm,0x1c);
  if ((ushort)v_thr_angle_b < (ushort)bVar1 + (ushort)c_thr_dyn_hyst) {
    if (v_thr_angle_b < bVar1) {
      v_mon_faults_c = v_mon_faults_c & 0xdfff;
    }
  }
  else {
    v_mon_faults_c = v_mon_faults_c | 0x2000;
  }
  return;
}


/* ---- disassembly ----
0acf94  mov [-r0],r6
0acf96  bset 0xfd28.0xb
0acf98  movb RL1,0xc1fa
0acf9c  movb 0xc1f7,RL1
0acfa0  movb RL2,0xc1f9
0acfa4  movb 0xc1fa,RL2
0acfa8  movb RL1,0xc1f8
0acfac  movb 0xc1f9,RL1
0acfb0  movb RL2,0xc1f6
0acfb4  movb 0xc1f8,RL2
0acfb8  mov r12,0xd0bc
0acfbc  shr r12,#0x6
0acfbe  mov r1,r12
0acfc0  movb 0xc1f6,RL1
0acfc4  movbz r12,RL1
0acfc6  movbz r13,0xc1f7
0acfca  calls 0x0a4e82
0acfce  movb 0xc1f5,RL4
0acfd2  movb RL6,0xc1f6
0acfd6  cmpb RL6,0xc1f7
0acfda  jmpr cc_C,0x0acfe0
0acfdc  bset 0xfd28.0xc
0acfde  jmpr cc_UC,0x0acfe2
0acfe0  LAB_0acfe0: bclr 0xfd28.0xc
0acfe2  LAB_0acfe2: calls 0x0b4c56
0acfe6  mov r12,#0x11b4
0acfea  mov r13,#0x1c
0acfee  mov r14,0xe15a
0acff2  calls 0x0a3420
0acff6  mov r12,#0x312a
0acffa  mov r13,#0x1c
0acffe  calls 0x0a3358
0ad002  movb RL6,RL4
0ad004  movbz r12,RL6
0ad006  movbz r13,0x3d7
0ad00a  add r12,r13
0ad00c  movbz r13,0xc1f6
0ad010  cmp r12,r13
0ad012  jmpr cc_SGT,0x0ad018
0ad014  bset 0xfd28.0xd
0ad016  jmpr cc_UC,0x0ad020
0ad018  LAB_0ad018: cmpb RL6,0xc1f6
0ad01c  jmpr cc_ULE,0x0ad020
0ad01e  bclr 0xfd28.0xd
0ad020  LAB_0ad020: mov r6,[r0+]
0ad022  rets
*/
