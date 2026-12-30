// ign_dwell_calc @ 0b3802  (350 bytes)

/* 10 ms (0b30dc): base dwell 0xE460 = map2d(0x92D48, Ubatt, rpm), min/max factors 0x92D54/92D5C (or
   crank 0xF22EC/ED, 0x92D7C), final 0xF6C8 & T1 ticks 0xF888/8A/8C */

ushort ign_dwell_calc(void)

{
  int iVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  uint uVar11;
  
  uVar2 = DAT_00e3bf;
  uVar4 = v_rpm_u8;
  uVar6 = lib_map2d_u16_x8y8(0x6d48,uVar2,uVar4);
  v_ign_dwell_base = uVar6;
  uVar7 = v_eng_state_flags;
  if ((uVar7 & 0x200) == 0) {
    bVar3 = DAT_00e3bf;
    if (c_ign_dwell_ubatt_hi < bVar3) {
      uVar7 = v_ign_dwell_base;
    }
    else {
      uVar4 = v_rpm_u8;
      uVar4 = lib_map1d_u8_x8(0x6d5c,uVar4);
      uVar6 = v_ign_dwell_base;
      uVar7 = lib_mul_u16_u8_shr7_sat(uVar6,uVar4);
    }
    uVar4 = v_rpm_u8;
    uVar4 = lib_map1d_u8_x8(0x6d54,uVar4);
    uVar6 = v_ign_dwell_base;
    uVar8 = lib_mul_u16_u8_shr7_sat(uVar6,uVar4);
  }
  else {
    bVar3 = DAT_00e3bf;
    if (c_ign_dwell_ubatt_hi < bVar3) {
      uVar7 = v_ign_dwell_base;
    }
    else {
      uVar6 = v_ign_dwell_base;
      uVar7 = lib_mul_u16_u8_shr7_sat(uVar6,DAT_0f22ec);
    }
    uVar6 = v_ign_dwell_base;
    uVar8 = lib_mul_u16_u8_shr7_sat(uVar6,DAT_0f22ed);
  }
  uVar10 = v_eng_state_flags;
  if ((uVar10 & 0x200) == 0) {
    DAT_00e16a = 0x80;
  }
  else {
    uVar4 = DAT_00e3bf;
    uVar4 = lib_map1d_u8_x8(0x6d7c,uVar4);
    DAT_00e16a = uVar4;
  }
  uVar4 = v_ign_dwell_temp_fac;
  uVar2 = DAT_00e16a;
  cVar5 = lib_mul_u8_shr7_sat(uVar4,uVar2);
  DAT_00e167 = cVar5;
  if (cVar5 == '\0') {
    DAT_00e167 = 1;
  }
  uVar6 = v_ign_dwell_base;
  uVar4 = DAT_00e167;
  uVar6 = lib_mul_u16_u8_shr7_sat(uVar6,uVar4);
  uVar11 = lib_add_u16_s16_sat_u16(uVar6,c_ign_dwell_ofs);
  uVar10 = (ushort)(uVar11 >> 0x10);
  uVar9 = (ushort)uVar11;
  v_ign_dwell_final = uVar9;
  if (uVar9 < 0xaaaa) {
    iVar1 = (uVar11 & 0xffff) * 0xc000;
    uVar10 = uVar9 / 0xaaab;
    v_ign_dwell_ticks = (ushort)iVar1 >> 0xf | (short)((uint)iVar1 >> 0x10) << 1;
  }
  else {
    v_ign_dwell_ticks = 0xffff;
  }
  if (uVar8 < 0xaaaa) {
    uVar10 = uVar8 / 0xaaab;
    DAT_00f88a = (ushort)((uint)uVar8 * 0xc000) >> 0xf | (short)((uint)uVar8 * 0xc000 >> 0x10) << 1;
  }
  else {
    DAT_00f88a = 0xffff;
  }
  if (uVar7 < 0xaaaa) {
    uVar10 = uVar7 / 0xaaab;
    DAT_00f88c = (ushort)((uint)uVar7 * 0xc000) >> 0xf | (short)((uint)uVar7 * 0xc000 >> 0x10) << 1;
  }
  else {
    DAT_00f88c = 0xffff;
  }
  return uVar10;
}


