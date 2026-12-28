// ign_knock_retard_eff @ 0bae8a  (68 bytes)

/* 0xC92C = min(C1B8, C92D); 0xC92B = C919 - C92C; 0xD380 = efficiency at that retard (used by the
   air reserve, not a knock action) */

void ign_knock_retard_eff(void)

{
  if ((((v_tq_ctrl_flags & 2) != 0) && ((v_eng_flags & 2) == 0)) && ((v_eng_flags & 1) == 0)) {
    v_ign_retard_used = v_ign_retard_lim;
    if (v_ign_retard_exh_lim <= v_ign_retard_lim) {
      v_ign_retard_used = v_ign_retard_exh_lim;
    }
    DAT_00c92b = lib_sub_sat_u8(v_ign_opt,v_ign_retard_used);
    v_ign_retard_eff = lib_map1d_u16_x8(0x9ae8,v_ign_retard_used);
  }
  return;
}


/* ---- disassembly ----
0bae8a  jnb 0xfd6c.0x1,0x0baecc
0bae8e  jb 0xfdbe.0x1,0x0baecc
0bae92  jb 0xfdbe.0x0,0x0baecc
0bae96  movb RL1,0xc1b8
0bae9a  cmpb RL1,0xc92d
0bae9e  jmpr cc_NC,0x0baea6
0baea0  movb RL1,0xc1b8
0baea4  jmpr cc_UC,0x0baeaa
0baea6  LAB_0baea6: movb RL1,0xc92d
0baeaa  LAB_0baeaa: movb 0xc92c,RL1
0baeae  movbz r12,0xc919
0baeb2  movbz r13,RL1
0baeb4  calls 0x0a4e94
0baeb8  movb 0xc92b,RL4
0baebc  mov r12,#0x9ae8
0baec0  movbz r13,0xc92c
0baec4  calls 0x0a35ae
0baec8  mov 0xd380,r4
0baecc  LAB_0baecc: rets
*/
