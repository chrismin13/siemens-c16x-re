// ign_tq_to_eff @ 0b35a4  (214 bytes)

/* 10 ms (0b30dc): required spark eff 0xE45E/0xCB16 = (0xD3E4>>1)/(0xD3BC*0xD386*0xD01E), latch
   0xFD3A.6/.5, inverse eff 0x92D28 -> cap 0xE164 (homolog S75 0bac98) */

void ign_tq_to_eff(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar3 = v_tq_cyl_cut_act_eff;
  uVar4 = DAT_00d01e;
  uVar3 = lib_mul_u16_shr15_sat(uVar3,uVar4);
  uVar4 = v_tq_act_ind;
  uVar4 = lib_mul_u16_shr15_sat(uVar4,uVar3);
  uVar5 = v_tq_spark_req;
  uVar5 = lib_div_shl16_rnd_sat(uVar5 >> 1,uVar4);
  v_ign_eff_req_raw = uVar5;
  if (uVar5 < 0x8000) {
    uVar4 = v_ign_eff_req_raw;
  }
  else {
    uVar4 = 0x8000;
  }
  v_ign_eff_req = uVar4;
  uVar5 = DAT_00fd7e;
  uVar7 = c_ign_eff_margin_aj;
  if ((uVar5 & 0x400) == 0) {
    uVar7 = c_ign_eff_margin;
  }
  uVar5 = v_idle_flags;
  if ((uVar5 & 0x4000) == 0) {
    uVar5 = c_ign_eff_margin;
    if (uVar7 <= c_ign_eff_margin) {
      uVar5 = uVar7;
    }
  }
  else {
    uVar5 = c_ign_eff_margin_idle;
    if (uVar7 <= c_ign_eff_margin_idle) {
      uVar5 = uVar7;
    }
  }
  uVar4 = v_ign_eff_base;
  uVar6 = lib_sub_sat_u16(uVar4,uVar5);
  uVar5 = v_ign_eff_req;
  uVar7 = v_ign_eff_req;
  if (uVar6 == uVar7 || uVar6 < uVar5) {
    uVar7 = v_ign_eff_req;
    uVar5 = v_ign_eff_base;
    if (uVar5 <= uVar7) {
      uVar5 = v_ign_flags_b;
      v_ign_flags_b = uVar5 & 0xffbf;
    }
  }
  else {
    uVar5 = v_ign_flags_b;
    v_ign_flags_b = uVar5 | 0x40;
  }
  if (((c_ign_tq_cap_dis == '\0') && (uVar5 = v_tq_flags_b, (uVar5 & 0x100) != 0)) &&
     (uVar5 = v_ign_flags_b, (uVar5 & 0x40) != 0)) {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  uVar4 = v_ign_flags_b;
  uVar7 = PSW;
  uVar5 = v_ign_flags_b;
  v_ign_flags_b = uVar5 & 0xffdf | ((uVar7 & 0x40) >> 6) << 5;
  uVar5 = v_ign_flags_b;
  if ((uVar5 & 0x20) == 0) {
    v_ign_tq_angle_cap = 0xff;
  }
  else {
    uVar4 = v_ign_eff_req;
    uVar1 = lib_map1d_u8_x16(0x6d28,uVar4);
    v_ign_tq_retard = uVar1;
    uVar2 = v_ign_opt_sum;
    uVar2 = lib_sub_sat_u8(uVar2,uVar1);
    v_ign_tq_angle_cap = uVar2;
  }
  return;
}


/* ---- disassembly ----
0b35a4  mov [-r0],r9
0b35a6  mov r12,0xd386
0b35aa  mov r13,0xd01e
0b35ae  calls 0x098c60
0b35b2  mov r13,r4
0b35b4  mov r12,0xd3bc
0b35b8  calls 0x098c60
0b35bc  mov r9,r4
0b35be  mov r12,0xd3e4
0b35c2  shr r12,#0x1
0b35c4  mov r13,r9
0b35c6  calls 0x098770
0b35ca  mov 0xe45e,r4
0b35ce  cmp r4,#0x8000
0b35d2  jmpr cc_NC,0x0b35dc
0b35d4  jmpr cc_UC,0x0b35d6
0b35d6  LAB_0b35d6: mov r4,0xe45e
0b35da  jmpr cc_UC,0x0b35e0
0b35dc  LAB_0b35dc: mov r4,#0x8000
0b35e0  LAB_0b35e0: mov 0xcb16,r4
0b35e4  jnb 0xfd7e.0xa,0x0b35ee
0b35e8  mov r9,0x19ac
0b35ec  jmpr cc_UC,0x0b35f2
0b35ee  LAB_0b35ee: mov r9,0x19aa
0b35f2  LAB_0b35f2: jnb 0xfd3c.0xe,0x0b3602
0b35f6  cmp r9,0x19ae
0b35fa  jmpr cc_ULE,0x0b360c
0b35fc  mov r9,0x19ae
0b3600  jmpr cc_UC,0x0b360c
0b3602  LAB_0b3602: cmp r9,0x19aa
0b3606  jmpr cc_ULE,0x0b360c
0b3608  mov r9,0x19aa
0b360c  LAB_0b360c: mov r12,0xcb0e
0b3610  mov r13,r9
0b3612  calls 0x09909e
0b3616  mov r9,r4
0b3618  cmp r9,0xcb16
0b361c  jmpr cc_ULE,0x0b3622
0b361e  bset 0xfd3a.0x6
0b3620  jmpr cc_UC,0x0b362e
0b3622  LAB_0b3622: mov r4,0xcb16
0b3626  cmp r4,0xcb0e
0b362a  jmpr cc_C,0x0b362e
0b362c  bclr 0xfd3a.0x6
0b362e  LAB_0b362e: movb RL4,0x22c7
0b3632  cmpb RL4,#0x0
0b3634  jmpr cc_EQ,0x0b3638
0b3636  jmpr cc_UC,0x0b3648
0b3638  LAB_0b3638: jb 0xfd82.0x8,0x0b363e
0b363c  jmpr cc_UC,0x0b3648
0b363e  LAB_0b363e: jnb 0xfd3a.0x6,0x0b3648
0b3642  jmpr cc_UC,0x0b3644
0b3644  LAB_0b3644: bset 0xff10.0x6
0b3646  jmpr cc_UC,0x0b364a
0b3648  LAB_0b3648: bclr 0xff10.0x6
0b364a  LAB_0b364a: bmov 0xfd3a.0x5,0xff10.0x6
0b364e  jnb 0xfd3a.0x5,0x0b3672
0b3652  mov r12,#0x6d28
0b3656  mov r13,0xcb16
0b365a  calls 0x098116
0b365e  movb 0xe165,RL4
0b3662  movbz r12,0xe174
0b3666  movbz r13,RL4
0b3668  calls 0x099064
0b366c  movb 0xe164,RL4
0b3670  jmpr cc_UC,0x0b3676
0b3672  LAB_0b3672: movb 0xe164,0xff1e
0b3676  LAB_0b3676: mov r9,[r0+]
0b3678  rets
*/
