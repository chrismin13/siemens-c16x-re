// tq_net_calc_10ms @ 09cb54  (104 bytes)

/* 10 ms (task 0x30 0d2940): computes v_tq_eff_prod 0xC8D0, indicated torque v_tq_ind_act 0xC8D2,
   gross torque 0xC8D4, rotational inertia torque 0xC8D8 = dRPM * c_tq_eng_inertia (0xF1A06=18), and
   net flywheel torque v_tq_flywheel 0xC8D6 */

void tq_net_calc_10ms(void)

{
  char cVar1;
  undefined2 uVar2;
  short sVar3;
  undefined2 uVar4;
  
  uVar4 = v_ign_eff_final;
  uVar2 = v_tq_cyl_cut_act_eff;
  uVar2 = lib_mul_u16_shr15_sat(uVar4,uVar2);
  uVar4 = DAT_00d01e;
  uVar2 = lib_mul_u16_shr15_sat(uVar2,uVar4);
  v_tq_eff_prod = uVar2;
  uVar4 = v_tq_act_ind;
  sVar3 = lib_mul_s16_u16_shr15_sat(uVar4,uVar2);
  if (sVar3 < 1) {
    sVar3 = 0;
  }
  v_tq_ind_act = sVar3;
  uVar4 = v_tq_loss;
  uVar4 = lib_add_sat_s16(sVar3,uVar4);
  DAT_00c8d4 = uVar4;
  cVar1 = v_rpm_accel_s8;
  uVar2 = lib_mul_s16_u16_sat((short)cVar1,c_tq_eng_inertia);
  v_tq_inertia = uVar2;
  uVar4 = DAT_00c8d4;
  uVar4 = lib_sub_sat_s16(uVar4,uVar2);
  v_tq_flywheel = uVar4;
  return;
}


/* ---- disassembly ----
09cb54  mov [-r0],r9
09cb56  mov r12,0xcb0c
09cb5a  mov r13,0xd386
09cb5e  calls 0x098c60
09cb62  mov r12,r4
09cb64  mov r13,0xd01e
09cb68  calls 0x098c60
09cb6c  mov 0xc8d0,r4
09cb70  mov r12,0xd3bc
09cb74  mov r13,r4
09cb76  calls 0x098ba0
09cb7a  mov r9,r4
09cb7c  cmp r9,#0x0
09cb7e  jmpr cc_SLE,0x09cb86
09cb80  jmpr cc_UC,0x09cb82
09cb82  LAB_09cb82: mov r4,r9
09cb84  jmpr cc_UC,0x09cb88
09cb86  LAB_09cb86: mov r4,#0x0
09cb88  LAB_09cb88: mov 0xc8d2,r4
09cb8c  mov r12,r4
09cb8e  mov r13,0xd376
09cb92  calls 0x0984b2
09cb96  mov 0xc8d4,r4
09cb9a  movbs r12,0xe2c1
09cb9e  movbz r13,0x1a06
09cba2  calls 0x098c28
09cba6  mov 0xc8d8,r4
09cbaa  mov r12,0xc8d4
09cbae  mov r13,r4
09cbb0  calls 0x09904a
09cbb4  mov 0xc8d6,r4
09cbb8  mov r9,[r0+]
09cbba  rets
*/
