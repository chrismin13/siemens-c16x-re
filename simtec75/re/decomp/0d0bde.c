// tq_target_from_demand @ 0d0bde  (90 bytes)

/* torque target 0xE4E6 = 0xE4D6 + (0xE4CC-0xE4D6)*0xE5EE/32768 (net torque, 20 ms); 0xE4EA =
   min(target, 0xE4D4); 0xE4E8 = max(0xE4D6-loss, 0) only when drivetrain not engaged (0xFD40.13
   clear), else 0 (min request in the coordinator) */

void tq_target_from_demand(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_sub_sat_s16(v_tq_max,v_tq_min);
  uVar1 = lib_mul_s16_u16_shr15_sat(uVar1,v_demand_final);
  v_tq_target = lib_add_sat_s16(uVar1,v_tq_min);
  v_tq_target_capped = v_tq_target;
  if (v_tq_max_b <= v_tq_target) {
    v_tq_target_capped = v_tq_max_b;
  }
  v_tq_floor_neutral = lib_sub_sat_s16(v_tq_min,v_tq_loss);
  if ((-1 < v_tq_floor_neutral) && ((v_drv_flags & 0x2000) == 0)) {
    return;
  }
  v_tq_floor_neutral = 0;
  return;
}


/* ---- disassembly ----
0d0bde  mov r12,0xe4cc
0d0be2  mov r13,0xe4d6
0d0be6  calls 0x0a4e2a
0d0bea  mov r12,r4
0d0bec  mov r13,0xe5ee
0d0bf0  calls 0x0a4a5a
0d0bf4  mov r12,r4
0d0bf6  mov r13,0xe4d6
0d0bfa  calls 0x0a4270
0d0bfe  mov 0xe4e6,r4
0d0c02  cmp r4,0xe4d4
0d0c06  jmpr cc_SGE,0x0d0c0e
0d0c08  mov r12,0xe4e6
0d0c0c  jmpr cc_UC,0x0d0c12
0d0c0e  LAB_0d0c0e: mov r12,0xe4d4
0d0c12  LAB_0d0c12: mov 0xe4ea,r12
0d0c16  mov r12,0xe4d6
0d0c1a  mov r13,0xe646
0d0c1e  calls 0x0a4e2a
0d0c22  mov r12,r4
0d0c24  cmp r12,#0x0
0d0c26  jmpr cc_SLT,0x0d0c32
0d0c28  jb 0xfd40.0xd,0x0d0c32
0d0c2c  mov 0xe4e8,r12
0d0c30  rets
0d0c32  LAB_0d0c32: mov 0xe4e8,0xff1c
0d0c36  rets
*/
