// ign_basic_adv @ 0aa22e  (168 bytes)

/* latest allowed angle 0xC1B9 = 0xC919 - 0xC1B8 - temporary reduction (map all 0). Larger counts =
   more advance */

void ign_basic_adv(void)

{
  if ((v_tq_ctrl_flags & 2) == 0) {
    return;
  }
  if ((v_mon_faults_b & 8) != 0) {
    v_ign_tmp_red = '\0';
    if (DAT_00c1bb == '\0') {
      v_mon_faults_b = v_mon_faults_b & 0xfff3;
    }
    goto LAB_0aa2ac;
  }
  if (v_ign_tq_angle < v_ign_angle_latest_raw) {
    if ((v_mon_faults_b & 4) == 0) {
      v_mon_faults_b = v_mon_faults_b | 4;
      DAT_00c1bb = c_ign_tmp_red_hold;
    }
    if (DAT_00c1bb != '\0') {
      v_ign_tmp_red = lib_map2d_u8_x8y8(0x894c,v_rpm32,v_air_charge_pred._1_1_);
      goto LAB_0aa2ac;
    }
    if (c_ign_tmp_red_decay < v_ign_tmp_red) {
      v_ign_tmp_red = v_ign_tmp_red - c_ign_tmp_red_decay;
      goto LAB_0aa2ac;
    }
  }
  else {
    v_ign_tmp_red = '\0';
    if (((v_mon_faults_b & 4) == 0) || (DAT_00c1bb != '\0')) goto LAB_0aa2ac;
  }
  v_ign_tmp_red = '\0';
  DAT_00c1bb = c_ign_tmp_red_lockout;
  v_mon_faults_b = v_mon_faults_b | 8;
LAB_0aa2ac:
  v_ign_angle_latest_raw = lib_sub_sat_u8(v_ign_opt,v_ign_retard_lim);
  v_ign_angle_latest = lib_sub_sat_u8(v_ign_angle_latest_raw,v_ign_tmp_red);
  if (DAT_00c1bb != '\0') {
    DAT_00c1bb = DAT_00c1bb + -1;
  }
  return;
}


/* ---- disassembly ----
0aa22e  jnb 0xfd6c.0x1,0x0aa2d4
0aa232  jb 0xfd22.0x3,0x0aa29e
0aa236  movb RL1,0xc927
0aa23a  cmpb RL1,0xc1bd
0aa23e  jmpr cc_NC,0x0aa284
0aa240  jb 0xfd22.0x2,0x0aa24e
0aa244  bset 0xfd22.0x2
0aa246  movb RL2,0x1ca
0aa24a  movb 0xc1bb,RL2
0aa24e  LAB_0aa24e: movb RL1,0xc1bb
0aa252  jmpr cc_EQ,0x0aa26a
0aa254  mov r12,#0x894c
0aa258  movbz r13,0xcada
0aa25c  movbz r14,0xd6df
0aa260  calls 0x0a36bc
0aa264  movb 0xc1bc,RL4
0aa268  jmpr cc_UC,0x0aa2ac
0aa26a  LAB_0aa26a: movb RL1,0xc1bc
0aa26e  cmpb RL1,0x1c8
0aa272  jmpr cc_UGT,0x0aa27a
0aa274  movb 0xc1bc,0xff1c
0aa278  jmpr cc_UC,0x0aa292
0aa27a  LAB_0aa27a: movb RL1,0x1c8
0aa27e  subb 0xc1bc,RL1
0aa282  jmpr cc_UC,0x0aa2ac
0aa284  LAB_0aa284: movb 0xc1bc,0xff1c
0aa288  jnb 0xfd22.0x2,0x0aa2ac
0aa28c  movb RL1,0xc1bb
0aa290  jmpr cc_NE,0x0aa2ac
0aa292  LAB_0aa292: movb RL1,0x1c9
0aa296  movb 0xc1bb,RL1
0aa29a  bset 0xfd22.0x3
0aa29c  jmpr cc_UC,0x0aa2ac
0aa29e  LAB_0aa29e: movb 0xc1bc,0xff1c
0aa2a2  movb RL1,0xc1bb
0aa2a6  jmpr cc_NE,0x0aa2ac
0aa2a8  bclr 0xfd22.0x3
0aa2aa  bclr 0xfd22.0x2
0aa2ac  LAB_0aa2ac: movbz r12,0xc919
0aa2b0  movbz r13,0xc1b8
0aa2b4  calls 0x0a4e94
0aa2b8  movb 0xc1bd,RL4
0aa2bc  movbz r12,RL4
0aa2be  movbz r13,0xc1bc
0aa2c2  calls 0x0a4e94
0aa2c6  movb 0xc1b9,RL4
0aa2ca  movb RL1,0xc1bb
0aa2ce  jmpr cc_EQ,0x0aa2d4
0aa2d0  addb 0xc1bb,0xff1e
0aa2d4  LAB_0aa2d4: rets
*/
