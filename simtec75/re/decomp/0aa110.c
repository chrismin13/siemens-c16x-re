// ign_temp_corr_weight @ 0aa110  (162 bytes)

/* C1B5/C1B4 = temperature corrections weighted by rpm x load maps */

void ign_temp_corr_weight(void)

{
  undefined1 uVar1;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    lib_axis_set_a_u8(999,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x3f0,0x1d,v_air_charge_pred._1_1_);
    if (v_ign_corr_cool_raw < '\0') {
      uVar1 = lib_split2d_u8(0x2cbc,0x1d);
      v_ign_corr_cool = lib_mul_s8_u8_shr8((short)v_ign_corr_cool_raw,uVar1);
    }
    else {
      uVar1 = lib_split2d_u8(0x2cec,0x1d);
      v_ign_corr_cool = lib_mul_s8_u8_shr8((short)v_ign_corr_cool_raw,uVar1);
    }
    if (-1 < v_ign_corr_iat_raw) {
      uVar1 = lib_split2d_u8(0x25fc,0x1d);
      v_ign_corr_iat = lib_mul_s8_u8_shr8((short)v_ign_corr_iat_raw,uVar1);
      return;
    }
    uVar1 = lib_split2d_u8(0x25cc,0x1d);
    v_ign_corr_iat = lib_mul_s8_u8_shr8((short)v_ign_corr_iat_raw,uVar1);
  }
  return;
}


/* ---- disassembly ----
0aa110  jnb 0xfd6c.0x1,0x0aa1b0
0aa114  mov r12,#0x3e7
0aa118  mov r13,#0x1d
0aa11c  movbz r14,0xcada
0aa120  calls 0x0a3002
0aa124  mov r12,#0x3f0
0aa128  mov r13,#0x1d
0aa12c  movbz r14,0xd6df
0aa130  calls 0x0a3058
0aa134  movb RL1,0xc1b6
0aa138  cmpb RL1,#0x0
0aa13a  jmpr cc_SGE,0x0aa158
0aa13c  mov r12,#0x2cbc
0aa140  mov r13,#0x1d
0aa144  calls 0x0a31d8
0aa148  movbz r13,RL4
0aa14a  movbs r12,0xc1b6
0aa14e  calls 0x0a4884
0aa152  movb 0xc1b5,RL4
0aa156  jmpr cc_UC,0x0aa172
0aa158  LAB_0aa158: mov r12,#0x2cec
0aa15c  mov r13,#0x1d
0aa160  calls 0x0a31d8
0aa164  movbz r13,RL4
0aa166  movbs r12,0xc1b6
0aa16a  calls 0x0a4884
0aa16e  movb 0xc1b5,RL4
0aa172  LAB_0aa172: movb RL1,0xc1b7
0aa176  cmpb RL1,#0x0
0aa178  jmpr cc_SLT,0x0aa196
0aa17a  mov r12,#0x25fc
0aa17e  mov r13,#0x1d
0aa182  calls 0x0a31d8
0aa186  movbz r13,RL4
0aa188  movbs r12,0xc1b7
0aa18c  calls 0x0a4884
0aa190  movb 0xc1b4,RL4
0aa194  rets
0aa196  LAB_0aa196: mov r12,#0x25cc
0aa19a  mov r13,#0x1d
0aa19e  calls 0x0a31d8
0aa1a2  movbz r13,RL4
0aa1a4  movbs r12,0xc1b7
0aa1a8  calls 0x0a4884
0aa1ac  movb 0xc1b4,RL4
0aa1b0  LAB_0aa1b0: rets
*/
