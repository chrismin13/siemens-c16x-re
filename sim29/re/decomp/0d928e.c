// tq_demand_target_task @ 0d928e  (230 bytes)

/* 10 ms (task 0x12): schedules 0d911e (20/40 ms), 0d90a8 (40 ms), 0d8ff2 (10 ms); max-selects
   cruise 0xE4A8 & pedal 0xD392 -> 0xD3BA; computes net target 0xD3B2, ind target 0xD3B8, neutral
   floor 0xD3B4 */

void tq_demand_target_task(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  bool bVar7;
  
  uVar4 = v_tq_flags_b;
  uVar2 = v_tq_flags_b;
  v_tq_flags_b = uVar2 & 0xffbf | ((uVar4 & 0x40) >> 6 ^ 1) << 6;
  uVar4 = v_tq_flags_b;
  if ((uVar4 & 0x40) != 0) {
    tq_antistall_floor();
    uVar4 = v_tq_flags_b;
    uVar2 = v_tq_flags_b;
    v_tq_flags_b = uVar2 & 0xffdf | ((uVar4 & 0x20) >> 5 ^ 1) << 5;
    uVar4 = v_tq_flags_b;
    if ((uVar4 & 0x20) != 0) {
      tq_max_calc();
    }
  }
  tq_pedal_demand();
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x400) == 0) && (uVar4 = v_tq_flags_b, (uVar4 & 2) != 0)) {
    uVar4 = v_tq_flags_b;
    if ((uVar4 & 0x40) == 0) {
      bVar7 = false;
    }
    else {
      bVar7 = true;
    }
  }
  else {
    bVar7 = true;
  }
  if (bVar7) {
    uVar4 = v_tq_ped_demand;
    uVar2 = v_cru_tq_out;
    uVar3 = v_cru_tq_out;
    if (uVar4 == uVar3 || uVar4 < uVar2) {
      uVar4 = v_cru_tq_out;
    }
    else {
      uVar4 = v_tq_ped_demand;
    }
    v_tq_demand_raw = uVar4;
    if (uVar4 < 0x8000) {
      v_tq_demand_lim = uVar4;
    }
    else {
      v_tq_demand_lim = 0x8000;
    }
    uVar3 = v_cru_tq_out;
    uVar4 = v_tq_ped_demand;
    uVar2 = v_tq_ped_demand;
    if (uVar3 == uVar2 || uVar3 < uVar4) {
      uVar4 = v_tq_flags_b;
      v_tq_flags_b = uVar4 & 0xffef;
    }
    else {
      uVar4 = v_tq_flags_b;
      v_tq_flags_b = uVar4 | 0x10;
    }
    uVar1 = v_tq_max;
    uVar5 = v_tq_min;
    uVar5 = lib_sub_sat_s16(uVar1,uVar5);
    uVar1 = v_tq_demand_lim;
    uVar5 = lib_mul_s16_u16_shr15_sat(uVar5,uVar1);
    uVar1 = v_tq_min;
    uVar5 = lib_add_sat_s16(uVar5,uVar1);
    v_tq_target_net = uVar5;
    uVar1 = v_tq_loss;
    sVar6 = lib_sub_sat_s16(uVar5,uVar1);
    if (sVar6 < 0) {
      v_tq_target_ind = 0;
    }
    else {
      v_tq_target_ind = sVar6;
    }
    uVar4 = v_baro_hist_flags;
    if ((uVar4 & 0x1000) == 0) {
      uVar5 = v_tq_min;
      uVar1 = v_tq_loss;
      sVar6 = lib_sub_sat_s16(uVar5,uVar1);
      if (sVar6 < 0) {
        v_tq_neutral_floor = 0;
      }
      else {
        v_tq_neutral_floor = sVar6;
      }
    }
    else {
      v_tq_neutral_floor = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0d928e  mov [-r0],r9
0d9290  mov [-r0],r8
0d9292  mov [-r0],r7
0d9294  bxor 0xfd82.0x6,0xfd1e.0x0
0d9298  jnb 0xfd82.0x6,0x0d92ac
0d929c  calls 0x0d911e
0d92a0  bxor 0xfd82.0x5,0xfd1e.0x0
0d92a4  jnb 0xfd82.0x5,0x0d92ac
0d92a8  calls 0x0d90a8
0d92ac  LAB_0d92ac: calls 0x0d8ff2
0d92b0  jb 0xfd30.0xa,0x0d92b8
0d92b4  jb 0xfd82.0x1,0x0d92bc
0d92b8  LAB_0d92b8: bset r9.0x0
0d92ba  jmpr cc_UC,0x0d92c6
0d92bc  LAB_0d92bc: jnb 0xfd82.0x6,0x0d92c4
0d92c0  bset r9.0x0
0d92c2  jmpr cc_UC,0x0d92c6
0d92c4  LAB_0d92c4: bclr r9.0x0
0d92c6  LAB_0d92c6: jnb r9.0x0,0x0d936c
0d92ca  mov r4,0xd392
0d92ce  cmp r4,0xe4a8
0d92d2  jmpr cc_ULE,0x0d92dc
0d92d4  jmpr cc_UC,0x0d92d6
0d92d6  LAB_0d92d6: mov r4,0xd392
0d92da  jmpr cc_UC,0x0d92e0
0d92dc  LAB_0d92dc: mov r4,0xe4a8
0d92e0  LAB_0d92e0: mov 0xd3b6,r4
0d92e4  cmp r4,#0x8000
0d92e8  jmpr cc_NC,0x0d92f0
0d92ea  mov 0xd3ba,r4
0d92ee  jmpr cc_UC,0x0d92f8
0d92f0  LAB_0d92f0: mov r4,#0x8000
0d92f4  mov 0xd3ba,r4
0d92f8  LAB_0d92f8: mov r4,0xe4a8
0d92fc  cmp r4,0xd392
0d9300  jmpr cc_ULE,0x0d9306
0d9302  bset 0xfd82.0x4
0d9304  jmpr cc_UC,0x0d9308
0d9306  LAB_0d9306: bclr 0xfd82.0x4
0d9308  LAB_0d9308: mov r12,0xd398
0d930c  mov r13,0xd3a2
0d9310  calls 0x09904a
0d9314  mov r12,r4
0d9316  mov r13,0xd3ba
0d931a  calls 0x098ba0
0d931e  mov r12,r4
0d9320  mov r13,0xd3a2
0d9324  calls 0x0984b2
0d9328  mov 0xd3b2,r4
0d932c  mov r12,r4
0d932e  mov r13,0xd376
0d9332  calls 0x09904a
0d9336  mov r8,r4
0d9338  cmp r8,#0x0
0d933a  jmpr cc_SLT,0x0d9342
0d933c  mov 0xd3b8,r8
0d9340  jmpr cc_UC,0x0d9346
0d9342  LAB_0d9342: mov 0xd3b8,0xff1c
0d9346  LAB_0d9346: jb 0xfd1c.0xc,0x0d9362
0d934a  mov r12,0xd3a2
0d934e  mov r13,0xd376
0d9352  calls 0x09904a
0d9356  mov r7,r4
0d9358  cmp r7,#0x0
0d935a  jmpr cc_SGE,0x0d9368
0d935c  mov 0xd3b4,0xff1c
0d9360  jmpr cc_UC,0x0d936c
0d9362  LAB_0d9362: mov 0xd3b4,0xff1c
0d9366  jmpr cc_UC,0x0d936c
0d9368  LAB_0d9368: mov 0xd3b4,r7
0d936c  LAB_0d936c: mov r7,[r0+]
0d936e  mov r8,[r0+]
0d9370  mov r9,[r0+]
0d9372  rets
*/
