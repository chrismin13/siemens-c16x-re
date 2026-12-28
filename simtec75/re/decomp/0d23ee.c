// tq_antijerk @ 0d23ee  (874 bytes)

/* E5FA = E5FC x gain(rpm, gear) x factor(torque) x u8 cal gain (0x701AC..0x701AE / 128) when
   FD70.10; reaches the angle only through E508 */

void tq_antijerk(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  uVar4 = 0;
  uVar5 = 0;
  if ((v_eng_flags & 1) == 0) {
    if ((v_tq_flags & 0x800) == 0) {
      DAT_00e606 = lib_add_sat_s16(v_tq_spark_req_lim,v_tq_loss);
      if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        lib_axis_idx_a_u8(0x30e,0x1d,v_gear_copy_b);
      }
      else {
        lib_axis_idx_a_u8(0x317,0x1d,v_gear_copy_a);
      }
      if (v_trans_mode == '\0') {
        uVar4 = lib_split1d_step_u16(0x2da,0x1e);
        uVar5 = lib_split1d_step_u16(0x29a,0x1e);
      }
      else if (v_trans_mode == '\x02') {
        uVar4 = lib_split1d_step_u16(0x2ea,0x1e);
        uVar5 = lib_split1d_step_u16(0x2aa,0x1e);
      }
      else if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
        uVar4 = lib_split1d_step_u16(0x2ca,0x1e);
        uVar5 = lib_split1d_step_u16(0x28a,0x1e);
      }
      DAT_00e608 = lib_muldiv_s16_u16_u16_trunc_sat(DAT_00e60a,uVar4,0x100);
      uVar4 = lib_sub_sat_s16(DAT_00e606,DAT_00e608);
      uVar6 = lib_mul_s16_u16_s32(uVar4,uVar5);
      uVar6 = lib_shr_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),5);
      uVar6 = lib_add_sat_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),DAT_00e600,
                              v_antijerk_model_rpm);
      v_antijerk_model_rpm = (undefined2)((uint)uVar6 >> 0x10);
      DAT_00e600 = (undefined2)uVar6;
      DAT_00e60e = DAT_00e60c;
      DAT_00e60c = DAT_00e604;
      DAT_00e60a = lib_sub_s16_u16_sat_s16(v_antijerk_model_rpm,v_rpm);
      if (c_antijerk_err_max < DAT_00e60a) {
        DAT_00e604 = c_antijerk_err_max;
      }
      else {
        DAT_00e604 = DAT_00e60a;
        if (DAT_00e60a < c_antijerk_err_min) {
          DAT_00e604 = c_antijerk_err_min;
        }
      }
      DAT_00e612 = DAT_00e610;
      DAT_00e610 = v_aj_osc;
      iVar9 = (int)c_antijerk_filt_b0 * (int)DAT_00e604 + (int)c_antijerk_filt_b2 * (int)DAT_00e60e;
      iVar7 = lib_shr_s32((short)iVar9,(short)((uint)iVar9 >> 0x10),0xd);
      iVar8 = lib_shr_s32((short)((int)c_antijerk_filt_b1 * (int)DAT_00e60c),
                          (short)((uint)((int)c_antijerk_filt_b1 * (int)DAT_00e60c) >> 0x10),0xc);
      iVar9 = (int)c_antijerk_filt_a1 * (int)DAT_00e610 + (int)c_antijerk_filt_a2 * (int)DAT_00e612;
      iVar9 = lib_shr_s32((short)iVar9,(short)((uint)iVar9 >> 0x10),0xe);
      iVar9 = (iVar7 + iVar8) - iVar9;
      v_aj_osc = (ushort)iVar9;
      uVar1 = (ushort)((uint)iVar9 >> 0x10);
      if (uVar1 == v_aj_osc < 0x7fff && v_aj_osc == 0x7fff ||
          (short)uVar1 < (short)(ushort)(v_aj_osc < 0x7fff)) {
        if ((short)((uVar1 + 1) - (ushort)(v_aj_osc < 0x8000)) < 0 !=
            (SBORROW2(uVar1,-1) != SBORROW2(uVar1 + 1,(ushort)(v_aj_osc < 0x8000)))) {
          v_aj_osc = 0x8000;
        }
      }
      else {
        v_aj_osc = 0x7fff;
      }
      v_antijerk_osc = lib_sub_sat_s16(DAT_00e604,(short)v_aj_osc >> 6);
      if ((v_tq_flags & 0x400) == 0) {
        v_antijerk_tq = 0;
        return;
      }
      if ((v_start_gear_flags & 0x80) == 0) {
        bVar3 = v_gear_copy_a;
        if (7 < v_gear_copy_a) {
          bVar3 = 7;
        }
      }
      else {
        bVar3 = 0xff;
      }
      if ((v_tps_start_flags & 0x8000) == 0) {
        sVar2 = lib_map2d_u16_x8y8(0xa4e0,v_rpm32,bVar3);
        uVar4 = lib_muldiv_s16_trunc_sat(v_antijerk_osc,sVar2 + -0x8000,0x200);
        sVar2 = lib_map1d_u16_x16(0xa4ec,v_tq_target_ind);
        uVar4 = lib_mul_q14_sat(uVar4,sVar2 + -0x8000);
      }
      else {
        sVar2 = lib_map2d_u16_x8y8(0xa4f4,v_rpm32,bVar3);
        uVar4 = lib_muldiv_s16_trunc_sat(v_antijerk_osc,sVar2 + -0x8000,0x200);
        sVar2 = lib_map1d_u16_x16(0xa500,v_tq_target_ind);
        uVar4 = lib_mul_q14_sat(uVar4,sVar2 + -0x8000);
      }
      if (v_trans_mode == '\0') {
        v_antijerk_tq = lib_mul_s16_u8_shr7_sat(uVar4,c_antijerk_gain_man);
        return;
      }
      if (v_trans_mode == '\x01') {
        v_antijerk_tq = lib_mul_s16_u8_shr7_sat(uVar4,c_antijerk_gain_m13);
        return;
      }
      if (v_trans_mode != '\x02') {
        v_antijerk_tq = uVar4;
        return;
      }
      v_antijerk_tq = lib_mul_s16_u8_shr7_sat(uVar4,c_antijerk_gain_m2);
      return;
    }
    v_antijerk_model_rpm = v_rpm;
    DAT_00e600 = 0;
  }
  DAT_00e612 = 0;
  DAT_00e610 = 0;
  DAT_00e60e = 0;
  DAT_00e60c = 0;
  DAT_00e604 = 0;
  v_aj_osc = 0;
  return;
}


