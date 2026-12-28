// lam_ofs_init @ 0d7890  (42 bytes)

/* When the starter begins to turn (from 0d7bc6): the rear-O2 correction 0xF4B4 starts from the
   stored one 0xF4AA, and 0xF4B6 = weight of its quick part by catalyst age 0xF5CC (map 0x73169) */

void lam_ofs_init(void)

{
  lib_axis_set_a_u8(0xa64,0x1c,v_cat_age_metric);
  DAT_00f4b6 = lib_split1d_u8((short)&m_lam_rear_p_weight,0x1c);
  v_lam_dly_trim_i = DAT_00f4aa;
  return;
}


/* ---- disassembly ----
0d7890  mov r12,#0xa64
0d7894  mov r13,#0x1c
0d7898  movbz r14,0xf5cc
0d789c  calls 0x0a3002
0d78a0  mov r12,#0x3169
0d78a4  mov r13,#0x1c
0d78a8  calls 0x0a3168
0d78ac  movb 0xf4b6,RL4
0d78b0  mov r12,0xf4aa
0d78b4  mov 0xf4b4,r12
0d78b8  rets
*/
