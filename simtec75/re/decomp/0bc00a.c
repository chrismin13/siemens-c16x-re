// idle_tq_reserve @ 0bc00a  (332 bytes)

/* task 0x80: idle torque reserve 0xD3E0 (idle state only): map 0x7DB62(predicted error 0xD3E4 =
   0xE16C - 0xCADB*curve 0x77B8A (3), load 0xD6DE) * curve 0x780FA(coolant)*4/256 + A/C curve
   0x7DB52(rpm/32) when FD30.8 + adaptive 0xD3E8; PT1 down cal 0x703DD / up 0x703DE; 0xD3E2 extra
   (cal 0x7098A = 0) */

void idle_tq_reserve(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  if ((v_eng_flags & 4) == 0) {
    v_idle_res_grad_k = 0;
    v_idle_res_grad_term = 0;
    v_idle_err_pred = v_idle_err_raw;
  }
  else {
    lib_axis_set_a_u16(0x9b6,0x1d,v_rpm);
    v_idle_res_grad_k = lib_split1d_u8(0x3b8a,0x1d);
    v_idle_res_grad_term = lib_mul_s16_u16_sat((short)v_rpm_grad,v_idle_res_grad_k);
    v_idle_err_pred = lib_sub_sat_s16(v_idle_err_raw,v_idle_res_grad_term);
    lib_axis_set_a_u16(0x9c8,0x1d,v_idle_err_pred + -0x8000);
    lib_axis_set_b_u16(0x9da,0x1d,v_air_charge_pred);
    uVar1 = lib_split2d_u16(0x1b62,0x1f);
    lib_axis_set_a_u8(0x45c,0x1d,v_ect);
    uVar2 = lib_split1d_u8(0xfa,0x1e);
    uVar1 = lib_mul_s16_shr8_sat(uVar1,(uVar2 & 0xff) << 2);
    if ((DAT_00fd30 & 0x100) != 0) {
      lib_axis_set_a_u8(0x465,0x1d,v_rpm32);
      uVar3 = lib_split1d_u16(0x1b52,0x1f);
      uVar1 = lib_add_u16_s16_sat_s16(uVar3,uVar1);
    }
    sVar4 = lib_add_sat_s16(v_idle_res_adapt,uVar1);
    if (-1 < sVar4) goto LAB_0bc0f2;
  }
  sVar4 = 0;
LAB_0bc0f2:
  if (sVar4 < v_idle_tq_reserve) {
    v_idle_tq_reserve = lib_lerp_s16(v_idle_tq_reserve,sVar4,(ushort)c_idle_res_k_down << 8);
  }
  else {
    v_idle_tq_reserve = lib_lerp_s16(v_idle_tq_reserve,sVar4,(ushort)c_idle_res_k_up << 8);
  }
  if ((v_eng_flags & 4) != 0) {
    sVar4 = lib_add_sat_s16(v_tq_ind_req,v_idle_tq_reserve);
    v_idle_res_extra = DAT_00cffe - sVar4;
    if (0 < v_idle_res_extra) {
      if (v_idle_res_extra < c_idle_res_extra_max) {
        return;
      }
      v_idle_res_extra = c_idle_res_extra_max;
      return;
    }
  }
  v_idle_res_extra = 0;
  return;
}


