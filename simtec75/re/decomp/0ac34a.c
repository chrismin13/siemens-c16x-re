// evap_ctrl_phase @ 0ac34a  (254 bytes)

/* purge/pause phase SM 0xD05E (1200/4000/350 passes) to pause purge for LTFT learning */

void evap_ctrl_phase(void)

{
  if ((v_mon_faults_c & 1) != 0) {
    if ((v_evap_flags & 0x80) != 0) {
      v_evap_phase = 1;
      v_evap_state = 1;
      DAT_00d068 = 0;
      DAT_00d06c = 0;
      v_mon_faults_c = v_mon_faults_c & 0xfffe;
      return;
    }
    return;
  }
  if (v_evap_phase != 0) {
    if (v_evap_phase == 1) {
      if (((v_evap_state == 4) && (v_evap_can_load < c_evap_can_load_low_thr)) &&
         (c_evap_phase_early_min < DAT_00d068)) {
        DAT_00d06c = (c_evap_phase1_len + c_evap_phase3_len) - DAT_00d068;
        v_evap_phase = 3;
        DAT_00d068 = 0;
        return;
      }
      if (DAT_00d068 + 1 < c_evap_phase1_len) {
        DAT_00d068 = DAT_00d068 + 1;
        return;
      }
    }
    else if (v_evap_phase == 2) {
      if (((v_evap_state == 4) && (v_evap_can_load < c_evap_can_load_low_thr)) &&
         (c_evap_phase_early_min < DAT_00d068)) {
        DAT_00d06c = (c_evap_phase2_len + c_evap_phase3_len) - DAT_00d068;
        v_evap_phase = 3;
        DAT_00d068 = 0;
        return;
      }
      if (DAT_00d068 + 1 < c_evap_phase2_len) {
        DAT_00d068 = DAT_00d068 + 1;
        return;
      }
    }
    else if (v_evap_phase == 3) {
      if (DAT_00d06c <= DAT_00d068 + 1) {
        v_evap_phase = 2;
        v_evap_flags = v_evap_flags & 0x7ff1;
        DAT_00d068 = 0;
        DAT_00d06c = 0;
        return;
      }
      DAT_00d068 = DAT_00d068 + 1;
      return;
    }
    DAT_00d06c = c_evap_phase3_len;
    DAT_00d068 = 0;
    v_evap_phase = 3;
    return;
  }
  DAT_00d068 = 0;
  return;
}


/* ---- disassembly ----
0ac34a  jnb 0xfd28.0x0,0x0ac36c
0ac34e  jb 0xfd26.0x7,0x0ac356
0ac352  jmpa cc_UC,0x0ac446
0ac356  LAB_0ac356: mov r12,#0x1
0ac358  mov 0xd05e,r12
0ac35c  mov 0xd01e,r12
0ac360  mov 0xd068,0xff1c
0ac364  mov 0xd06c,0xff1c
0ac368  bclr 0xfd28.0x0
0ac36a  rets
0ac36c  LAB_0ac36c: mov r12,0xd05e
0ac370  jmpa cc_EQ,0x0ac3f8
0ac374  cmp r12,#0x1
0ac376  jmpr cc_EQ,0x0ac386
0ac378  cmp r12,#0x2
0ac37a  jmpr cc_EQ,0x0ac3c6
0ac37c  cmp r12,#0x3
0ac37e  jmpa cc_EQ,0x0ac40e
0ac382  jmpa cc_UC,0x0ac434
0ac386  LAB_0ac386: mov r12,0xd01e
0ac38a  cmp r12,#0x4
0ac38c  jmpr cc_NE,0x0ac3b4
0ac38e  mov r13,0xd02a
0ac392  cmp r13,0x528
0ac396  jmpr cc_NC,0x0ac3b4
0ac398  mov r14,0xd068
0ac39c  cmp r14,0x740
0ac3a0  jmpr cc_ULE,0x0ac3b4
0ac3a2  mov r15,0x6e4
0ac3a6  add r15,0x7ce
0ac3aa  sub r15,0xd068
0ac3ae  mov 0xd06c,r15
0ac3b2  jmpr cc_UC,0x0ac3f2
0ac3b4  LAB_0ac3b4: sub 0xd068,0xff1e
0ac3b8  mov r12,0xd068
0ac3bc  cmp r12,0x6e4
0ac3c0  jmpa cc_C,0x0ac446
0ac3c4  jmpr cc_UC,0x0ac434
0ac3c6  LAB_0ac3c6: mov r12,0xd01e
0ac3ca  cmp r12,#0x4
0ac3cc  jmpr cc_NE,0x0ac3fe
0ac3ce  mov r13,0xd02a
0ac3d2  cmp r13,0x528
0ac3d6  jmpr cc_NC,0x0ac3fe
0ac3d8  mov r14,0xd068
0ac3dc  cmp r14,0x740
0ac3e0  jmpr cc_ULE,0x0ac3fe
0ac3e2  mov r15,0x6e6
0ac3e6  add r15,0x7ce
0ac3ea  sub r15,0xd068
0ac3ee  mov 0xd06c,r15
0ac3f2  LAB_0ac3f2: mov r12,#0x3
0ac3f4  mov 0xd05e,r12
0ac3f8  LAB_0ac3f8: mov 0xd068,0xff1c
0ac3fc  rets
0ac3fe  LAB_0ac3fe: sub 0xd068,0xff1e
0ac402  mov r12,0xd068
0ac406  cmp r12,0x6e6
0ac40a  jmpr cc_C,0x0ac446
0ac40c  jmpr cc_UC,0x0ac434
0ac40e  LAB_0ac40e: sub 0xd068,0xff1e
0ac412  mov r12,0xd068
0ac416  cmp r12,0xd06c
0ac41a  jmpr cc_C,0x0ac446
0ac41c  mov r13,#0x2
0ac41e  mov 0xd05e,r13
0ac422  bclr 0xfd26.0x1
0ac424  bclr 0xfd26.0x3
0ac426  bclr 0xfd26.0x2
0ac428  bclr 0xfd26.0xf
0ac42a  mov 0xd068,0xff1c
0ac42e  mov 0xd06c,0xff1c
0ac432  rets
0ac434  LAB_0ac434: mov r12,#0x3
0ac436  mov 0xd05e,r12
0ac43a  mov 0xd068,0xff1c
0ac43e  mov r13,0x7ce
0ac442  mov 0xd06c,r13
0ac446  LAB_0ac446: rets
*/