/* ---- disassembly ----
0d23ee  mov [-r0],r9
0d23f0  mov [-r0],r8
0d23f2  mov [-r0],r7
0d23f4  mov [-r0],r6
0d23f6  mov r6,#0x0
0d23f8  mov r8,#0x0
0d23fa  mov r9,#0x0
0d23fc  jnb 0xfdbe.0x0,0x0d2404
0d2400  jmpa cc_UC,0x0d2736
0d2404  LAB_0d2404: jnb 0xfd70.0xb,0x0d240c
0d2408  jmpa cc_UC,0x0d272a
0d240c  LAB_0d240c: mov r12,0xe506
0d2410  mov r13,0xe646
0d2414  calls 0x0a4270
0d2418  mov 0xe606,r4
0d241c  movb RL7,0xcbba
0d2420  cmpb RL7,#0x1
0d2422  jmpr cc_EQ,0x0d2428
0d2424  cmpb RL7,#0x3
0d2426  jmpr cc_NE,0x0d243a
0d2428  LAB_0d2428: mov r12,#0x30e
0d242c  mov r13,#0x1d
0d2430  movbz r14,0xcbc3
0d2434  calls 0x0a33a8
0d2438  jmpr cc_UC,0x0d244a
0d243a  LAB_0d243a: mov r12,#0x317
0d243e  mov r13,#0x1d
0d2442  movbz r14,0xcbc2
0d2446  calls 0x0a33a8
0d244a  LAB_0d244a: movb RL7,0xcbba
0d244e  jmpr cc_EQ,0x0d249e
0d2450  cmpb RL7,#0x2
0d2452  jmpr cc_EQ,0x0d245e
0d2454  cmpb RL7,#0x1
0d2456  jmpr cc_EQ,0x0d247e
0d2458  cmpb RL7,#0x3
0d245a  jmpr cc_EQ,0x0d247e
0d245c  jmpr cc_UC,0x0d24bc
0d245e  LAB_0d245e: mov r12,#0x2ea
0d2462  mov r13,#0x1e
0d2466  calls 0x0a3364
0d246a  mov r6,r4
0d246c  mov r12,#0x2aa
0d2470  mov r13,#0x1e
0d2474  calls 0x0a3364
0d2478  mov r8,r4
0d247a  mov r9,#0x0
0d247c  jmpr cc_UC,0x0d24bc
0d247e  LAB_0d247e: mov r12,#0x2ca
0d2482  mov r13,#0x1e
0d2486  calls 0x0a3364
0d248a  mov r6,r4
0d248c  mov r12,#0x28a
0d2490  mov r13,#0x1e
0d2494  calls 0x0a3364
0d2498  mov r8,r4
0d249a  mov r9,#0x0
0d249c  jmpr cc_UC,0x0d24bc
0d249e  LAB_0d249e: mov r12,#0x2da
0d24a2  mov r13,#0x1e
0d24a6  calls 0x0a3364
0d24aa  mov r6,r4
0d24ac  mov r12,#0x29a
0d24b0  mov r13,#0x1e
0d24b4  calls 0x0a3364
0d24b8  mov r8,r4
0d24ba  mov r9,#0x0
0d24bc  LAB_0d24bc: mov r12,0xe60a
0d24c0  mov r13,r6
0d24c2  mov r14,#0x100
0d24c6  calls 0x0a4a12
0d24ca  mov 0xe608,r4
0d24ce  mov r12,0xe606
0d24d2  mov r13,r4
0d24d4  calls 0x0a4e2a
0d24d8  mov r6,r4
0d24da  mov r12,r6
0d24dc  mov r13,r8
0d24de  calls 0x0a4a96
0d24e2  mov r12,r4
0d24e4  mov r13,r5
0d24e6  mov r14,#0x5
0d24e8  calls 0x0a4cbc
0d24ec  mov r8,r4
0d24ee  mov r9,r5
0d24f0  mov r12,r8
0d24f2  mov r13,r9
0d24f4  mov r14,0xe600
0d24f8  mov r15,0xe602
0d24fc  calls 0x0a4290
0d2500  mov 0xe600,r4
0d2504  mov 0xe602,r5
0d2508  mov r8,0xe60c
0d250c  mov 0xe60e,r8
0d2510  mov r9,0xe604
0d2514  mov 0xe60c,r9
0d2518  mov r12,0xe602
0d251c  mov r13,0xe15a
0d2520  calls 0x0a4e3a
0d2524  mov 0xe60a,r4
0d2528  cmp r4,0x93c
0d252c  jmpr cc_SLE,0x0d2538
0d252e  mov r8,0x93c
0d2532  mov 0xe604,r8
0d2536  jmpr cc_UC,0x0d2554
0d2538  LAB_0d2538: mov r8,0xe60a
0d253c  cmp r8,0x93e
0d2540  jmpr cc_SGE,0x0d254c
0d2542  mov r9,0x93e
0d2546  mov 0xe604,r9
0d254a  jmpr cc_UC,0x0d2554
0d254c  LAB_0d254c: mov r8,0xe60a
0d2550  mov 0xe604,r8
0d2554  LAB_0d2554: mov r8,0xe610
0d2558  mov 0xe612,r8
0d255c  mov r9,0xe5fe
0d2560  mov 0xe610,r9
0d2564  mov r8,0x8fe
0d2568  mov r6,0xe604
0d256c  mul r8,r6
0d256e  mov r9,0xfe0c
0d2572  mov r8,0xfe0e
0d2576  mov r7,0x902
0d257a  mov r13,0xe60e
0d257e  mul r7,r13
0d2580  mov r12,0xfe0c
0d2584  mov r7,0xfe0e
0d2588  add r8,r7
0d258a  addc r9,r12
0d258c  mov r12,r8
0d258e  mov r13,r9
0d2590  mov r14,#0xd
0d2592  calls 0x0a4cbc
0d2596  mov r8,r4
0d2598  mov r9,r5
0d259a  mov r6,0x900
0d259e  mov r12,0xe60c
0d25a2  mul r6,r12
0d25a4  mov r7,0xfe0c
0d25a8  mov r6,0xfe0e
0d25ac  mov r12,r6
0d25ae  mov r13,r7
0d25b0  mov r14,#0xc
0d25b2  calls 0x0a4cbc
0d25b6  mov r6,r4
0d25b8  mov r7,r5
0d25ba  add r8,r6
0d25bc  addc r9,r7
0d25be  mov r6,0x904
0d25c2  mov r12,0xe610
0d25c6  mul r6,r12
0d25c8  mov r7,0xfe0c
0d25cc  mov r6,0xfe0e
0d25d0  mov r13,0x906
0d25d4  mov r15,0xe612
0d25d8  mul r13,r15
0d25da  mov r14,0xfe0c
0d25de  mov r13,0xfe0e
0d25e2  add r6,r13
0d25e4  addc r7,r14
0d25e6  mov r12,r6
0d25e8  mov r13,r7
0d25ea  mov r14,#0xe
0d25ec  calls 0x0a4cbc
0d25f0  mov r6,r4
0d25f2  mov r7,r5
0d25f4  sub r8,r6
0d25f6  subc r9,r7
0d25f8  mov r6,r8
0d25fa  mov r7,r9
0d25fc  sub r6,#0x7fff
0d2600  subc r7,#0x0
0d2602  jmpr cc_SLE,0x0d260e
0d2604  mov r8,#0x7fff
0d2608  mov 0xe5fe,r8
0d260c  jmpr cc_UC,0x0d262a
0d260e  LAB_0d260e: mov r6,r8
0d2610  mov r7,r9
0d2612  sub r6,#0x8000
0d2616  subc r7,#0xffff
0d261a  jmpr cc_SGE,0x0d2626
0d261c  mov r8,#0x8000
0d2620  mov 0xe5fe,r8
0d2624  jmpr cc_UC,0x0d262a
0d2626  LAB_0d2626: mov 0xe5fe,r8
0d262a  LAB_0d262a: mov r12,0xe604
0d262e  mov r13,0xe5fe
0d2632  ashr r13,#0x6
0d2634  calls 0x0a4e2a
0d2638  mov 0xe5fc,r4
0d263c  jb 0xfd70.0xa,0x0d2644
0d2640  jmpa cc_UC,0x0d2724
0d2644  LAB_0d2644: jnb 0xfdc4.0x7,0x0d264e
0d2648  movb RL6,#0xff
0d264c  jmpr cc_UC,0x0d2660
0d264e  LAB_0d264e: movbz r8,0xcbc2
0d2652  cmp r8,#0x7
0d2654  jmpr cc_SLE,0x0d265a
0d2656  movb RL7,#0x7
0d2658  jmpr cc_UC,0x0d265e
0d265a  LAB_0d265a: movb RL7,0xcbc2
0d265e  LAB_0d265e: movb RL6,RL7
0d2660  LAB_0d2660: jnb 0xfd6a.0xf,0x0d26a2
0d2664  mov r12,#0xa4f4
0d2668  movbz r13,0xcada
0d266c  movbz r14,RL6
0d266e  calls 0x0a3b5c
0d2672  mov r13,r4
0d2674  add r13,#0x8000
0d2678  mov r12,0xe5fc
0d267c  mov r14,#0x200
0d2680  calls 0x0a48dc
0d2684  mov r6,r4
0d2686  mov r12,#0xa500
0d268a  mov r13,0xe592
0d268e  calls 0x0a363a
0d2692  mov r13,r4
0d2694  add r13,#0x8000
0d2698  mov r12,r6
0d269a  calls 0x0a492e
0d269e  mov r6,r4
0d26a0  jmpr cc_UC,0x0d26de
0d26a2  LAB_0d26a2: mov r12,#0xa4e0
0d26a6  movbz r13,0xcada
0d26aa  movbz r14,RL6
0d26ac  calls 0x0a3b5c
0d26b0  mov r13,r4
0d26b2  add r13,#0x8000
0d26b6  mov r12,0xe5fc
0d26ba  mov r14,#0x200
0d26be  calls 0x0a48dc
0d26c2  mov r6,r4
0d26c4  mov r12,#0xa4ec
0d26c8  mov r13,0xe592
0d26cc  calls 0x0a363a
0d26d0  mov r13,r4
0d26d2  add r13,#0x8000
0d26d6  mov r12,r6
0d26d8  calls 0x0a492e
0d26dc  mov r6,r4
0d26de  LAB_0d26de: movb RL7,0xcbba
0d26e2  jmpr cc_EQ,0x0d26ee
0d26e4  cmpb RL7,#0x1
0d26e6  jmpr cc_EQ,0x0d26fe
0d26e8  cmpb RL7,#0x2
0d26ea  jmpr cc_EQ,0x0d270e
0d26ec  jmpr cc_UC,0x0d271e
0d26ee  LAB_0d26ee: mov r12,r6
0d26f0  movbz r13,0x1ad
0d26f4  calls 0x0a4996
0d26f8  mov 0xe5fa,r4
0d26fc  jmpr cc_UC,0x0d274e
0d26fe  LAB_0d26fe: mov r12,r6
0d2700  movbz r13,0x1ac
0d2704  calls 0x0a4996
0d2708  mov 0xe5fa,r4
0d270c  jmpr cc_UC,0x0d274e
0d270e  LAB_0d270e: mov r12,r6
0d2710  movbz r13,0x1ae
0d2714  calls 0x0a4996
0d2718  mov 0xe5fa,r4
0d271c  jmpr cc_UC,0x0d274e
0d271e  LAB_0d271e: mov 0xe5fa,r6
0d2722  jmpr cc_UC,0x0d274e
0d2724  LAB_0d2724: mov 0xe5fa,0xff1c
0d2728  jmpr cc_UC,0x0d274e
0d272a  LAB_0d272a: mov r8,0xe15a
0d272e  mov 0xe602,r8
0d2732  mov 0xe600,0xff1c
0d2736  LAB_0d2736: mov 0xe60e,0xff1c
0d273a  mov 0xe60c,0xff1c
0d273e  mov 0xe604,0xff1c
0d2742  mov 0xe612,0xff1c
0d2746  mov 0xe610,0xff1c
0d274a  mov 0xe5fe,0xff1c
0d274e  LAB_0d274e: mov r6,[r0+]
0d2750  mov r7,[r0+]
0d2752  mov r8,[r0+]
0d2754  mov r9,[r0+]
0d2756  rets
*/
