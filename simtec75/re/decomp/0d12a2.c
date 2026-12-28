// tq_actual_model @ 0d12a2  (276 bytes)

/* 10 ms: indicated torque E55C = map 7E2DC(rpm, predicted charge D6DE), no filter of its own, then
   spark/cylinder efficiencies */

void tq_actual_model(void)

{
  undefined2 uVar1;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    v_tq_act_base = lib_map2d_u16_x8y16(0xa2ac,v_rpm32,v_air_charge_pred);
    DAT_00e562 = lib_mul_s16_u16_shr15_sat(v_tq_act_base,v_tq_lam_eff_base);
    DAT_00e560 = lib_mul_s16_u16_shr15_sat(DAT_00e562,v_cyl_eff_default);
    DAT_00e566 = lib_mul_s16_u16_shr15_sat(v_tq_act_base,v_ign_eff_base);
    DAT_00e56a = lib_mul_s16_u16_shr15_sat(DAT_00e566,v_cyl_eff_default);
    if (c_tq_act_eff_sel_a == '\0') {
      DAT_00e572 = DAT_00cfde;
    }
    else {
      DAT_00e572 = v_tq_lam_eff;
    }
    if (c_tq_act_eff_sel_b == '\0') {
      DAT_00e574 = v_cyl_eff_default;
    }
    else {
      DAT_00e574 = v_tq_cyl_eff;
    }
    uVar1 = lib_mul_u16_shr15_sat(DAT_00e574,DAT_00e572);
    uVar1 = lib_mul_u16_shr15_sat(uVar1,0x8000);
    v_tq_act = lib_mul_s16_u16_shr15_sat(DAT_00e566,uVar1);
    v_tq_act_ign = lib_mul_s16_u16_shr15_sat(DAT_00e566,v_tq_lam_eff_base);
    DAT_00e568 = lib_mul_s16_u16_shr15_sat(v_tq_act_base,v_cyl_eff_default);
    DAT_00e56c = lib_mul_s16_u16_shr15_sat(DAT_00e562,v_ign_eff_retlim);
    uVar1 = lib_mul_u16_shr15_sat(v_tq_lam_eff_base,v_cyl_eff_default);
    uVar1 = lib_mul_u16_shr15_sat(uVar1,0x8000);
    v_tq_eff_prod = lib_mul_u16_shr15_sat(v_ign_eff_base,uVar1);
    v_tq_eff_air = lib_mul_u16_shr15_sat(v_ign_eff_air,uVar1);
  }
  return;
}


/* ---- disassembly ----
0d12a2  mov [-r0],r8
0d12a4  jb 0xfd6c.0x1,0x0d12ac
0d12a8  jmpa cc_UC,0x0d13b2
0d12ac  LAB_0d12ac: mov r12,#0xa2ac
0d12b0  movbz r13,0xcada
0d12b4  mov r14,0xd6de
0d12b8  calls 0x0a3c84
0d12bc  mov 0xe55c,r4
0d12c0  mov r12,r4
0d12c2  mov r13,0xcfd6
0d12c6  calls 0x0a4a5a
0d12ca  mov 0xe562,r4
0d12ce  mov r12,r4
0d12d0  mov r13,0xe66e
0d12d4  calls 0x0a4a5a
0d12d8  mov 0xe560,r4
0d12dc  mov r12,0xe55c
0d12e0  mov r13,0xe766
0d12e4  calls 0x0a4a5a
0d12e8  mov 0xe566,r4
0d12ec  mov r12,r4
0d12ee  mov r13,0xe66e
0d12f2  calls 0x0a4a5a
0d12f6  mov 0xe56a,r4
0d12fa  movb RL1,0x4aa
0d12fe  jmpr cc_NE,0x0d130a
0d1300  mov r8,0xcfde
0d1304  mov 0xe572,r8
0d1308  jmpr cc_UC,0x0d1312
0d130a  LAB_0d130a: mov r8,0xcfd8
0d130e  mov 0xe572,r8
0d1312  LAB_0d1312: movb RL1,0x4ab
0d1316  jmpr cc_NE,0x0d1322
0d1318  mov r8,0xe66e
0d131c  mov 0xe574,r8
0d1320  jmpr cc_UC,0x0d132a
0d1322  LAB_0d1322: mov r8,0xe670
0d1326  mov 0xe574,r8
0d132a  LAB_0d132a: mov r12,0xe574
0d132e  mov r13,0xe572
0d1332  calls 0x0a4b7c
0d1336  mov r12,r4
0d1338  mov r13,#0x8000
0d133c  calls 0x0a4b7c
0d1340  mov r13,r4
0d1342  mov r12,0xe566
0d1346  calls 0x0a4a5a
0d134a  mov 0xe55e,r4
0d134e  mov r12,0xe566
0d1352  mov r13,0xcfd6
0d1356  calls 0x0a4a5a
0d135a  mov 0xe564,r4
0d135e  mov r12,0xe55c
0d1362  mov r13,0xe66e
0d1366  calls 0x0a4a5a
0d136a  mov 0xe568,r4
0d136e  mov r12,0xe562
0d1372  mov r13,0xe768
0d1376  calls 0x0a4a5a
0d137a  mov 0xe56c,r4
0d137e  mov r12,0xcfd6
0d1382  mov r13,0xe66e
0d1386  calls 0x0a4b7c
0d138a  mov r12,r4
0d138c  mov r13,#0x8000
0d1390  calls 0x0a4b7c
0d1394  mov r8,r4
0d1396  mov r12,0xe766
0d139a  mov r13,r8
0d139c  calls 0x0a4b7c
0d13a0  mov 0xe56e,r4
0d13a4  mov r12,0xe76a
0d13a8  mov r13,r8
0d13aa  calls 0x0a4b7c
0d13ae  mov 0xe570,r4
0d13b2  LAB_0d13b2: mov r8,[r0+]
0d13b4  rets
*/
