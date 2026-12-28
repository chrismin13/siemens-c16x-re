// idle_err_and_fc_rpm @ 0c8390  (380 bytes)

/* 10 ms (task 0x80 0ce70e): computes v_idle_err_raw 0xE16C, overshoot-reduced v_idle_err 0xE170
   (curves 0x77056/77052 disabled in SA58300A), v_fuelcut_rpm 0xE740 = v_idle_target +
   map(coolant,gear), and v_runup_rpm_margin 0xE174 */

void idle_err_and_fc_rpm(void)

{
  short sVar1;
  
  if ((0x9c4 < v_rpm) && ((v_idle_cl_flags & 4) == 0)) {
    v_idle_err = 0;
    goto LAB_0c8484;
  }
  v_idle_err_raw = v_idle_target - v_rpm;
  lib_axis_set_a_u8(0x46e,0x1d,v_rpm_grad + -0x80);
  v_idle_ovr_gain = lib_split1d_u8(0x3056,0x1d);
  if (v_idle_ovr_state == '\x01') {
    v_idle_ovr_filt_k = lib_split1d_u8(0x3052,0x1d);
  }
  else if (v_idle_ovr_state == '\x02') {
    v_idle_ovr_filt_k = 0;
  }
  else if (v_idle_ovr_state == '\x03') {
    v_idle_ovr_filt_k = 0xff;
    v_idle_ovr_gain = 0;
  }
  if ((v_eng_flags & 4) == 0) {
    v_idle_ovr_gain = 0;
LAB_0c842a:
    v_idle_ovr_err_f = v_idle_err_raw;
  }
  else {
    if ((v_idle_revlim_flags & 0x10) == 0) goto LAB_0c842a;
    sVar1 = lib_mul_s16_u16_shr16(v_idle_err_raw - v_idle_ovr_err_f,(ushort)v_idle_ovr_filt_k << 8);
    v_idle_ovr_err_f = v_idle_ovr_err_f + sVar1;
  }
  if (v_idle_ovr_err_f < 1) {
    if (v_idle_ovr_err_f < c_idle_ovr_clamp) {
      v_idle_ovr_err_f = c_idle_ovr_clamp;
    }
  }
  else {
    v_idle_ovr_err_f = 0;
  }
  DAT_00e16e = DAT_00e19c;
  DAT_00e19c = DAT_00e19a;
  DAT_00e19a = v_idle_err_raw;
  sVar1 = lib_mul_s16_u16_shr16(v_idle_ovr_err_f,(ushort)v_idle_ovr_gain << 8);
  v_idle_err = v_idle_err_raw - sVar1;
LAB_0c8484:
  lib_axis_set_a_u8(0xef6,0x1c,v_ect);
  lib_axis_set_b_u8(0xeb3,0x1c,v_gear);
  if (v_trans_mode == '\x01') {
    sVar1 = lib_split2d_u16(0xebc,0x1f);
    v_fuelcut_rpm = sVar1 + v_idle_target;
  }
  else if (v_trans_mode != '\x03') {
    if (v_trans_mode == '\x02') {
      sVar1 = lib_split2d_u16(0xf10,0x1f);
      v_fuelcut_rpm = sVar1 + v_idle_target;
    }
    else {
      sVar1 = lib_split2d_u16(0xe68,0x1f);
      v_fuelcut_rpm = sVar1 + v_idle_target;
    }
  }
  v_runup_rpm_margin = (ushort)v_runup_rpm32 * 0x20 - v_rpm;
  v_idle_revlim_flags = v_idle_revlim_flags & 0xffef | ((v_eng_flags & 4) >> 2) << 4;
  return;
}


