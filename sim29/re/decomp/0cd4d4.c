// idle_target_maps_100ms @ 0cd4d4  (252 bytes)

/* Task 0x51 (100 ms Q3): updates alt offset 0xD1CE (0x9360C), Ubatt offset 0xD1D0 (0x93604), decays
   0xF6D4, and every 1 s refreshes 0xE2CB (0x935EC) and 6 split 2D idle-target maps
   (0xFBCD0..0xFC7DC) */

void idle_target_maps_100ms(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  short sVar4;
  ushort uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  
  bVar1 = v_rpm_u8;
  if (bVar1 < 0x5e) {
    uVar6 = v_ect;
    uVar7 = v_eng_run_time_100ms;
    uVar7 = lib_map2d_u16_x8y16(0x760c,uVar6,uVar7);
    DAT_00d1ce = uVar7;
    uVar7 = DAT_00e412;
    uVar7 = lib_map1d_u16_x16(0x7604,uVar7);
    DAT_00d1d0 = uVar7;
  }
  uVar5 = v_tq_flags_a;
  if (((uVar5 & 0x4000) == 0) && (sVar4 = DAT_00f6d4, sVar4 != 0)) {
    uVar7 = lib_sub_sat_u16(sVar4,DAT_0f1d14);
    DAT_00f6d4 = uVar7;
  }
  bVar1 = DAT_00e2c9;
  if (8 < bVar1) {
    uVar3 = v_ect;
    uVar6 = v_amb_temp;
    uVar6 = lib_map2d_u8_x8y8(0x75ec,uVar3,uVar6);
    v_idle_rpm_base_u8 = uVar6;
    bVar1 = v_rpm_u8;
    if (bVar1 < 0x5e) {
      uVar6 = v_ect;
      lib_axis_set_a_u8(0x159b,0x3d,uVar6);
      uVar6 = v_amb_temp;
      lib_axis_set_b_u8(0x1545,0x3d,uVar6);
      uVar7 = lib_split2d_u16(0x3cd0,0x3e);
      v_idle_tgt_stat_noac = uVar7;
      uVar7 = lib_split2d_u16((short)&DAT_0f1f4a,0x3d);
      v_idle_tgt_stat_ac = uVar7;
      uVar7 = lib_split2d_u16(0x7dc,0x3f);
      v_idle_tgt_mov_noac = uVar7;
      uVar7 = lib_split2d_u16(0x794,0x3f);
      v_idle_tgt_mov_ac = uVar7;
      uVar7 = lib_split2d_u16(0x3d6c,0x3e);
      v_idle_tgt_psp_mov = uVar7;
      uVar7 = lib_split2d_u16(0x3d24,0x3e);
      v_idle_tgt_psp_stat = uVar7;
    }
    DAT_00e2c9 = 0;
    return;
  }
  cVar2 = DAT_00e2c9;
  DAT_00e2c9 = cVar2 + '\x01';
  return;
}


/* ---- disassembly ----
0cd4d4  movb RL4,0xe2c0
0cd4d8  cmpb RL4,#0x5e
0cd4dc  jmpr cc_NC,0x0cd502
0cd4de  mov r12,#0x760c
0cd4e2  movbz r13,0xe30e
0cd4e6  mov r14,0xc92a
0cd4ea  calls 0x097b7c
0cd4ee  mov 0xd1ce,r4
0cd4f2  mov r12,#0x7604
0cd4f6  mov r13,0xe412
0cd4fa  calls 0x097dbc
0cd4fe  mov 0xd1d0,r4
0cd502  LAB_0cd502: jb 0xfd80.0xe,0x0cd51c
0cd506  mov r4,0xf6d4
0cd50a  cmp r4,#0x0
0cd50c  jmpr cc_ULE,0x0cd51c
0cd50e  mov r12,r4
0cd510  mov r13,0x1d14
0cd514  calls 0x09909e
0cd518  mov 0xf6d4,r4
0cd51c  LAB_0cd51c: movb RL4,0xe2c9
0cd520  cmpb RL4,#0x9
0cd524  jmpr cc_C,0x0cd5ca
0cd526  mov r12,#0x75ec
0cd52a  movbz r13,0xe30e
0cd52e  movbz r14,0xe02f
0cd532  calls 0x0978a6
0cd536  movb 0xe2cb,RL4
0cd53a  movb RL5,0xe2c0
0cd53e  cmpb RL5,#0x5e
0cd542  jmpr cc_NC,0x0cd5c4
0cd544  mov r12,#0x159b
0cd548  mov r13,#0x3d
0cd54c  movbz r14,0xe30e
0cd550  calls 0x0973ea
0cd554  mov r12,#0x1545
0cd558  mov r13,#0x3d
0cd55c  movbz r14,0xe02f
0cd560  calls 0x09738c
0cd564  mov r12,#0x3cd0
0cd568  mov r13,#0x3e
0cd56c  calls 0x0974f2
0cd570  mov 0xd1c2,r4
0cd574  mov r12,#0x1f4a
0cd578  mov r13,#0x3d
0cd57c  calls 0x0974f2
0cd580  mov 0xd1c4,r4
0cd584  mov r12,#0x7dc
0cd588  mov r13,#0x3f
0cd58c  calls 0x0974f2
0cd590  mov 0xd1c6,r4
0cd594  mov r12,#0x794
0cd598  mov r13,#0x3f
0cd59c  calls 0x0974f2
0cd5a0  mov 0xd1c8,r4
0cd5a4  mov r12,#0x3d6c
0cd5a8  mov r13,#0x3e
0cd5ac  calls 0x0974f2
0cd5b0  mov 0xd1cc,r4
0cd5b4  mov r12,#0x3d24
0cd5b8  mov r13,#0x3e
0cd5bc  calls 0x0974f2
0cd5c0  mov 0xd1ca,r4
0cd5c4  LAB_0cd5c4: movb 0xe2c9,0xff1c
0cd5c8  rets
0cd5ca  LAB_0cd5ca: subb 0xe2c9,0xff1e
0cd5ce  rets
*/
