// cam_task_seg @ 0bd1ea  (246 bytes)

/* Task 0x37 (VVT coordinator, queued by intake cam event 10): seg divider 0x6FB0, target
   offsets/schedule, diag, fallback queue 0x38/0x39 (S75 twin 0c0c40) */

void cam_task_seg(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  
  cVar2 = v_cam_seg_div_cnt;
  v_cam_seg_div_cnt = cVar2 + '\x01';
  uVar5 = v_rpm_u8;
  bVar7 = lib_step1d_u8_x8(0x6fb0,uVar5);
  bVar3 = v_cam_seg_div_cnt;
  bVar4 = v_cam_seg_div_cnt;
  if (bVar7 == bVar4 || bVar7 < bVar3) {
    uVar6 = v_cam_flags_c;
    v_cam_flags_c = uVar6 | 0x400;
    v_cam_seg_div_cnt = 0;
  }
  else {
    uVar6 = v_cam_flags_c;
    v_cam_flags_c = uVar6 & 0xfbff;
  }
  uVar6 = v_cam_flags_c;
  if ((uVar6 & 0x400) != 0) {
    cam_seg_hook_nop();
  }
  cam_ctrl_state();
  cam_fullload_mode_chk();
  uVar6 = v_cam_flags_c;
  if ((uVar6 & 0x400) != 0) {
    cam_tgt_park_seed();
    cam_target_offsets_rates();
    cam_target_schedule();
    cam_deadtime_cal_load();
  }
  cam_diag_enable_cond();
  cVar2 = v_cam_in_struct;
  if (cVar2 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_ctrl_track_diag(0x6f5c);
  }
  cVar2 = v_cam_ex_struct;
  if (cVar2 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_ctrl_track_diag(0x6f66);
  }
  sVar1 = v_cam_ctrl_state;
  if ((sVar1 == 3) && (uVar6 = v_cam_flags_b, (uVar6 & 0x80) != 0)) {
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x38;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar6 = DAT_00fd96;
      DAT_00fd96 = uVar6 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
    *(undefined1 *)((uint3)DAT_00f433 + 0xf456) = 0x39;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == v_sched_q2_head) {
      uVar6 = DAT_00fd96;
      DAT_00fd96 = uVar6 | 0x80;
      v_sched_q2_head = v_sched_q2_head + 1 & 0x7f;
    }
  }
  return;
}


/* ---- disassembly ----
0bd1ea  subb 0xe1af,0xff1e
0bd1ee  mov r12,#0x6fb0
0bd1f2  movbz r13,0xe2c0
0bd1f6  calls 0x09836c
0bd1fa  cmpb RL4,0xe1af
0bd1fe  jmpr cc_UGT,0x0bd208
0bd200  bset 0xfd44.0xa
0bd202  movb 0xe1af,0xff1c
0bd206  jmpr cc_UC,0x0bd20a
0bd208  LAB_0bd208: bclr 0xfd44.0xa
0bd20a  LAB_0bd20a: jnb 0xfd44.0xa,0x0bd212
0bd20e  calls 0x0bca1a
0bd212  LAB_0bd212: calls 0x0b83da
0bd216  calls 0x0b868c
0bd21a  jnb 0xfd44.0xa,0x0bd22e
0bd21e  calls 0x0bd39c
0bd222  calls 0x0bd476
0bd226  calls 0x0b86b6
0bd22a  calls 0x0bb5ae
0bd22e  LAB_0bd22e: calls 0x0bbe6a
0bd232  movb RL4,0xcb7e
0bd236  cmpb RL4,#0x0
0bd238  jmpr cc_NE,0x0bd252
0bd23a  mov r4,#0xcc6c
0bd23e  mov 0xcdaa,r4
0bd242  mov r5,#0xcb7e
0bd246  mov 0xcdac,r5
0bd24a  mov r12,#0x6f5c
0bd24e  calls 0x0bb85e
0bd252  LAB_0bd252: movb RL4,0xcc94
0bd256  cmpb RL4,#0x0
0bd258  jmpr cc_NE,0x0bd272
0bd25a  mov r4,#0xcd82
0bd25e  mov 0xcdaa,r4
0bd262  mov r5,#0xcc94
0bd266  mov 0xcdac,r5
0bd26a  mov r12,#0x6f66
0bd26e  calls 0x0bb85e
0bd272  LAB_0bd272: mov r4,0xcb58
0bd276  cmp r4,#0x3
0bd278  jmpr cc_NE,0x0bd2de
0bd27a  jnb 0xfd42.0x7,0x0bd2de
0bd27e  movb RL4,#0x38
0bd282  movbz r5,0xf433
0bd286  movb [r5+#0xf456],RL4
0bd28a  movb RL4,0xf433
0bd28e  addb RL4,#0x1
0bd290  andb RL4,#0x7f
0bd294  movb 0xf433,RL4
0bd298  cmpb RL4,0xf432
0bd29c  jmpr cc_NE,0x0bd2ae
0bd29e  bset 0xfd96.0x7
0bd2a0  movb RL5,0xf432
0bd2a4  addb RL5,#0x1
0bd2a6  andb RL5,#0x7f
0bd2aa  movb 0xf432,RL5
0bd2ae  LAB_0bd2ae: movb RL4,#0x39
0bd2b2  movbz r5,0xf433
0bd2b6  movb [r5+#0xf456],RL4
0bd2ba  movb RL4,0xf433
0bd2be  addb RL4,#0x1
0bd2c0  andb RL4,#0x7f
0bd2c4  movb 0xf433,RL4
0bd2c8  cmpb RL4,0xf432
0bd2cc  jmpr cc_NE,0x0bd2de
0bd2ce  bset 0xfd96.0x7
0bd2d0  movb RL5,0xf432
0bd2d4  addb RL5,#0x1
0bd2d6  andb RL5,#0x7f
0bd2da  movb 0xf432,RL5
0bd2de  LAB_0bd2de: rets
*/
