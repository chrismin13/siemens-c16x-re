// misf_cat_cut_recov_sm @ 0c722e  (100 bytes)

/* called by 0c6b3a when 0xFD58.14 set: 5-state machine 0xCA94 clearing misfire cyl-cut 0xCA93 after
   fuel-cut timer 0xF644 (0x70748=1000) */

void misf_cat_cut_recov_sm(void)

{
  switch(v_misf_recov_state) {
  case 0:
    if ((v_eng_flags & 0x20) == 0) {
      v_misf_recov_state = 2;
      DAT_00f644 = 0;
      return;
    }
    break;
  case 1:
    v_misf_recov_cnt = c_misf_recov_cnt_init;
    v_misf_recov_state = 2;
    return;
  case 2:
    if ((v_eng_flags & 0x20) != 0) {
      DAT_00f644 = c_misf_recov_fc_tmr;
      v_misf_recov_state = 0;
      return;
    }
    break;
  case 3:
    if ((v_eng_flags & 0x20) == 0) {
      v_misf_recov_state = 2;
      return;
    }
    break;
  case 4:
    if ((v_eng_flags & 0x20) != 0) {
      v_misf_cut_cyl_cnt = 0;
      v_misf_recov_cnt = 0;
      v_misf_cyl_cut_mask = 0;
      v_misf_map_flags = v_misf_map_flags & 0xbfdf;
      v_misf_recov_state = 1;
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0c722e  movb RL1,0xca94
0c7232  cmpb RL1,#0x4
0c7234  jmpr cc_UGT,0x0c7290
0c7236  movbz r12,RL1
0c7238  shl r12,#0x1
0c723a  add r12,#0x9f14
0c723e  mov r12,[r12]
0c7240  switchD: jmpi cc_UC,[r12]
0c7242  caseD_0: jb 0xfdbe.0x5,0x0c7290
0c7246  mov 0xf644,0xff1c
0c724a  jmpr cc_UC,0x0c726c
0c724c  caseD_1: movb RL1,0x212
0c7250  movb 0xca92,RL1
0c7254  jmpr cc_UC,0x0c726c
0c7256  caseD_2: jnb 0xfdbe.0x5,0x0c7290
0c725a  mov r12,0x748
0c725e  mov 0xf644,r12
0c7262  movb 0xca94,0xff1c
0c7266  ret
0c7268  caseD_3: jb 0xfdbe.0x5,0x0c7290
0c726c  LAB_0c726c: movb RL1,#0x2
0c726e  movb 0xca94,RL1
0c7272  ret
0c7274  caseD_4: jnb 0xfdbe.0x5,0x0c7290
0c7278  movb 0xca95,0xff1c
0c727c  movb 0xca92,0xff1c
0c7280  movb 0xca93,0xff1c
0c7284  bclr 0xfd58.0x5
0c7286  bclr 0xfd58.0xe
0c7288  movb RL1,#0x1
0c728a  movb 0xca94,RL1
0c728e  bset 0xfd44.0x7
0c7290  default: ret
*/
