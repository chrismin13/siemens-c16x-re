// tq_actual_calc @ 0ab526  (112 bytes)

/* Works out the torque the engine is delivering now (every 10 ms, task 0x87, 0ce7f0; only while
   0xFD6C.1 is set). Share = spark factor 0xE764 x share of injections 0xE670 x mixture factor
   0xCFD8; 0xCFF8 = 0xCFF0 = best torque 0xE55C x share, not below 0; 0xCFF2 = 0xCFF0 + loss 0xE646
   (loss is negative); 0xCFFA = 0xCADB x cal 0x701B0 (stock 0); 0xCFF4 = 0xCFF2 - 0xCFFA, read by
   nobody. All torques X/32 Nm (0ab52e, 0ab538) */

void tq_actual_calc(void)

{
  undefined2 uVar1;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    uVar1 = lib_mul_u16_shr15_sat(v_ign_eff_final,v_tq_cyl_eff);
    uVar1 = lib_mul_u16_shr15_sat(uVar1,v_tq_lam_eff);
    DAT_00cff6 = lib_mul_u16_shr15_sat(uVar1,0x8000);
    DAT_00cff8 = lib_mul_s16_u16_shr15_sat(v_tq_act_base,DAT_00cff6);
    if (DAT_00cff8 < 0) {
      DAT_00cff8 = 0;
    }
  }
  v_tq_act_ind = DAT_00cff8;
  v_tq_act_eff = lib_add_sat_s16(v_tq_loss);
  v_tq_act_accel_part = (short)v_rpm_grad * (ushort)c_tq_report_rpm_k;
  v_tq_act_eff_corr = lib_sub_sat_s16(v_tq_act_eff,v_tq_act_accel_part);
  return;
}


/* ---- disassembly ----
0ab526  jnb 0xfd6c.0x1,0x0ab564
0ab52a  mov r12,0xe764
0ab52e  mov r13,0xe670
0ab532  calls 0x0a4b7c
0ab536  mov r12,r4
0ab538  mov r13,0xcfd8
0ab53c  calls 0x0a4b7c
0ab540  mov r12,r4
0ab542  mov r13,#0x8000
0ab546  calls 0x0a4b7c
0ab54a  mov 0xcff6,r4
0ab54e  mov r12,0xe55c
0ab552  mov r13,r4
0ab554  calls 0x0a4a5a
0ab558  mov r12,r4
0ab55a  cmp r12,#0x0
0ab55c  jmpr cc_SGE,0x0ab560
0ab55e  mov r12,#0x0
0ab560  LAB_0ab560: mov 0xcff8,r12
0ab564  LAB_0ab564: mov r12,0xcff8
0ab568  mov 0xcff0,r12
0ab56c  mov r13,0xe646
0ab570  calls 0x0a4270
0ab574  mov 0xcff2,r4
0ab578  movbs r12,0xcadb
0ab57c  movbz r13,0x1b0
0ab580  mul r12,r13
0ab582  mov 0xcffa,0xfe0e
0ab586  mov r12,r4
0ab588  mov r13,0xcffa
0ab58c  calls 0x0a4e2a
0ab590  mov 0xcff4,r4
0ab594  rets
*/
