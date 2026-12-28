// misf_cat_damage_weight @ 0cb346  (70 bytes)

/* looks up step map 0x7308E(rpm, load) -> 0xCAFF when misfire bit set (all 50 = 0x32 in SA58300A)
    */

void misf_cat_damage_weight(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if ((v_misf_cyl_bit & v_misf_cyl_mask) != 0) {
    lib_axis_idx_a_u8(0xb6c,0x1c,v_misf_rpm_seg >> 5);
    lib_axis_idx_b_u8(0xb75,0x1c,v_misf_load_seg._1_1_);
    uVar1 = lib_split2d_step_u8((short)&m_misf_cat_gate,0x1c);
  }
  v_misf_cat_weight = uVar1;
  return;
}


/* ---- disassembly ----
0cb346  mov [-r0],r6
0cb348  movb RL1,0xcb0d
0cb34c  movb RL6,#0x0
0cb34e  andb RL1,0xcb00
0cb352  jmpr cc_EQ,0x0cb384
0cb354  mov r12,#0xb6c
0cb358  mov r13,#0x1c
0cb35c  mov r14,0xe39e
0cb360  shr r14,#0x5
0cb362  calls 0x0a33a8
0cb366  mov r12,#0xb75
0cb36a  mov r13,#0x1c
0cb36e  movbz r14,0xe3a1
0cb372  calls 0x0a33e0
0cb376  mov r12,#0x308e
0cb37a  mov r13,#0x1c
0cb37e  calls 0x0a3372
0cb382  movb RL6,RL4
0cb384  LAB_0cb384: movb 0xcaff,RL6
0cb388  mov r6,[r0+]
0cb38a  ret
*/
