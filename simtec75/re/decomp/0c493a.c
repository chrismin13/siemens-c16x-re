// air_model_init @ 0c493a  (154 bytes)

/* WARNING: Removing unreachable block (ram,0x0c4994) */
/* seeds ambient, manifold and lag pressures from NVM baro D74E, clears PI terms, manifold const
   D74C=0x1190, first charge D6EA from 7015E and IAT */

void air_model_init(void)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  
  v_air_p_amb = v_air_baro_nvm;
  v_air_baro_pi_i_f = 0;
  v_air_pi_i_f = 0;
  v_air_p_amb_corr = v_air_baro_nvm;
  v_air_p_man = v_air_baro_nvm;
  v_air_p_man_lag = v_air_baro_nvm;
  DAT_00d734 = v_air_baro_nvm;
  DAT_00d720 = 0;
  v_air_p_man_dp = 0;
  uVar3 = lib_div_u32(0x32f0);
  sVar2 = (short)(uVar3 >> 0x10);
  if (sVar2 == 0) {
    sVar2 = 0;
  }
  else {
    sVar2 = sVar2 * (ushort)c_air_init_charge_k;
  }
  iVar1 = (uVar3 & 0xffff) * (uint)(ushort)c_air_init_charge_k;
  v_air_charge_cyl =
       lib_div_u32_u16_rnd_sat((short)iVar1,sVar2 + (short)((uint)iVar1 >> 0x10),v_iat + 300);
  v_air_man_const = 0x1190;
  v_air_const_div = 1;
  if (c_air_vman_update_div != 0) {
    v_air_const_div = (undefined1)(1 << (ushort)c_air_vman_update_div);
  }
  return;
}


/* ---- disassembly ----
0c493a  mov r12,0xd74e
0c493e  mov 0xd706,r12
0c4942  mov 0xd70e,0xff1c
0c4946  mov 0xd6fc,0xff1c
0c494a  mov 0xd708,r12
0c494e  mov 0xd702,r12
0c4952  mov 0xd736,r12
0c4956  mov 0xd734,r12
0c495a  mov 0xd720,0xff1c
0c495e  mov 0xd704,0xff1c
0c4962  mov r4,r12
0c4964  mov r13,#0x32f0
0c4968  mulu r4,r13
0c496a  mov r5,0xfe0c
0c496e  mov r4,0xfe0e
0c4972  mov r10,#0x11f
0c4976  mov r11,#0x0
0c4978  calls 0x0dfe7e
0c497c  mov r12,r4
0c497e  mov r13,r5
0c4980  movbz r14,0x15e
0c4984  mov r15,#0x0
0c4986  or r13,r13
0c4988  jmpr cc_EQ,0x0c4990
0c498a  mulu r13,r14
0c498c  mov r13,0xfe0e
0c4990  LAB_0c4990: or r15,r15
0c4992  jmpr cc_EQ,0x0c499a
0c4994  mulu r15,r12
0c4996  add r13,0xfe0e
0c499a  LAB_0c499a: mulu r12,r14
0c499c  add r13,0xfe0c
0c49a0  mov r12,0xfe0e
0c49a4  movbz r14,0xcb4f
0c49a8  add r14,#0x12c
0c49ac  calls 0x0a4528
0c49b0  mov 0xd6ea,r4
0c49b4  mov r12,#0x1190
0c49b8  mov 0xd74c,r12
0c49bc  movb RL1,#0x1
0c49be  movb 0xca81,RL1
0c49c2  movb RL2,0x2c8
0c49c6  jmpr cc_EQ,0x0c49d2
0c49c8  movbz r13,RL2
0c49ca  mov r3,#0x1
0c49cc  shl r3,r13
0c49ce  movb 0xca81,RL3
0c49d2  LAB_0c49d2: rets
*/
