// sens_ect_model_step @ 0d33e6  (296 bytes)

/* Substitute ECT thermal model step (called by 0d37de; param_1=1 warmup PT1 via maps 938a6/938b2
   clamp 0xF1F6E, param_1=0 overrun cooldown toward start ECT 0xE310): writes complement-paired
   warm-RAM 0xE7C4/0xE7C5 */

void sens_ect_model_step(undefined2 param_1)

{
  bool bVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  short sVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 uVar7;
  byte bVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  ushort uVar11;
  ushort uVar12;
  short sVar13;
  ushort uVar14;
  int iVar15;
  
  if ((char)param_1 == '\0') {
    bVar8 = v_ect_model_nvm;
    bVar6 = v_ect_at_start;
    if (bVar6 <= bVar8) {
      uVar2 = DAT_00d28c;
      bVar6 = v_ect_at_start;
      uVar11 = lib_sub_sat_u16(uVar2,(ushort)bVar6 << 8);
      uVar2 = v_air_maf_pi_ref;
      uVar5 = v_ect_at_start;
      uVar12 = lib_map2d_u16_x16y8(0x78a6,uVar2,uVar5,param_1);
      uVar14 = (ushort)((uint)uVar11 * (uint)uVar12);
      uVar11 = (ushort)((uint)uVar11 * (uint)uVar12 >> 0x10);
      uVar12 = DAT_00d28c;
      bVar1 = uVar11 < uVar12;
      uVar12 = DAT_00d28c;
      if (uVar11 == uVar12) {
        uVar12 = DAT_00d28a;
        bVar1 = uVar14 < uVar12;
      }
      if (bVar1) {
        uVar12 = DAT_00d28a;
        sVar4 = DAT_00d28c;
        sVar13 = uVar12 - uVar14;
        uVar14 = (sVar4 - uVar11) - (ushort)(uVar12 < uVar14);
      }
      else {
        sVar13 = 0;
        uVar14 = 0;
      }
      bVar6 = v_ect_at_start;
      uVar11 = (ushort)bVar6 * 0x100;
      if ((uVar11 - uVar14 != (ushort)(sVar13 != 0) || sVar13 != 0) &&
          (uVar14 <= uVar11 && (uVar11 != uVar14 || sVar13 == 0))) {
        sVar13 = 0;
        uVar14 = uVar11;
      }
      DAT_00d28a = sVar13;
      DAT_00d28c = uVar14;
      uVar2 = DAT_00d28c;
      DAT_00d28e = uVar2;
      uVar5 = DAT_00d28c._1_1_;
      sys_pair8_write(0xe7c4,0xe7c5,uVar5);
    }
  }
  else {
    uVar2 = v_air_maf_pi_ref;
    uVar5 = v_ect_at_start;
    uVar9 = lib_map2d_u16_x16y8(0x78a6,uVar2,uVar5,param_1);
    uVar5 = v_ect_at_start;
    uVar7 = v_iat;
    uVar10 = lib_map2d_u16_x8y8(0x78b2,uVar5,uVar7);
    uVar2 = DAT_00d28a;
    uVar3 = DAT_00d28c;
    iVar15 = lib_pt1_hl32_u16(uVar2,uVar3,uVar10,uVar9);
    uVar14 = (ushort)((uint)iVar15 >> 0x10);
    sVar13 = (short)iVar15;
    if (DAT_0f1f6e - uVar14 == (ushort)(sVar13 != 0) && sVar13 == 0 ||
        (DAT_0f1f6e < uVar14 || DAT_0f1f6e == uVar14 && sVar13 != 0)) {
      iVar15 = (uint)DAT_0f1f6e << 0x10;
      v_ect_model_state = 8;
      uVar14 = DAT_00fd74;
      DAT_00fd74 = uVar14 | 0x10;
    }
    DAT_00d28a = (short)iVar15;
    DAT_00d28c = (short)((uint)iVar15 >> 0x10);
    uVar2 = DAT_00d28c;
    DAT_00d28e = uVar2;
    uVar5 = DAT_00d28c._1_1_;
    sys_pair8_write(0xe7c4,0xe7c5,uVar5);
  }
  return;
}


