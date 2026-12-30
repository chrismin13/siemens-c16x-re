// ign_coil_temp_1s @ 0b3730  (210 bytes)

/* 1 s Q2 task 0x3D: coil temperature model (90% ECT + 10% IAT + oil - VSS) -> 0xE169 (0..200,
   degC+40) and dwell factor 0xE168 = map(0x92D70, Ubatt, 0xE169) */

void ign_coil_temp_1s(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  
  uVar4 = v_ect;
  bVar2 = lib_mul_u16_shrn_sat(uVar4,0x180,9);
  uVar4 = v_iat;
  bVar3 = lib_mul_u16_shrn_sat(uVar4,0x180,9);
  uVar5 = lib_mul_s16_u8_shr7_sat(bVar3 - 0x30,DAT_0f22e3);
  uVar6 = lib_mul_s16_u8_shr7_sat(bVar2 - 0x30,c_ign_coil_temp_w_ect);
  uVar5 = lib_add_sat_s16(uVar6,uVar5);
  bVar2 = DAT_00e2d4;
  uVar6 = lib_mul_s16_u8_shr7_sat(bVar2 - 0x28,DAT_0f22e4);
  uVar5 = lib_add_sat_s16(uVar5,uVar6);
  uVar4 = v_vss_kmh;
  uVar6 = lib_mul_u16_u8_shr7_sat(uVar4,DAT_0f22e5);
  sVar7 = lib_sub_s16_u16_sat_s16(uVar5,uVar6);
  sVar7 = sVar7 + 0x28;
  if (sVar7 < 0x100) {
    if (sVar7 < 0) {
      bVar2 = 0;
    }
    else {
      bVar2 = (byte)sVar7;
    }
  }
  else {
    bVar2 = 0xff;
  }
  if (bVar2 < 0xc9) {
    v_ign_coil_temp = bVar2;
  }
  else {
    v_ign_coil_temp = 200;
  }
  uVar1 = DAT_00e3bf;
  uVar4 = v_ign_coil_temp;
  uVar4 = lib_map2d_u8_x8y8(0x6d70,uVar1,uVar4);
  v_ign_dwell_temp_fac = uVar4;
  return;
}


/* ---- disassembly ----
0b3730  mov [-r0],r9
0b3732  mov [-r0],r7
0b3734  mov [-r0],r6
0b3736  movbz r12,0xe30e
0b373a  mov r13,#0x180
0b373e  mov r14,#0x9
0b3740  calls 0x098cda
0b3744  movb RL7,RL4
0b3746  movbz r12,0xe311
0b374a  mov r13,#0x180
0b374e  mov r14,#0x9
0b3750  calls 0x098cda
0b3754  movb RL6,RL4
0b3756  movbz r12,RL6
0b3758  sub r12,#0x30
0b375c  movbz r13,0x22e3
0b3760  calls 0x098ab8
0b3764  mov [-r0],r4
0b3766  movbz r12,RL7
0b3768  sub r12,#0x30
0b376c  movbz r13,0x22e2
0b3770  calls 0x098ab8
0b3774  mov r12,r4
0b3776  mov r13,[r0+]
0b3778  calls 0x0984b2
0b377c  mov r9,r4
0b377e  movbz r12,0xe2d4
0b3782  sub r12,#0x28
0b3786  movbz r13,0x22e4
0b378a  calls 0x098ab8
0b378e  mov r13,r4
0b3790  mov r12,r9
0b3792  calls 0x0984b2
0b3796  mov r9,r4
0b3798  movbz r12,0xe39e
0b379c  movbz r13,0x22e5
0b37a0  calls 0x098e08
0b37a4  mov r13,r4
0b37a6  mov r12,r9
0b37a8  calls 0x09910c
0b37ac  mov r9,r4
0b37ae  mov r1,#0x28
0b37b2  add r1,r9
0b37b4  cmp r1,#0xff
0b37b8  jmpr cc_SLE,0x0b37c2
0b37ba  jmpr cc_UC,0x0b37bc
0b37bc  LAB_0b37bc: mov r4,#0xff
0b37c0  jmpr cc_UC,0x0b37ce
0b37c2  LAB_0b37c2: cmp r1,#0x0
0b37c4  jmpr cc_SGE,0x0b37cc
0b37c6  jmpr cc_UC,0x0b37c8
0b37c8  LAB_0b37c8: mov r4,#0x0
0b37ca  jmpr cc_UC,0x0b37ce
0b37cc  LAB_0b37cc: mov r4,r1
0b37ce  LAB_0b37ce: movb RL7,RL4
0b37d0  movbz r4,RL7
0b37d2  cmp r4,#0xc8
0b37d6  jmpr cc_SLE,0x0b37e2
0b37d8  movb RL4,#0xc8
0b37dc  movb 0xe169,RL4
0b37e0  jmpr cc_UC,0x0b37e6
0b37e2  LAB_0b37e2: movb 0xe169,RL7
0b37e6  LAB_0b37e6: mov r12,#0x6d70
0b37ea  movbz r13,0xe3bf
0b37ee  movbz r14,0xe169
0b37f2  calls 0x0978a6
0b37f6  movb 0xe168,RL4
0b37fa  mov r6,[r0+]
0b37fc  mov r7,[r0+]
0b37fe  mov r9,[r0+]
0b3800  rets
*/
