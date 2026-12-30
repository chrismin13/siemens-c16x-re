// tq_cat_heat_reserve_100ms @ 0d81a6  (318 bytes)

/* WARNING: Removing unreachable block (ram,0x0d828c) */
/* 100 ms (task 0x27 0d29d4) catalyst-heating torque reserve: when 0xFD24.12 active, looks up 8x8
   RPM x torque reserve (93aac part-load 0xFE0E6 / 93ac4 idle 0xFE166) * decay map 93ab8, ramps
   0xD356/0xD358 by 0xF2080/0xF2082 */

void tq_cat_heat_reserve_100ms(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  undefined2 uVar6;
  short sVar7;
  short sVar8;
  
  uVar4 = v_can_cat_flags_fd24;
  if ((uVar4 & 0x1000) == 0) {
    uVar6 = DAT_00d356;
    sVar8 = DAT_00d356;
    if (0 < sVar8) {
      sVar8 = lib_sub_s16_u16_sat_s16(sVar8,DAT_0f2082);
      if (sVar8 < 1) {
        sVar8 = 0;
      }
      DAT_00d356 = sVar8;
    }
    sVar8 = v_tq_cat_heat_res;
    if (0 < sVar8) {
      sVar8 = lib_sub_s16_u16_sat_s16(sVar8,DAT_0f2082);
      if (sVar8 < 1) {
        sVar8 = 0;
      }
      v_tq_cat_heat_res = sVar8;
    }
  }
  else {
    uVar4 = v_eng_state_flags;
    if ((uVar4 & 0x400) == 0) {
      uVar6 = v_eng_run_time_100ms;
      uVar3 = v_ect_at_start;
      bVar5 = lib_map2d_u8_x16y8(0x7ab8,uVar6,uVar3);
      bVar2 = v_cat_heat_fac;
      uVar3 = v_rpm_u8;
      uVar6 = v_tq_damped_ind;
      sVar8 = lib_map2d_u16_x8y16(0x7aac,uVar3,uVar6);
      uVar6 = lib_mul_s16_u16_shr16(sVar8 + -0x8000,(ushort)bVar2 * (ushort)bVar5);
      DAT_00d356 = uVar6;
    }
    else {
      uVar6 = v_eng_run_time_100ms;
      uVar3 = v_ect_at_start;
      bVar5 = lib_map2d_u8_x16y8(0x7ab8,uVar6,uVar3);
      bVar2 = v_cat_heat_fac;
      uVar3 = v_rpm_u8;
      uVar6 = v_tq_damped_ind;
      sVar8 = lib_map2d_u16_x8y16(0x7ac4,uVar3,uVar6);
      uVar6 = lib_mul_s16_u16_shr16(sVar8 + -0x8000,(ushort)bVar2 * (ushort)bVar5);
      DAT_00d356 = uVar6;
    }
    sVar8 = DAT_00d356;
    if (sVar8 < 0x7fff) {
      uVar6 = DAT_00d356;
    }
    else {
      uVar6 = 0x7fff;
    }
    DAT_00d35a = uVar6;
    sVar8 = v_tq_cat_heat_res;
    sVar1 = DAT_00d35a;
    sVar7 = DAT_00d35a;
    if (sVar8 - sVar7 < 0 == SBORROW2(sVar8,sVar1)) {
      uVar6 = DAT_00d35a;
      v_tq_cat_heat_res = uVar6;
    }
    else {
      sVar7 = lib_add_u16_s16_sat_s16(DAT_0f2080,sVar8);
      sVar8 = DAT_00d35a;
      sVar1 = DAT_00d35a;
      if (sVar7 != sVar1 && sVar7 - sVar1 < 0 == SBORROW2(sVar7,sVar8)) {
        sVar7 = DAT_00d35a;
      }
      v_tq_cat_heat_res = sVar7;
    }
  }
  return;
}


