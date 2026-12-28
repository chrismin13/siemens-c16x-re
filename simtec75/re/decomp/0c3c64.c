// sens_oil_lvl_monitor @ 0c3c64  (570 bytes)

/* task 0x6E (100 ms, FD74.13): steady-cruise low oil-level switch (P2.11 FD52.13) -> 3
   time-windowed counters (CA79..CA7B) -> CAN warning FD52.12 and status byte 0xCA78; requires oil
   temp 0xCB19 >= 703ce (50 C) */

void sens_oil_lvl_monitor(void)

{
  ushort uVar1;
  
  if (((((((v_pwr_flags & 0x800) == 0) || (v_rpm32 < c_oil_lvl_rpm_min)) ||
        (c_oil_lvl_rpm_max < v_rpm32)) ||
       (((v_tq_act_eff < c_oil_lvl_tq_min || (c_oil_lvl_tq_max < v_tq_act_eff)) ||
        ((v_vehicle_speed < c_oil_lvl_spd_min ||
         ((c_oil_lvl_spd_max < v_vehicle_speed || (v_veh_accel < c_oil_lvl_accel_min)))))))) ||
      (c_oil_lvl_accel_max < v_veh_accel)) ||
     ((v_oil_lvl_delay != '\0' || (v_oil_temp < c_oil_lvl_temp_min)))) {
    v_lam_oil_flags = v_lam_oil_flags & 0xbfff;
  }
  else {
    uVar1 = v_lam_oil_flags | 0x4000;
    if ((v_lam_oil_flags & 0x2000) == 0) {
      v_oil_lvl_t3 = 0;
      v_oil_lvl_t2 = 0;
      v_oil_lvl_t1 = 0;
    }
    else {
      v_oil_lvl_win_mask = 7;
      if (v_oil_lvl_t1 != -1) {
        v_oil_lvl_t1 = v_oil_lvl_t1 + 1;
      }
      if (v_oil_lvl_t2 != -1) {
        v_oil_lvl_t2 = v_oil_lvl_t2 + 1;
      }
      if (v_oil_lvl_t3 != -1) {
        v_oil_lvl_t3 = v_oil_lvl_t3 + 1;
      }
      if ((v_oil_lvl_t1 == c_oil_lvl_t1) && (v_oil_lvl_cnt1 != 0xff)) {
        v_oil_lvl_cnt1 = v_oil_lvl_cnt1 + 1;
      }
      if ((v_oil_lvl_t2 == c_oil_lvl_t2) && (v_oil_lvl_cnt2 != 0xff)) {
        v_oil_lvl_cnt2 = v_oil_lvl_cnt2 + 1;
      }
      if ((v_oil_lvl_t3 == c_oil_lvl_t3) && (v_oil_lvl_cnt3 != 0xff)) {
        v_oil_lvl_cnt3 = v_oil_lvl_cnt3 + 1;
      }
    }
    if (v_oil_lvl_w1 < c_oil_lvl_w1) {
      if ((v_oil_lvl_w1 != 0) || ((v_oil_lvl_win_mask & 1) != 0)) {
        v_oil_lvl_w1 = v_oil_lvl_w1 + 1;
      }
    }
    else {
      v_oil_lvl_w1 = 0;
      v_oil_lvl_cnt1 = 0;
      v_oil_lvl_t1 = 0;
      v_oil_lvl_win_mask = v_oil_lvl_win_mask & 0xfe;
    }
    if (v_oil_lvl_w2 < c_oil_lvl_w2) {
      if ((v_oil_lvl_w2 != 0) || ((v_oil_lvl_win_mask & 2) != 0)) {
        v_oil_lvl_w2 = v_oil_lvl_w2 + 1;
      }
    }
    else {
      v_oil_lvl_w2 = 0;
      v_oil_lvl_cnt2 = 0;
      v_oil_lvl_t2 = 0;
      v_oil_lvl_win_mask = v_oil_lvl_win_mask & 0xfd;
    }
    v_lam_oil_flags = uVar1;
    if (v_oil_lvl_w3 < c_oil_lvl_w3) {
      if ((v_oil_lvl_w3 != 0) || ((v_oil_lvl_win_mask & 4) != 0)) {
        v_oil_lvl_w3 = v_oil_lvl_w3 + 1;
      }
    }
    else {
      v_oil_lvl_w3 = 0;
      v_oil_lvl_cnt3 = 0;
      v_oil_lvl_t3 = 0;
      v_oil_lvl_win_mask = v_oil_lvl_win_mask & 0xfb;
    }
  }
  if (((c_oil_lvl_cnt1_lim <= v_oil_lvl_cnt1) || (c_oil_lvl_cnt2_lim <= v_oil_lvl_cnt2)) ||
     (c_oil_lvl_cnt3_lim <= v_oil_lvl_cnt3)) {
    v_lam_oil_flags = v_lam_oil_flags | 0x1000;
  }
  if ((v_lam_oil_flags & 0x1000) == 0) {
    if ((v_lam_oil_flags & 0x2000) != 0) {
      v_oil_lvl_status =
           v_oil_lvl_cnt1 & 3 | (v_oil_lvl_cnt2 & 3) << 2 | (v_oil_lvl_cnt3 & 3) << 4 | 0x40;
      return;
    }
    v_oil_lvl_status = v_oil_lvl_cnt1 & 3 | (v_oil_lvl_cnt2 & 3) << 2 | (v_oil_lvl_cnt3 & 3) << 4;
    return;
  }
  if ((v_lam_oil_flags & 0x2000) != 0) {
    v_oil_lvl_status =
         v_oil_lvl_cnt1 & 3 | (v_oil_lvl_cnt2 & 3) << 2 | (v_oil_lvl_cnt3 & 3) << 4 | 0xc0;
    return;
  }
  v_oil_lvl_status =
       v_oil_lvl_cnt1 & 3 | (v_oil_lvl_cnt2 & 3) << 2 | (v_oil_lvl_cnt3 & 3) << 4 | 0x80;
  return;
}


