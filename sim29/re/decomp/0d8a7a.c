// tq_idle_aux_reserve @ 0d8a7a  (64 bytes)

/* 10 ms Q2 (task 0x31): idle aux torque reserve v_tq_aux_res (0xD36E) = PT1(0xF18E2) of map
   0x93B22(0xC9F0)-0x8000 while idle & 0xFD28.13 (disabled by c_tq_aux_res_dis 0xF22BF=1) */

void tq_idle_aux_reserve(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  
  uVar1 = v_eng_state_flags;
  if ((((uVar1 & 0x400) == 0) || (c_tq_aux_res_dis != '\0')) ||
     (uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x2000) == 0)) {
    sVar3 = 0;
  }
  else {
    uVar2 = v_evap_vapor_conc;
    sVar3 = lib_map1d_u16_x16(0x7b22,uVar2);
    sVar3 = sVar3 + -0x8000;
  }
  uVar2 = v_tq_aux_res;
  uVar2 = lib_lerp_s16(uVar2,sVar3,(ushort)c_tq_aux_res_k << 8);
  v_tq_aux_res = uVar2;
  return;
}


/* ---- disassembly ----
0d8a7a  mov [-r0],r9
0d8a7c  jnb 0xfd30.0xa,0x0d8aa0
0d8a80  movb RL4,0x22bf
0d8a84  cmpb RL4,#0x0
0d8a86  jmpr cc_NE,0x0d8aa0
0d8a88  jnb 0xfd28.0xd,0x0d8aa0
0d8a8c  mov r12,#0x7b22
0d8a90  mov r13,0xc9f0
0d8a94  calls 0x097dbc
0d8a98  mov r9,r4
0d8a9a  add r9,#0x8000
0d8a9e  jmpr cc_UC,0x0d8aa2
0d8aa0  LAB_0d8aa0: mov r9,#0x0
0d8aa2  LAB_0d8aa2: mov r12,0xd36e
0d8aa6  mov r13,r9
0d8aa8  movbz r14,0x18e2
0d8aac  shl r14,#0x8
0d8aae  calls 0x0985e2
0d8ab2  mov 0xd36e,r4
0d8ab6  mov r9,[r0+]
0d8ab8  rets
*/