/* ---- disassembly ----
0b3802  mov [-r0],r9
0b3804  mov [-r0],r8
0b3806  mov r12,#0x6d48
0b380a  movbz r13,0xe3bf
0b380e  movbz r14,0xe2c0
0b3812  calls 0x097e3e
0b3816  mov 0xe460,r4
0b381a  jnb 0xfd30.0x9,0x0b384c
0b381e  movb RL4,0xe3bf
0b3822  cmpb RL4,0x1f94
0b3826  jmpr cc_ULE,0x0b382e
0b3828  mov r9,0xe460
0b382c  jmpr cc_UC,0x0b383c
0b382e  LAB_0b382e: mov r12,0xe460
0b3832  movbz r13,0x22ec
0b3836  calls 0x098e08
0b383a  mov r9,r4
0b383c  LAB_0b383c: mov r12,0xe460
0b3840  movbz r13,0x22ed
0b3844  calls 0x098e08
0b3848  mov r8,r4
0b384a  jmpr cc_UC,0x0b388c
0b384c  LAB_0b384c: movb RL4,0xe3bf
0b3850  cmpb RL4,0x1f94
0b3854  jmpr cc_ULE,0x0b385c
0b3856  mov r9,0xe460
0b385a  jmpr cc_UC,0x0b3874
0b385c  LAB_0b385c: mov r12,#0x6d5c
0b3860  movbz r13,0xe2c0
0b3864  calls 0x0979ca
0b3868  movbz r13,RL4
0b386a  mov r12,0xe460
0b386e  calls 0x098e08
0b3872  mov r9,r4
0b3874  LAB_0b3874: mov r12,#0x6d54
0b3878  movbz r13,0xe2c0
0b387c  calls 0x0979ca
0b3880  movbz r13,RL4
0b3882  mov r12,0xe460
0b3886  calls 0x098e08
0b388a  mov r8,r4
0b388c  LAB_0b388c: jnb 0xfd30.0x9,0x0b38a2
0b3890  mov r12,#0x6d7c
0b3894  movbz r13,0xe3bf
0b3898  calls 0x0979ca
0b389c  movb 0xe16a,RL4
0b38a0  jmpr cc_UC,0x0b38aa
0b38a2  LAB_0b38a2: movb RL4,#0x80
0b38a6  movb 0xe16a,RL4
0b38aa  LAB_0b38aa: movbz r12,0xe168
0b38ae  movbz r13,0xe16a
0b38b2  calls 0x098bdc
0b38b6  movb 0xe167,RL4
0b38ba  cmpb RL4,#0x0
0b38bc  jmpr cc_NE,0x0b38c4
0b38be  movb RL5,#0x1
0b38c0  movb 0xe167,RL5
0b38c4  LAB_0b38c4: mov r12,0xe460
0b38c8  movbz r13,0xe167
0b38cc  calls 0x098e08
0b38d0  mov r12,r4
0b38d2  mov r13,0x1f8c
0b38d6  calls 0x0984de
0b38da  mov 0xf6c8,r4
0b38de  cmp r4,#0xaaa9
0b38e2  jmpr cc_UGT,0x0b3902
0b38e4  mov r2,#0xc000
0b38e8  mulu r4,r2
0b38ea  mov r5,0xfe0c
0b38ee  mov r4,0xfe0e
0b38f2  mov r2,r5
0b38f4  shr r4,#0xf
0b38f6  shr r5,#0xf
0b38f8  shl r2,#0x1
0b38fa  or r4,r2
0b38fc  mov 0xf888,r4
0b3900  jmpr cc_UC,0x0b3906
0b3902  LAB_0b3902: mov 0xf888,0xff1e
0b3906  LAB_0b3906: cmp r8,#0xaaa9
0b390a  jmpr cc_UGT,0x0b392c
0b390c  mov r4,r8
0b390e  mov r2,#0xc000
0b3912  mulu r4,r2
0b3914  mov r5,0xfe0c
0b3918  mov r4,0xfe0e
0b391c  mov r2,r5
0b391e  shr r4,#0xf
0b3920  shr r5,#0xf
0b3922  shl r2,#0x1
0b3924  or r4,r2
0b3926  mov 0xf88a,r4
0b392a  jmpr cc_UC,0x0b3930
0b392c  LAB_0b392c: mov 0xf88a,0xff1e
0b3930  LAB_0b3930: cmp r9,#0xaaa9
0b3934  jmpr cc_UGT,0x0b3956
0b3936  mov r4,r9
0b3938  mov r2,#0xc000
0b393c  mulu r4,r2
0b393e  mov r5,0xfe0c
0b3942  mov r4,0xfe0e
0b3946  mov r2,r5
0b3948  shr r4,#0xf
0b394a  shr r5,#0xf
0b394c  shl r2,#0x1
0b394e  or r4,r2
0b3950  mov 0xf88c,r4
0b3954  jmpr cc_UC,0x0b395a
0b3956  LAB_0b3956: mov 0xf88c,0xff1e
0b395a  LAB_0b395a: mov r8,[r0+]
0b395c  mov r9,[r0+]
0b395e  rets
*/