/* ---- disassembly ----
0c3c64  jnb 0xfd8a.0xb,0x0c3cb8
0c3c68  movb RL1,0xcada
0c3c6c  cmpb RL1,0x28c
0c3c70  jmpr cc_C,0x0c3cb8
0c3c72  cmpb RL1,0x277
0c3c76  jmpr cc_UGT,0x0c3cb8
0c3c78  mov r12,0xcff2
0c3c7c  cmp r12,0x97e
0c3c80  jmpr cc_SLT,0x0c3cb8
0c3c82  cmp r12,0x97c
0c3c86  jmpr cc_SGT,0x0c3cb8
0c3c88  movb RL2,0xcbc6
0c3c8c  cmpb RL2,0x44f
0c3c90  jmpr cc_C,0x0c3cb8
0c3c92  cmpb RL2,0x442
0c3c96  jmpr cc_UGT,0x0c3cb8
0c3c98  mov r13,0xd180
0c3c9c  cmp r13,0x8b6
0c3ca0  jmpr cc_SLT,0x0c3cb8
0c3ca2  cmp r13,0x8b4
0c3ca6  jmpr cc_SGT,0x0c3cb8
0c3ca8  movb RL3,0xca7c
0c3cac  jmpr cc_NE,0x0c3cb8
0c3cae  movb RL4,0xcb19
0c3cb2  cmpb RL4,0x3ce
0c3cb6  jmpr cc_NC,0x0c3cbe
0c3cb8  LAB_0c3cb8: bclr 0xfd52.0xe
0c3cba  jmpa cc_UC,0x0c3dda
0c3cbe  LAB_0c3cbe: bset 0xfd52.0xe
0c3cc0  jnb 0xfd52.0xd,0x0c3d3e
0c3cc4  movb RL1,#0x7
0c3cc6  movb 0xca7d,RL1
0c3cca  mov r12,0xd6bc
0c3cce  cmp r12,#0xffff
0c3cd2  jmpr cc_NC,0x0c3cd8
0c3cd4  sub 0xd6bc,0xff1e
0c3cd8  LAB_0c3cd8: mov r12,0xd6c0
0c3cdc  cmp r12,#0xffff
0c3ce0  jmpr cc_NC,0x0c3ce6
0c3ce2  sub 0xd6c0,0xff1e
0c3ce6  LAB_0c3ce6: mov r12,0xd6c4
0c3cea  cmp r12,#0xffff
0c3cee  jmpr cc_NC,0x0c3cf4
0c3cf0  sub 0xd6c4,0xff1e
0c3cf4  LAB_0c3cf4: mov r12,0xd6bc
0c3cf8  cmp r12,0x4e8
0c3cfc  jmpr cc_NE,0x0c3d0c
0c3cfe  movb RL1,0xca79
0c3d02  cmpb RL1,#0xff
0c3d06  jmpr cc_NC,0x0c3d0c
0c3d08  subb 0xca79,0xff1e
0c3d0c  LAB_0c3d0c: mov r12,0xd6c0
0c3d10  cmp r12,0x4ea
0c3d14  jmpr cc_NE,0x0c3d24
0c3d16  movb RL1,0xca7a
0c3d1a  cmpb RL1,#0xff
0c3d1e  jmpr cc_NC,0x0c3d24
0c3d20  subb 0xca7a,0xff1e
0c3d24  LAB_0c3d24: mov r12,0xd6c4
0c3d28  cmp r12,0x4ec
0c3d2c  jmpr cc_NE,0x0c3d4a
0c3d2e  movb RL1,0xca7b
0c3d32  cmpb RL1,#0xff
0c3d36  jmpr cc_NC,0x0c3d4a
0c3d38  subb 0xca7b,0xff1e
0c3d3c  jmpr cc_UC,0x0c3d4a
0c3d3e  LAB_0c3d3e: mov 0xd6c4,0xff1c
0c3d42  mov 0xd6c0,0xff1c
0c3d46  mov 0xd6bc,0xff1c
0c3d4a  LAB_0c3d4a: mov r12,0xd6be
0c3d4e  cmp r12,0x736
0c3d52  jmpr cc_NC,0x0c3d66
0c3d54  cmp r12,#0x0
0c3d56  jmpr cc_UGT,0x0c3d60
0c3d58  movb RL1,0xca7d
0c3d5c  jnb r1.0x0,0x0c3d7a
0c3d60  LAB_0c3d60: sub 0xd6be,0xff1e
0c3d64  jmpr cc_UC,0x0c3d7a
0c3d66  LAB_0c3d66: mov 0xd6be,0xff1c
0c3d6a  movb 0xca79,0xff1c
0c3d6e  mov 0xd6bc,0xff1c
0c3d72  movb RL1,#0xfe
0c3d76  andb 0xca7d,RL1
0c3d7a  LAB_0c3d7a: mov r12,0xd6c2
0c3d7e  cmp r12,0x738
0c3d82  jmpr cc_NC,0x0c3d96
0c3d84  cmp r12,#0x0
0c3d86  jmpr cc_UGT,0x0c3d90
0c3d88  movb RL1,0xca7d
0c3d8c  jnb r1.0x1,0x0c3daa
0c3d90  LAB_0c3d90: sub 0xd6c2,0xff1e
0c3d94  jmpr cc_UC,0x0c3daa
0c3d96  LAB_0c3d96: mov 0xd6c2,0xff1c
0c3d9a  movb 0xca7a,0xff1c
0c3d9e  mov 0xd6c0,0xff1c
0c3da2  movb RL1,#0xfd
0c3da6  andb 0xca7d,RL1
0c3daa  LAB_0c3daa: mov r12,0xd6c6
0c3dae  cmp r12,0x73a
0c3db2  jmpr cc_NC,0x0c3dc6
0c3db4  cmp r12,#0x0
0c3db6  jmpr cc_UGT,0x0c3dc0
0c3db8  movb RL1,0xca7d
0c3dbc  jnb r1.0x2,0x0c3dda
0c3dc0  LAB_0c3dc0: sub 0xd6c6,0xff1e
0c3dc4  jmpr cc_UC,0x0c3dda
0c3dc6  LAB_0c3dc6: mov 0xd6c6,0xff1c
0c3dca  movb 0xca7b,0xff1c
0c3dce  mov 0xd6c4,0xff1c
0c3dd2  movb RL1,#0xfb
0c3dd6  andb 0xca7d,RL1
0c3dda  LAB_0c3dda: movb RL1,0xca79
0c3dde  cmpb RL1,0x140
0c3de2  jmpr cc_NC,0x0c3df8
0c3de4  movb RL2,0xca7a
0c3de8  cmpb RL2,0x141
0c3dec  jmpr cc_NC,0x0c3df8
0c3dee  movb RL3,0xca7b
0c3df2  cmpb RL3,0x142
0c3df6  jmpr cc_C,0x0c3dfa
0c3df8  LAB_0c3df8: bset 0xfd52.0xc
0c3dfa  LAB_0c3dfa: jnb 0xfd52.0xc,0x0c3e50
0c3dfe  jnb 0xfd52.0xd,0x0c3e2a
0c3e02  movb RL1,0xca79
0c3e06  andb RL1,#0x3
0c3e08  movb RL2,0xca7a
0c3e0c  andb RL2,#0x3
0c3e0e  movbz r2,RL2
0c3e10  shl r2,#0x2
0c3e12  orb RL1,RL2
0c3e14  movb RL2,0xca7b
0c3e18  andb RL2,#0x3
0c3e1a  movbz r2,RL2
0c3e1c  shl r2,#0x4
0c3e1e  orb RL1,RL2
0c3e20  orb RL1,#0xc0
0c3e24  movb 0xca78,RL1
0c3e28  rets
0c3e2a  LAB_0c3e2a: movb RL1,0xca79
0c3e2e  andb RL1,#0x3
0c3e30  movb RL2,0xca7a
0c3e34  andb RL2,#0x3
0c3e36  movbz r2,RL2
0c3e38  shl r2,#0x2
0c3e3a  orb RL1,RL2
0c3e3c  movb RL2,0xca7b
0c3e40  andb RL2,#0x3
0c3e42  movbz r2,RL2
0c3e44  shl r2,#0x4
0c3e46  orb RL1,RL2
0c3e48  bset r1.0x7
0c3e4a  movb 0xca78,RL1
0c3e4e  rets
0c3e50  LAB_0c3e50: jnb 0xfd52.0xd,0x0c3e7a
0c3e54  movb RL1,0xca79
0c3e58  andb RL1,#0x3
0c3e5a  movb RL2,0xca7a
0c3e5e  andb RL2,#0x3
0c3e60  movbz r2,RL2
0c3e62  shl r2,#0x2
0c3e64  orb RL1,RL2
0c3e66  movb RL2,0xca7b
0c3e6a  andb RL2,#0x3
0c3e6c  movbz r2,RL2
0c3e6e  shl r2,#0x4
0c3e70  orb RL1,RL2
0c3e72  bset r1.0x6
0c3e74  movb 0xca78,RL1
0c3e78  rets
0c3e7a  LAB_0c3e7a: movb RL1,0xca79
0c3e7e  andb RL1,#0x3
0c3e80  movb RL2,0xca7a
0c3e84  andb RL2,#0x3
0c3e86  movbz r2,RL2
0c3e88  shl r2,#0x2
0c3e8a  orb RL1,RL2
0c3e8c  movb RL2,0xca7b
0c3e90  andb RL2,#0x3
0c3e92  movbz r2,RL2
0c3e94  shl r2,#0x4
0c3e96  orb RL1,RL2
0c3e98  movb 0xca78,RL1
0c3e9c  rets
*/
