// ign_knock_limit_f @ 0bae42  (72 bytes)

/* 0xD382 from exhaust temp 0xE458 (offset when hot); 0xC92D = curve(D382), all 255 = inert */

void ign_knock_limit_f(void)

{
  if (((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) {
    if (c_ign_knock_lim_hot_thr < v_exh_temp_ign_lim) {
      v_exh_temp_ign_lim = v_exh_temp + c_ign_knock_lim_hot_ofs;
      if (0x7ff0 < v_exh_temp_ign_lim) {
        v_exh_temp_ign_lim = 0x7ff0;
      }
    }
    else {
      v_exh_temp_ign_lim = v_exh_temp;
    }
    v_ign_retard_exh_lim = lib_map1d_u8_x16(0x9ae0,v_exh_temp_ign_lim);
  }
  return;
}


/* ---- disassembly ----
0bae42  jb 0xfdbe.0x1,0x0bae88
0bae46  jb 0xfdbe.0x0,0x0bae88
0bae4a  mov r12,0xd382
0bae4e  cmp r12,0x796
0bae52  jmpr cc_ULE,0x0bae70
0bae54  mov r13,0xe458
0bae58  add r13,0x798
0bae5c  mov 0xd382,r13
0bae60  cmp r13,#0x7ff0
0bae64  jmpr cc_ULE,0x0bae78
0bae66  mov r12,#0x7ff0
0bae6a  mov 0xd382,r12
0bae6e  jmpr cc_UC,0x0bae78
0bae70  LAB_0bae70: mov r12,0xe458
0bae74  mov 0xd382,r12
0bae78  LAB_0bae78: mov r12,#0x9ae0
0bae7c  mov r13,0xd382
0bae80  calls 0x0a3524
0bae84  movb 0xc92d,RL4
0bae88  LAB_0bae88: rets
*/
