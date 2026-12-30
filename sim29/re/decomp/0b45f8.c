// ign_temp_corr_weight @ 0b45f8  (136 bytes)

/* 20 ms (0b30dc even passes): weight 0xE177/0xE178 by rpm x load maps 0xF9E00 (opt pos), 0xF969A
   (base pos), 0xF966A (base neg) -> 0xE176/0xE175 (homolog S75 0aa110) */

void ign_temp_corr_weight(void)

{
  char cVar1;
  undefined1 uVar2;
  
  uVar2 = v_rpm_u8;
  lib_axis_set_a_u8(0x1346,0x3d,uVar2);
  uVar2 = v_air_charge._1_1_;
  lib_axis_set_b_u8(0x10b5,0x3d,uVar2);
  cVar1 = DAT_00e177;
  if (cVar1 < '\0') {
    v_ign_temp_corr_opt = 0;
  }
  else {
    uVar2 = lib_split2d_u8(0x1e00,0x3e);
    cVar1 = DAT_00e177;
    uVar2 = lib_mul_s8_u8_shr8((short)cVar1,uVar2);
    v_ign_temp_corr_opt = uVar2;
  }
  cVar1 = DAT_00e178;
  if (-1 < cVar1) {
    uVar2 = lib_split2d_u8(0x169a,0x3e);
    cVar1 = DAT_00e178;
    uVar2 = lib_mul_s8_u8_shr8((short)cVar1,uVar2);
    v_ign_temp_corr_base = uVar2;
    return;
  }
  uVar2 = lib_split2d_u8(0x166a,0x3e);
  cVar1 = DAT_00e178;
  uVar2 = lib_mul_s8_u8_shr8((short)cVar1,uVar2);
  v_ign_temp_corr_base = uVar2;
  return;
}


/* ---- disassembly ----
0b45f8  mov r12,#0x1346
0b45fc  mov r13,#0x3d
0b4600  movbz r14,0xe2c0
0b4604  calls 0x0973ea
0b4608  mov r12,#0x10b5
0b460c  mov r13,#0x3d
0b4610  movbz r14,0xd047
0b4614  calls 0x09738c
0b4618  movb RL4,0xe177
0b461c  cmpb RL4,#0x0
0b461e  jmpr cc_SGE,0x0b4626
0b4620  movb 0xe176,0xff1c
0b4624  jmpr cc_UC,0x0b4640
0b4626  LAB_0b4626: mov r12,#0x1e00
0b462a  mov r13,#0x3e
0b462e  calls 0x097624
0b4632  movbz r13,RL4
0b4634  movbs r12,0xe177
0b4638  calls 0x098b2c
0b463c  movb 0xe176,RL4
0b4640  LAB_0b4640: movb RL4,0xe178
0b4644  cmpb RL4,#0x0
0b4646  jmpr cc_SGE,0x0b4664
0b4648  mov r12,#0x166a
0b464c  mov r13,#0x3e
0b4650  calls 0x097624
0b4654  movbz r13,RL4
0b4656  movbs r12,0xe178
0b465a  calls 0x098b2c
0b465e  movb 0xe175,RL4
0b4662  rets
0b4664  LAB_0b4664: mov r12,#0x169a
0b4668  mov r13,#0x3e
0b466c  calls 0x097624
0b4670  movbz r13,RL4
0b4672  movbs r12,0xe178
0b4676  calls 0x098b2c
0b467a  movb 0xe175,RL4
0b467e  rets
*/
