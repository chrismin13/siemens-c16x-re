// sys_cal_copy_f6b8 @ 0d4d3e  (154 bytes)

/* F6B8..F6BE = per-cylinder fuel factors (cal 0xAB..0xAE x 0xAA / 4); CBCB..CBCE = per-cylinder
   spark trims (cal 0x9D..0xA0 + 0x9C) */

void sys_cal_copy_f6b8(void)

{
  DAT_00f6b8 = (ushort)(byte)c_fuel_cyl_fac_1 * (ushort)c_fuel_cyl_fac_common >> 2;
  DAT_00f6ba = (ushort)c_fuel_cyl_fac_1._1_1_ * (ushort)c_fuel_cyl_fac_common >> 2;
  DAT_00f6bc = (ushort)(byte)c_fuel_cyl_fac_3 * (ushort)c_fuel_cyl_fac_common >> 2;
  DAT_00f6be = (ushort)c_fuel_cyl_fac_3._1_1_ * (ushort)c_fuel_cyl_fac_common >> 2;
  DAT_00cbcb = lib_s16_to_s8_sat((short)(char)c_ign_ofs_cyl1 + (short)DAT_07009b._1_1_);
  DAT_00cbcc = lib_s16_to_s8_sat((short)c_ign_ofs_cyl1._1_1_ + (short)DAT_07009b._1_1_);
  DAT_00cbcd = lib_s16_to_s8_sat((short)c_ign_ofs_cyl4 + (short)DAT_07009b._1_1_);
  DAT_00cbce = lib_s16_to_s8_sat((short)c_ign_ofs_cyl2 + (short)DAT_07009b._1_1_);
  return;
}


/* ---- disassembly ----
0d4d3e  movbz r12,0xab
0d4d42  movbz r13,0xaa
0d4d46  mulu r12,r13
0d4d48  mov r12,0xfe0e
0d4d4c  shr r12,#0x2
0d4d4e  mov 0xf6b8,r12
0d4d52  movbz r13,0xac
0d4d56  movbz r14,0xaa
0d4d5a  mulu r13,r14
0d4d5c  mov r13,0xfe0e
0d4d60  shr r13,#0x2
0d4d62  mov 0xf6ba,r13
0d4d66  movbz r14,0xad
0d4d6a  movbz r15,0xaa
0d4d6e  mulu r14,r15
0d4d70  mov r14,0xfe0e
0d4d74  shr r14,#0x2
0d4d76  mov 0xf6bc,r14
0d4d7a  movbz r15,0xae
0d4d7e  movbz r1,0xaa
0d4d82  mulu r15,r1
0d4d84  mov r15,0xfe0e
0d4d88  shr r15,#0x2
0d4d8a  mov 0xf6be,r15
0d4d8e  movbs r12,0x9d
0d4d92  movbs r1,0x9c
0d4d96  add r12,r1
0d4d98  calls 0x0a4d0e
0d4d9c  movb 0xcbcb,RL4
0d4da0  movbs r12,0x9e
0d4da4  movbs r13,0x9c
0d4da8  add r12,r13
0d4daa  calls 0x0a4d0e
0d4dae  movb 0xcbcc,RL4
0d4db2  movbs r12,0x9f
0d4db6  movbs r13,0x9c
0d4dba  add r12,r13
0d4dbc  calls 0x0a4d0e
0d4dc0  movb 0xcbcd,RL4
0d4dc4  movbs r12,0xa0
0d4dc8  movbs r13,0x9c
0d4dcc  add r12,r13
0d4dce  calls 0x0a4d0e
0d4dd2  movb 0xcbce,RL4
0d4dd6  rets
*/