/* ---- disassembly ----
0d81a6  mov [-r0],r9
0d81a8  mov [-r0],r8
0d81aa  mov [-r0],r6
0d81ac  jnb 0xfd24.0xc,0x0d8282
0d81b0  jnb 0xfd30.0xa,0x0d81f4
0d81b4  mov r12,#0x7ab8
0d81b8  mov r13,0xc92a
0d81bc  movbz r14,0xe310
0d81c0  calls 0x097f66
0d81c4  movb RL6,RL4
0d81c6  movbz r8,0xe0c1
0d81ca  movbz r4,RL6
0d81cc  mulu r8,r4
0d81ce  mov r8,0xfe0e
0d81d2  mov r12,#0x7ac4
0d81d6  movbz r13,0xe2c0
0d81da  mov r14,0xd3d2
0d81de  calls 0x097b7c
0d81e2  mov r12,r4
0d81e4  add r12,#0x8000
0d81e8  mov r13,r8
0d81ea  calls 0x098cfc
0d81ee  mov 0xd356,r4
0d81f2  jmpr cc_UC,0x0d8232
0d81f4  LAB_0d81f4: mov r12,#0x7ab8
0d81f8  mov r13,0xc92a
0d81fc  movbz r14,0xe310
0d8200  calls 0x097f66
0d8204  movb RL6,RL4
0d8206  movbz r8,0xe0c1
0d820a  movbz r4,RL6
0d820c  mulu r8,r4
0d820e  mov r8,0xfe0e
0d8212  mov r12,#0x7aac
0d8216  movbz r13,0xe2c0
0d821a  mov r14,0xd3d2
0d821e  calls 0x097b7c
0d8222  mov r12,r4
0d8224  add r12,#0x8000
0d8228  mov r13,r8
0d822a  calls 0x098cfc
0d822e  mov 0xd356,r4
0d8232  LAB_0d8232: mov r4,0xd356
0d8236  cmp r4,#0x7fff
0d823a  jmpr cc_SGE,0x0d8244
0d823c  jmpr cc_UC,0x0d823e
0d823e  LAB_0d823e: mov r4,0xd356
0d8242  jmpr cc_UC,0x0d8248
0d8244  LAB_0d8244: mov r4,#0x7fff
0d8248  LAB_0d8248: mov 0xd35a,r4
0d824c  mov r5,0xd358
0d8250  cmp r5,0xd35a
0d8254  jmpr cc_SGE,0x0d8278
0d8256  mov r12,0x2080
0d825a  mov r13,r5
0d825c  calls 0x098570
0d8260  mov r9,r4
0d8262  cmp r9,0xd35a
0d8266  jmpr cc_SLE,0x0d8270
0d8268  jmpr cc_UC,0x0d826a
0d826a  LAB_0d826a: mov r4,0xd35a
0d826e  jmpr cc_UC,0x0d8272
0d8270  LAB_0d8270: mov r4,r9
0d8272  LAB_0d8272: mov 0xd358,r4
0d8276  jmpr cc_UC,0x0d82dc
0d8278  LAB_0d8278: mov r4,0xd35a
0d827c  mov 0xd358,r4
0d8280  jmpr cc_UC,0x0d82dc
0d8282  LAB_0d8282: mov r4,0xd356
0d8286  cmp r4,#0x7fff
0d828a  jmpr cc_SLE,0x0d8294
0d828c  mov r5,#0x7fff
0d8290  mov 0xd356,r5
0d8294  LAB_0d8294: mov r4,0xd356
0d8298  cmp r4,#0x0
0d829a  jmpr cc_SLE,0x0d82b8
0d829c  mov r12,r4
0d829e  mov r13,0x2082
0d82a2  calls 0x09910c
0d82a6  mov r9,r4
0d82a8  cmp r9,#0x0
0d82aa  jmpr cc_SLE,0x0d82b2
0d82ac  jmpr cc_UC,0x0d82ae
0d82ae  LAB_0d82ae: mov r4,r9
0d82b0  jmpr cc_UC,0x0d82b4
0d82b2  LAB_0d82b2: mov r4,#0x0
0d82b4  LAB_0d82b4: mov 0xd356,r4
0d82b8  LAB_0d82b8: mov r4,0xd358
0d82bc  cmp r4,#0x0
0d82be  jmpr cc_SLE,0x0d82dc
0d82c0  mov r12,r4
0d82c2  mov r13,0x2082
0d82c6  calls 0x09910c
0d82ca  mov r9,r4
0d82cc  cmp r9,#0x0
0d82ce  jmpr cc_SLE,0x0d82d6
0d82d0  jmpr cc_UC,0x0d82d2
0d82d2  LAB_0d82d2: mov r4,r9
0d82d4  jmpr cc_UC,0x0d82d8
0d82d6  LAB_0d82d6: mov r4,#0x0
0d82d8  LAB_0d82d8: mov 0xd358,r4
0d82dc  LAB_0d82dc: mov r6,[r0+]
0d82de  mov r8,[r0+]
0d82e0  mov r9,[r0+]
0d82e2  rets
*/