/* ---- disassembly ----
0c8390  mov r12,0xe15a
0c8394  cmp r12,#0x9c4
0c8398  jmpr cc_ULE,0x0c83a2
0c839a  jb 0xfd4e.0x2,0x0c83a2
0c839e  jmpa cc_UC,0x0c8480
0c83a2  LAB_0c83a2: mov r12,0xe16a
0c83a6  sub r12,0xe15a
0c83aa  mov 0xe16c,r12
0c83ae  mov r12,#0x46e
0c83b2  mov r13,#0x1d
0c83b6  movb RL1,0xcadb
0c83ba  addb RL1,#0x80
0c83be  movbz r14,RL1
0c83c0  calls 0x0a3002
0c83c4  mov r12,#0x3056
0c83c8  mov r13,#0x1d
0c83cc  calls 0x0a3168
0c83d0  movb 0xcae2,RL4
0c83d4  movb RL1,0xcae4
0c83d8  cmpb RL1,#0x1
0c83da  jmpr cc_EQ,0x0c83e6
0c83dc  cmpb RL1,#0x2
0c83de  jmpr cc_EQ,0x0c83f8
0c83e0  cmpb RL1,#0x3
0c83e2  jmpr cc_EQ,0x0c83fe
0c83e4  jmpr cc_UC,0x0c8406
0c83e6  LAB_0c83e6: mov r12,#0x3052
0c83ea  mov r13,#0x1d
0c83ee  calls 0x0a3168
0c83f2  movb 0xcae3,RL4
0c83f6  jmpr cc_UC,0x0c8406
0c83f8  LAB_0c83f8: movb 0xcae3,0xff1c
0c83fc  jmpr cc_UC,0x0c8406
0c83fe  LAB_0c83fe: movb 0xcae3,0xff1e
0c8402  movb 0xcae2,0xff1c
0c8406  LAB_0c8406: jnb 0xfdbe.0x2,0x0c8426
0c840a  jnb 0xfd5e.0x4,0x0c842a
0c840e  mov r12,0xe16c
0c8412  sub r12,0xe176
0c8416  movbz r13,0xcae3
0c841a  shl r13,#0x8
0c841c  calls 0x0a4a42
0c8420  add 0xe176,r4
0c8424  jmpr cc_UC,0x0c8432
0c8426  LAB_0c8426: movb 0xcae2,0xff1c
0c842a  LAB_0c842a: mov r12,0xe16c
0c842e  mov 0xe176,r12
0c8432  LAB_0c8432: mov r12,0xe176
0c8436  cmp r12,#0x0
0c8438  jmpr cc_SLE,0x0c8440
0c843a  mov 0xe176,0xff1c
0c843e  jmpr cc_UC,0x0c844e
0c8440  LAB_0c8440: mov r12,0x93a
0c8444  cmp r12,0xe176
0c8448  jmpr cc_SLE,0x0c844e
0c844a  mov 0xe176,r12
0c844e  LAB_0c844e: mov r12,0xe19c
0c8452  mov 0xe16e,r12
0c8456  mov r13,0xe19a
0c845a  mov 0xe19c,r13
0c845e  mov r12,0xe16c
0c8462  mov 0xe19a,r12
0c8466  mov r12,0xe176
0c846a  movbz r13,0xcae2
0c846e  shl r13,#0x8
0c8470  calls 0x0a4a42
0c8474  mov r12,0xe16c
0c8478  sub r12,r4
0c847a  mov 0xe170,r12
0c847e  jmpr cc_UC,0x0c8484
0c8480  LAB_0c8480: mov 0xe170,0xff1c
0c8484  LAB_0c8484: mov r12,#0xef6
0c8488  mov r13,#0x1c
0c848c  movbz r14,0xcb55
0c8490  calls 0x0a3002
0c8494  mov r12,#0xeb3
0c8498  mov r13,#0x1c
0c849c  movbz r14,0xcbc5
0c84a0  calls 0x0a3058
0c84a4  movb RL1,0xcbba
0c84a8  cmpb RL1,#0x1
0c84aa  jmpr cc_NE,0x0c84c2
0c84ac  mov r12,#0xebc
0c84b0  mov r13,#0x1f
0c84b4  calls 0x0a3296
0c84b8  add r4,0xe16a
0c84bc  mov 0xe740,r4
0c84c0  jmpr cc_UC,0x0c84f8
0c84c2  LAB_0c84c2: movb RL1,0xcbba
0c84c6  cmpb RL1,#0x3
0c84c8  jmpr cc_EQ,0x0c84f8
0c84ca  cmpb RL1,#0x2
0c84cc  jmpr cc_NE,0x0c84e4
0c84ce  mov r12,#0xf10
0c84d2  mov r13,#0x1f
0c84d6  calls 0x0a3296
0c84da  add r4,0xe16a
0c84de  mov 0xe740,r4
0c84e2  jmpr cc_UC,0x0c84f8
0c84e4  LAB_0c84e4: mov r12,#0xe68
0c84e8  mov r13,#0x1f
0c84ec  calls 0x0a3296
0c84f0  add r4,0xe16a
0c84f4  mov 0xe740,r4
0c84f8  LAB_0c84f8: movbz r12,0xcb4d
0c84fc  shl r12,#0x5
0c84fe  sub r12,0xe15a
0c8502  mov 0xe174,r12
0c8506  bmov 0xfd5e.0x4,0xfdbe.0x2
0c850a  rets
*/
