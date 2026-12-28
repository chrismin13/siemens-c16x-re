// cam_task_seg @ 0c0c40  (278 bytes)

/* task 0x7B (seg 1/3): seg divider, state machine, target offsets/maps, diag, fallback queue
   0x7C/0x7D */

void cam_task_seg(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  v_cam_seg_cnt = v_cam_seg_cnt + 1;
  bVar1 = lib_step1d_u8_x8(0x9cc6,v_rpm32);
  if (v_cam_seg_cnt < bVar1) {
    v_cam_flags = v_cam_flags & 0xf7ff;
  }
  else {
    v_cam_flags = v_cam_flags | 0x800;
    uVar2 = lib_mul_u32_u16_sat(0x4044,0x39,v_cam_seg_cnt);
    v_cam_seg_dt = lib_div_u32_u16_rnd_sat((short)uVar2,(short)((uint)uVar2 >> 0x10),v_rpm);
    v_cam_seg_cnt = 0;
  }
  if ((v_cam_flags & 0x800) != 0) {
    cam_load_fault_snap();
  }
  cam_ctrl_state();
  cam_fullload_mode_chk();
  if ((v_cam_flags & 0x800) != 0) {
    cam_tgt_default_a();
    cam_target_offsets_rates();
    cam_target_calc();
    cam_target_schedule();
    cam_rpm_oil_maps();
  }
  cam_diag_enable_cond();
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_ctrl_track_diag(0x9c4a);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_ctrl_track_diag(0x9c58);
  }
  if ((v_cam_ctrl_state == 3) && ((v_cam_flags & 0x100) != 0)) {
    (&v_sched_q2)[v_sched_q2_wr] = 0x7c;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
    (&v_sched_q2)[v_sched_q2_wr] = 0x7d;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0c0c40  subb 0xc968,0xff1e
0c0c44  mov r12,#0x9cc6
0c0c48  movbz r13,0xcada
0c0c4c  calls 0x0a3fdc
0c0c50  cmpb RL4,0xc968
0c0c54  jmpr cc_UGT,0x0c0c7e
0c0c56  bset 0xfd50.0xb
0c0c58  mov r12,#0x4044
0c0c5c  mov r13,#0x39
0c0c60  movbz r14,0xc968
0c0c64  calls 0x0a4b96
0c0c68  mov r12,r4
0c0c6a  mov r13,r5
0c0c6c  mov r14,0xe15a
0c0c70  calls 0x0a4528
0c0c74  mov 0xd67c,r4
0c0c78  movb 0xc968,0xff1c
0c0c7c  jmpr cc_UC,0x0c0c80
0c0c7e  LAB_0c0c7e: bclr 0xfd50.0xb
0c0c80  LAB_0c0c80: jnb 0xfd50.0xb,0x0c0c88
0c0c84  calls 0x0bf856
0c0c88  LAB_0c0c88: calls 0x0bc236
0c0c8c  calls 0x0c15b6
0c0c90  jnb 0xfd50.0xb,0x0c0ca8
0c0c94  calls 0x0aa932
0c0c98  calls 0x0c0ec2
0c0c9c  calls 0x0aa98c
0c0ca0  calls 0x0c15e0
0c0ca4  calls 0x0aa748
0c0ca8  LAB_0c0ca8: calls 0x0bf472
0c0cac  movb RL1,0xd40c
0c0cb0  jmpr cc_NE,0x0c0cca
0c0cb2  mov r12,#0xd504
0c0cb6  mov 0xd674,r12
0c0cba  mov r13,#0xd40c
0c0cbe  mov 0xd676,r13
0c0cc2  mov r12,#0x9c4a
0c0cc6  calls 0x0beaf2
0c0cca  LAB_0c0cca: movb RL1,0xd540
0c0cce  jmpr cc_NE,0x0c0ce8
0c0cd0  mov r12,#0xd638
0c0cd4  mov 0xd674,r12
0c0cd8  mov r13,#0xd540
0c0cdc  mov 0xd676,r13
0c0ce0  mov r12,#0x9c58
0c0ce4  calls 0x0beaf2
0c0ce8  LAB_0c0ce8: mov r12,0xd3ea
0c0cec  cmp r12,#0x3
0c0cee  jmpr cc_NE,0x0c0d54
0c0cf0  jnb 0xfd50.0x8,0x0c0d54
0c0cf4  movb RL1,#0x7c
0c0cf8  movbz r13,0xce10
0c0cfc  movb [r13+#0xce53],RL1
0c0d00  movb RL2,0xce10
0c0d04  addb RL2,#0x1
0c0d06  andb RL2,#0x3f
0c0d0a  movb 0xce10,RL2
0c0d0e  cmpb RL2,0xce0f
0c0d12  jmpr cc_NE,0x0c0d24
0c0d14  bset 0xfd96.0xb
0c0d16  movb RL3,0xce0f
0c0d1a  addb RL3,#0x1
0c0d1c  andb RL3,#0x3f
0c0d20  movb 0xce0f,RL3
0c0d24  LAB_0c0d24: movb RL1,#0x7d
0c0d28  movbz r12,0xce10
0c0d2c  movb [r12+#0xce53],RL1
0c0d30  movb RL2,0xce10
0c0d34  addb RL2,#0x1
0c0d36  andb RL2,#0x3f
0c0d3a  movb 0xce10,RL2
0c0d3e  cmpb RL2,0xce0f
0c0d42  jmpr cc_NE,0x0c0d54
0c0d44  bset 0xfd96.0xb
0c0d46  movb RL3,0xce0f
0c0d4a  addb RL3,#0x1
0c0d4c  andb RL3,#0x3f
0c0d50  movb 0xce0f,RL3
0c0d54  LAB_0c0d54: rets
*/