/* ---- disassembly ----
0d33e6  mov [-r0],r12
0d33e8  mov [-r0],r9
0d33ea  mov [-r0],r8
0d33ec  mov [-r0],r7
0d33ee  mov r4,r12
0d33f0  cmpb RL4,#0x0
0d33f2  jmpr cc_EQ,0x0d3470
0d33f4  mov r12,#0x78a6
0d33f8  mov r13,0xd0da
0d33fc  movbz r14,0xe310
0d3400  calls 0x097c9a
0d3404  mov r7,r4
0d3406  mov r12,#0x78b2
0d340a  movbz r13,0xe310
0d340e  movbz r14,0xe311
0d3412  calls 0x097e3e
0d3416  mov r14,r4
0d3418  mov r12,0xd28a
0d341c  mov r13,0xd28c
0d3420  mov r15,r7
0d3422  calls 0x09861a
0d3426  mov r8,r4
0d3428  mov r9,r5
0d342a  mov r2,0x1f6e
0d342e  mov r3,#0x0
0d3430  mov r3,r2
0d3432  mov r2,0xff1c
0d3436  mov r4,r2
0d3438  mov r5,r3
0d343a  sub r4,r8
0d343c  subc r5,r9
0d343e  jmpr cc_UGT,0x0d344c
0d3440  mov r8,r2
0d3442  mov r9,r3
0d3444  movb RL4,#0x8
0d3446  movb 0xe314,RL4
0d344a  bset 0xfd74.0x4
0d344c  LAB_0d344c: mov 0xd28a,r8
0d3450  mov 0xd28c,r9
0d3454  mov r4,0xd28c
0d3458  mov 0xd28e,r4
0d345c  mov r12,#0xe7c4
0d3460  mov r13,#0xe7c5
0d3464  movb RL4,0xd28d
0d3468  movbz r14,RL4
0d346a  calls 0x09aac4
0d346e  jmpr cc_UC,0x0d3504
0d3470  LAB_0d3470: movb RL4,0xe7c4
0d3474  cmpb RL4,0xe310
0d3478  jmpr cc_C,0x0d3504
0d347a  mov r12,0xd28c
0d347e  movbz r13,0xe310
0d3482  shl r13,#0x8
0d3484  calls 0x09909e
0d3488  mov r8,r4
0d348a  mov r12,#0x78a6
0d348e  mov r13,0xd0da
0d3492  movbz r14,0xe310
0d3496  calls 0x097c9a
0d349a  mulu r8,r4
0d349c  mov r9,0xfe0c
0d34a0  mov r8,0xfe0e
0d34a4  cmp r9,0xd28c
0d34a8  jmpr cc_NE,0x0d34ae
0d34aa  cmp r8,0xd28a
0d34ae  LAB_0d34ae: jmpr cc_NC,0x0d34c2
0d34b0  mov r4,0xd28a
0d34b4  mov r5,0xd28c
0d34b8  sub r4,r8
0d34ba  subc r5,r9
0d34bc  mov r8,r4
0d34be  mov r9,r5
0d34c0  jmpr cc_UC,0x0d34c6
0d34c2  LAB_0d34c2: mov r8,#0x0
0d34c4  mov r9,#0x0
0d34c6  LAB_0d34c6: movbz r2,0xe310
0d34ca  mov r3,#0x0
0d34cc  mov r3,r2
0d34ce  shl r3,#0x8
0d34d0  mov r2,0xff1c
0d34d4  mov r4,r2
0d34d6  mov r5,r3
0d34d8  sub r4,r8
0d34da  subc r5,r9
0d34dc  jmpr cc_ULE,0x0d34e2
0d34de  mov r8,r2
0d34e0  mov r9,r3
0d34e2  LAB_0d34e2: mov 0xd28a,r8
0d34e6  mov 0xd28c,r9
0d34ea  mov r4,0xd28c
0d34ee  mov 0xd28e,r4
0d34f2  mov r12,#0xe7c4
0d34f6  mov r13,#0xe7c5
0d34fa  movb RL4,0xd28d
0d34fe  movbz r14,RL4
0d3500  calls 0x09aac4
0d3504  LAB_0d3504: mov r7,[r0+]
0d3506  mov r8,[r0+]
0d3508  mov r9,[r0+]
0d350a  add r0,#0x2
0d350c  ret
*/
