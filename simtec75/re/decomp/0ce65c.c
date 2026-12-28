// sens_amb_temp_task_1s @ 0ce65c  (178 bytes)

/* called by sys_start_conditions (1 s): updates ambient model 0xCB45 (tracks IAT-5 after >45 km/h
   for 240 s; instant drop if IAT < model; clamped 0x11..0x7C); prefers CAN 0xC786 -> 0xCB44 when
   FD32.7 && !FD32.8 */

void sens_amb_temp_task_1s(void)

{
  if (v_amb_temp_model < v_iat) {
    if (((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) goto LAB_0ce6c4;
    if (v_vehicle_speed <= c_amb_spd_thr) {
      if (v_amb_stop_cnt < c_amb_stop_cnt_max) {
        v_amb_stop_cnt = v_amb_stop_cnt + 1;
      }
      goto LAB_0ce6cc;
    }
    if (DAT_00e452 < c_amb_drive_time) {
      DAT_00e452 = DAT_00e452 + 1;
    }
    if (c_amb_stop_cnt_max <= v_amb_stop_cnt) goto LAB_0ce6c4;
    if (c_amb_drive_time <= DAT_00e452) {
      v_amb_temp_model = lib_sub_sat_u8(v_iat,c_amb_iat_ofs);
      goto LAB_0ce6c4;
    }
  }
  else {
    v_amb_temp_model = v_iat;
LAB_0ce6c4:
    DAT_00e452 = 0;
  }
  v_amb_stop_cnt = 0;
LAB_0ce6cc:
  if (v_amb_temp_model < 0x11) {
    v_amb_temp_model = 0x11;
  }
  else if (0x7c < v_amb_temp_model) {
    v_amb_temp_model = 0x7c;
  }
  if (((DAT_00fd32 & 0x80) != 0) && ((DAT_00fd32 & 0x100) == 0)) {
    v_amb_temp = DAT_00c786;
    return;
  }
  v_amb_temp = v_amb_temp_model;
  return;
}


/* ---- disassembly ----
0ce65c  movb RL1,0xcb45
0ce660  cmpb RL1,0xcb4f
0ce664  jmpr cc_NC,0x0ce6bc
0ce666  jb 0xfdbe.0x0,0x0ce6c4
0ce66a  jb 0xfdbe.0x1,0x0ce6c4
0ce66e  movb RL2,0xcbc6
0ce672  cmpb RL2,0x459
0ce676  jmpr cc_ULE,0x0ce6ac
0ce678  mov r12,0xe452
0ce67c  cmp r12,0x764
0ce680  jmpr cc_NC,0x0ce686
0ce682  sub 0xe452,0xff1e
0ce686  LAB_0ce686: movb RL1,0xcb46
0ce68a  cmpb RL1,0x342
0ce68e  jmpr cc_NC,0x0ce6c4
0ce690  mov r12,0xe452
0ce694  cmp r12,0x764
0ce698  jmpr cc_C,0x0ce6c8
0ce69a  movbz r12,0xcb4f
0ce69e  movbz r13,0x356
0ce6a2  calls 0x0a4e94
0ce6a6  movb 0xcb45,RL4
0ce6aa  jmpr cc_UC,0x0ce6c4
0ce6ac  LAB_0ce6ac: movb RL1,0xcb46
0ce6b0  cmpb RL1,0x342
0ce6b4  jmpr cc_NC,0x0ce6cc
0ce6b6  subb 0xcb46,0xff1e
0ce6ba  jmpr cc_UC,0x0ce6cc
0ce6bc  LAB_0ce6bc: movb RL1,0xcb4f
0ce6c0  movb 0xcb45,RL1
0ce6c4  LAB_0ce6c4: mov 0xe452,0xff1c
0ce6c8  LAB_0ce6c8: movb 0xcb46,0xff1c
0ce6cc  LAB_0ce6cc: movb RL1,0xcb45
0ce6d0  cmpb RL1,#0x11
0ce6d4  jmpr cc_NC,0x0ce6e0
0ce6d6  movb RL2,#0x11
0ce6da  movb 0xcb45,RL2
0ce6de  jmpr cc_UC,0x0ce6f2
0ce6e0  LAB_0ce6e0: movb RL1,0xcb45
0ce6e4  cmpb RL1,#0x7c
0ce6e8  jmpr cc_ULE,0x0ce6f2
0ce6ea  movb RL2,#0x7c
0ce6ee  movb 0xcb45,RL2
0ce6f2  LAB_0ce6f2: jnb 0xfd32.0x7,0x0ce704
0ce6f6  jb 0xfd32.0x8,0x0ce704
0ce6fa  movb RL1,0xc786
0ce6fe  movb 0xcb44,RL1
0ce702  rets
0ce704  LAB_0ce704: movb RL1,0xcb45
0ce708  movb 0xcb44,RL1
0ce70c  rets
*/