/* ---- disassembly ----
0bc00a  mov [-r0],r8
0bc00c  jnb 0xfdbe.0x2,0x0bc0e0
0bc010  mov r12,#0x9b6
0bc014  mov r13,#0x1d
0bc018  mov r14,0xe15a
0bc01c  calls 0x0a30b6
0bc020  mov r12,#0x3b8a
0bc024  mov r13,#0x1d
0bc028  calls 0x0a3168
0bc02c  movb 0xc940,RL4
0bc030  movbs r12,0xcadb
0bc034  movbz r13,RL4
0bc036  calls 0x0a49da
0bc03a  mov 0xd3e6,r4
0bc03e  mov r12,0xe16c
0bc042  mov r13,r4
0bc044  calls 0x0a4e2a
0bc048  mov 0xd3e4,r4
0bc04c  mov r12,#0x9c8
0bc050  mov r13,#0x1d
0bc054  mov r14,r4
0bc056  add r14,#0x8000
0bc05a  calls 0x0a30b6
0bc05e  mov r12,#0x9da
0bc062  mov r13,#0x1d
0bc066  mov r14,0xd6de
0bc06a  calls 0x0a310a
0bc06e  mov r12,#0x1b62
0bc072  mov r13,#0x1f
0bc076  calls 0x0a3296
0bc07a  mov r8,r4
0bc07c  mov r12,#0x45c
0bc080  mov r13,#0x1d
0bc084  movbz r14,0xcb55
0bc088  calls 0x0a3002
0bc08c  mov r12,#0xfa
0bc090  mov r13,#0x1e
0bc094  calls 0x0a3168
0bc098  movbz r13,RL4
0bc09a  shl r13,#0x2
0bc09c  mov r12,r8
0bc09e  calls 0x0a4950
0bc0a2  mov r8,r4
0bc0a4  jnb 0xfd30.0x8,0x0bc0ce
0bc0a8  mov r12,#0x465
0bc0ac  mov r13,#0x1d
0bc0b0  movbz r14,0xcada
0bc0b4  calls 0x0a3002
0bc0b8  mov r12,#0x1b52
0bc0bc  mov r13,#0x1f
0bc0c0  calls 0x0a31a0
0bc0c4  mov r12,r4
0bc0c6  mov r13,r8
0bc0c8  calls 0x0a4280
0bc0cc  mov r8,r4
0bc0ce  LAB_0bc0ce: mov r12,0xd3e8
0bc0d2  mov r13,r8
0bc0d4  calls 0x0a4270
0bc0d8  mov r8,r4
0bc0da  cmp r8,#0x0
0bc0dc  jmpr cc_SGE,0x0bc0f2
0bc0de  jmpr cc_UC,0x0bc0f0
0bc0e0  LAB_0bc0e0: movb 0xc940,0xff1c
0bc0e4  mov 0xd3e6,0xff1c
0bc0e8  mov r8,0xe16c
0bc0ec  mov 0xd3e4,r8
0bc0f0  LAB_0bc0f0: mov r8,#0x0
0bc0f2  LAB_0bc0f2: cmp r8,0xd3e0
0bc0f6  jmpr cc_SLT,0x0bc10e
0bc0f8  mov r12,0xd3e0
0bc0fc  mov r13,r8
0bc0fe  movbz r14,0x3de
0bc102  shl r14,#0x8
0bc104  calls 0x0a4352
0bc108  mov 0xd3e0,r4
0bc10c  jmpr cc_UC,0x0bc122
0bc10e  LAB_0bc10e: mov r12,0xd3e0
0bc112  mov r13,r8
0bc114  movbz r14,0x3dd
0bc118  shl r14,#0x8
0bc11a  calls 0x0a4352
0bc11e  mov 0xd3e0,r4
0bc122  LAB_0bc122: jnb 0xfdbe.0x2,0x0bc14e
0bc126  mov r12,0xe588
0bc12a  mov r13,0xd3e0
0bc12e  calls 0x0a4270
0bc132  mov r8,0xcffe
0bc136  sub r8,r4
0bc138  cmp r8,#0x0
0bc13a  jmpr cc_SLE,0x0bc14e
0bc13c  cmp r8,0x98a
0bc140  jmpr cc_SGE,0x0bc144
0bc142  jmpr cc_UC,0x0bc148
0bc144  LAB_0bc144: mov r8,0x98a
0bc148  LAB_0bc148: mov 0xd3e2,r8
0bc14c  jmpr cc_UC,0x0bc152
0bc14e  LAB_0bc14e: mov 0xd3e2,0xff1c
0bc152  LAB_0bc152: mov r8,[r0+]
0bc154  rets
*/
