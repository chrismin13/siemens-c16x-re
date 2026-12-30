// ac_torque_load_and_reserve @ 0d870e  (876 bytes)

/* WARNING: Removing unreachable block (ram,0x0d88d2) */
/* WARNING: Removing unreachable block (ram,0x0d88e8) */
/* 10 ms (task 0x11): 4-state SM (0xE34E) computes A/C compressor load torque v_ac_tq_load (0xD364)
   and switch-on reserve v_ac_tq_res (0xD368) from maps 0x93AE6/AF2/AFE/B0A/B16 */

void ac_torque_load_and_reserve(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  char cVar3;
  ushort uVar4;
  undefined1 uVar5;
  short sVar6;
  short sVar7;
  undefined2 uVar8;
  undefined4 uVar9;
  int iVar10;
  
  uVar4 = v_mon_flags_fd18;
  if ((uVar4 & 1) == 0) {
    cVar3 = v_ac_tq_state;
    if (cVar3 == '\0') {
      uVar4 = v_tq_revlim_ac_flags;
      if ((uVar4 & 0x8000) != 0) {
        if (c_ac_tq_mode == '\0') {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 & 0xdfff;
        }
        else {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 | 0x2000;
        }
        v_ac_tq_state = 1;
      }
    }
    else if (cVar3 == '\x01') {
      uVar4 = v_tq_revlim_ac_flags;
      if ((uVar4 & 0x4000) == 0) {
        if (c_ac_tq_mode == '\0') {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 & 0xdfff;
        }
        else {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 | 0x2000;
        }
        v_ac_tq_timer = 0;
        v_ac_tq_state = 3;
      }
      else {
        sVar7 = v_ac_tq_timer;
        if (sVar7 == -1) {
          v_ac_tq_state = 2;
          v_ac_tq_timer = 0;
        }
        else {
          v_ac_tq_timer = sVar7 + 1;
        }
      }
    }
    else if (cVar3 == '\x02') {
      uVar4 = v_tq_revlim_ac_flags;
      if ((uVar4 & 0x4000) == 0) {
        if (c_ac_tq_mode == '\0') {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 & 0xdfff;
        }
        else {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 | 0x2000;
        }
        v_ac_tq_state = 3;
      }
    }
    else if (cVar3 == '\x03') {
      uVar4 = v_tq_revlim_ac_flags;
      if (((uVar4 & 0x8000) == 0) || (uVar4 = v_tq_revlim_ac_flags, (uVar4 & 0x4000) == 0)) {
        sVar7 = v_ac_tq_timer;
        if (sVar7 == -1) {
          v_ac_tq_state = 0;
          v_ac_tq_timer = 0;
        }
        else {
          v_ac_tq_timer = sVar7 + 1;
        }
      }
      else {
        if (c_ac_tq_mode == '\0') {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 & 0xdfff;
        }
        else {
          uVar4 = v_tq_flags_a;
          v_tq_flags_a = uVar4 | 0x2000;
        }
        v_ac_tq_state = 1;
        v_ac_tq_timer = 0;
      }
    }
    else {
      v_ac_tq_state = 0;
    }
    cVar3 = v_ac_tq_state;
    if (cVar3 == '\0') {
      v_ac_tq_load = 0;
      v_ac_tq_timer = 0;
    }
    else if (cVar3 == '\x01') {
      uVar5 = v_rpm_u8;
      uVar8 = v_ac_tq_timer;
      uVar5 = lib_map2d_u8_x8y16(0x7afe,uVar5,uVar8);
      uVar4 = v_tq_flags_a;
      if ((uVar4 & 0x2000) == 0) {
        uVar1 = v_rpm_u8;
        uVar2 = v_iat;
        sVar6 = lib_map2d_u16_x8y8(0x7ae6,uVar1,uVar2);
        sVar7 = DAT_00c2d0;
        uVar9 = lib_add_sat_s32(sVar6 + -0x8000 >> 0xf,sVar7 >> 0xf);
        iVar10 = lib_mul_s32_u16_sat((short)uVar9,(short)((uint)uVar9 >> 0x10),uVar5);
        iVar10 = iVar10 >> 7;
      }
      else {
        uVar2 = v_rpm_u8;
        uVar1 = v_ac_torque_idx;
        sVar7 = lib_map2d_u16_x8y8(0x7b16,uVar2,uVar1);
        uVar8 = lib_mul_s16_u8_shr7_sat(sVar7 + -0x8000,uVar5);
        v_ac_tq_trans = uVar8;
        uVar1 = v_rpm_u8;
        uVar5 = v_ac_torque_idx;
        sVar6 = lib_map2d_u16_x8y8(0x7af2,uVar1,uVar5);
        sVar7 = DAT_00c2d0;
        uVar9 = lib_add_sat_s32(sVar6 + -0x8000 >> 0xf,sVar7 >> 0xf);
        sVar7 = v_ac_tq_trans;
        iVar10 = lib_add_sat_s32((short)uVar9,(short)((uint)uVar9 >> 0x10),sVar7 >> 0xf);
      }
      uVar8 = (undefined2)iVar10;
      if (iVar10 < 0x8000) {
        if (iVar10 < -0x8000) {
          uVar8 = 0x8000;
        }
      }
      else {
        uVar8 = 0x7fff;
      }
      v_ac_tq_load = uVar8;
      v_ac_tq_steady = uVar8;
    }
    else if (cVar3 == '\x02') {
      uVar4 = v_tq_flags_a;
      if ((uVar4 & 0x2000) == 0) {
        uVar5 = v_rpm_u8;
        uVar1 = v_iat;
        sVar7 = lib_map2d_u16_x8y8(0x7ae6,uVar5,uVar1);
      }
      else {
        uVar1 = v_rpm_u8;
        uVar5 = v_ac_torque_idx;
        sVar7 = lib_map2d_u16_x8y8(0x7af2,uVar1,uVar5);
      }
      uVar8 = DAT_00c2d0;
      uVar8 = lib_add_sat_s16(sVar7 + -0x8000,uVar8);
      v_ac_tq_load = uVar8;
      v_ac_tq_steady = uVar8;
    }
    else if (cVar3 == '\x03') {
      uVar5 = v_rpm_u8;
      uVar8 = v_ac_tq_timer;
      uVar5 = lib_map2d_u8_x8y16(0x7b0a,uVar5,uVar8);
      uVar8 = v_ac_tq_steady;
      uVar8 = lib_mul_s16_u8_shr7_sat(uVar8,uVar5);
      v_ac_tq_load = uVar8;
    }
    else {
      v_ac_tq_load = 0;
      v_ac_tq_timer = 0;
    }
  }
  else {
    v_ac_tq_load = 0;
    v_ac_tq_timer = 0;
  }
  uVar4 = v_tq_revlim_ac_flags;
  if ((uVar4 & 0x4000) == 0) {
    uVar4 = v_tq_flags_a;
    v_tq_flags_a = uVar4 & 0xefff;
    sVar7 = v_ac_tq_res;
    if (0 < sVar7) {
      uVar8 = lib_sub_sat_u16(sVar7,DAT_0f207e);
      v_ac_tq_res = uVar8;
    }
  }
  else {
    uVar4 = v_tq_flags_a;
    if ((uVar4 & 0x1000) == 0) {
      if (c_ac_tq_mode == '\0') {
        uVar5 = v_rpm_u8;
        uVar1 = v_iat;
        sVar7 = lib_map2d_u16_x8y8(0x7ae6,uVar5,uVar1);
        sVar7 = lib_mul_s16_u16_shr15_sat(sVar7 + -0x8000,DAT_0f19f2);
        if (sVar7 < 0) {
          sVar7 = -sVar7;
        }
        v_ac_tq_res = sVar7;
      }
      else {
        uVar1 = v_rpm_u8;
        uVar5 = v_ac_torque_idx;
        sVar7 = lib_map2d_u16_x8y8(0x7af2,uVar1,uVar5);
        uVar8 = lib_mul_s16_u16_shr15_sat(sVar7 + -0x8000,DAT_0f19f2);
        v_ac_tq_res = uVar8;
        uVar1 = v_rpm_u8;
        uVar5 = v_ac_torque_idx;
        sVar7 = lib_map2d_u16_x8y8(0x7b16,uVar1,uVar5);
        sVar7 = sVar7 + -0x8000;
        if (sVar7 < 0) {
          sVar7 = -sVar7;
        }
        uVar8 = lib_mul_s16_u16_shr15_sat(sVar7,DAT_0f19f4);
        sVar7 = v_ac_tq_res;
        if (sVar7 < 0) {
          sVar7 = v_ac_tq_res;
          sVar7 = -sVar7;
        }
        else {
          sVar7 = v_ac_tq_res;
        }
        uVar8 = lib_add_sat_s16(sVar7,uVar8);
        v_ac_tq_res = uVar8;
      }
      uVar4 = v_tq_flags_a;
      v_tq_flags_a = uVar4 | 0x1000;
    }
    else {
      uVar4 = v_tq_revlim_ac_flags;
      if (((uVar4 & 0x8000) != 0) && (sVar7 = v_ac_tq_timer, sVar7 != 0)) {
        uVar8 = v_ac_tq_res;
        uVar8 = lib_sub_sat_u16(uVar8,DAT_0f207e);
        v_ac_tq_res = uVar8;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0d870e  mov [-r0],r9
0d8710  mov [-r0],r8
0d8712  mov [-r0],r7
0d8714  mov [-r0],r6
0d8716  jnb 0xfd18.0x0,0x0d871e
0d871a  jmpa cc_UC,0x0d8974
0d871e  LAB_0d871e: movb RL4,0xe34e
0d8722  cmpb RL4,#0x0
0d8724  jmpr cc_EQ,0x0d8734
0d8726  cmpb RL4,#0x1
0d8728  jmpr cc_EQ,0x0d874e
0d872a  cmpb RL4,#0x2
0d872c  jmpr cc_EQ,0x0d878a
0d872e  cmpb RL4,#0x3
0d8730  jmpr cc_EQ,0x0d87a4
0d8732  jmpr cc_UC,0x0d87e2
0d8734  LAB_0d8734: jnb 0xfd14.0xf,0x0d87e6
0d8738  movb RL4,0x2225
0d873c  cmpb RL4,#0x0
0d873e  jmpr cc_EQ,0x0d8744
0d8740  bset 0xfd80.0xd
0d8742  jmpr cc_UC,0x0d8746
0d8744  LAB_0d8744: bclr 0xfd80.0xd
0d8746  LAB_0d8746: movb RL4,#0x1
0d8748  movb 0xe34e,RL4
0d874c  jmpr cc_UC,0x0d87e6
0d874e  LAB_0d874e: jnb 0xfd14.0xe,0x0d8770
0d8752  mov r4,0xd366
0d8756  cmp r4,#0xffff
0d875a  jmpr cc_NC,0x0d8764
0d875c  add r4,#0x1
0d875e  mov 0xd366,r4
0d8762  jmpr cc_UC,0x0d87e6
0d8764  LAB_0d8764: movb RL4,#0x2
0d8766  movb 0xe34e,RL4
0d876a  mov 0xd366,0xff1c
0d876e  jmpr cc_UC,0x0d87e6
0d8770  LAB_0d8770: movb RL4,0x2225
0d8774  cmpb RL4,#0x0
0d8776  jmpr cc_EQ,0x0d877c
0d8778  bset 0xfd80.0xd
0d877a  jmpr cc_UC,0x0d877e
0d877c  LAB_0d877c: bclr 0xfd80.0xd
0d877e  LAB_0d877e: mov 0xd366,0xff1c
0d8782  movb RL4,#0x3
0d8784  movb 0xe34e,RL4
0d8788  jmpr cc_UC,0x0d87e6
0d878a  LAB_0d878a: jb 0xfd14.0xe,0x0d87e6
0d878e  movb RL4,0x2225
0d8792  cmpb RL4,#0x0
0d8794  jmpr cc_EQ,0x0d879a
0d8796  bset 0xfd80.0xd
0d8798  jmpr cc_UC,0x0d879c
0d879a  LAB_0d879a: bclr 0xfd80.0xd
0d879c  LAB_0d879c: movb RL4,#0x3
0d879e  movb 0xe34e,RL4
0d87a2  jmpr cc_UC,0x0d87e6
0d87a4  LAB_0d87a4: jnb 0xfd14.0xf,0x0d87c6
0d87a8  jnb 0xfd14.0xe,0x0d87c6
0d87ac  movb RL4,0x2225
0d87b0  cmpb RL4,#0x0
0d87b2  jmpr cc_EQ,0x0d87b8
0d87b4  bset 0xfd80.0xd
0d87b6  jmpr cc_UC,0x0d87ba
0d87b8  LAB_0d87b8: bclr 0xfd80.0xd
0d87ba  LAB_0d87ba: movb RL4,#0x1
0d87bc  movb 0xe34e,RL4
0d87c0  mov 0xd366,0xff1c
0d87c4  jmpr cc_UC,0x0d87e6
0d87c6  LAB_0d87c6: mov r4,0xd366
0d87ca  cmp r4,#0xffff
0d87ce  jmpr cc_NC,0x0d87d8
0d87d0  add r4,#0x1
0d87d2  mov 0xd366,r4
0d87d6  jmpr cc_UC,0x0d87e6
0d87d8  LAB_0d87d8: movb 0xe34e,0xff1c
0d87dc  mov 0xd366,0xff1c
0d87e0  jmpr cc_UC,0x0d87e6
0d87e2  LAB_0d87e2: movb 0xe34e,0xff1c
0d87e6  LAB_0d87e6: movb RL4,0xe34e
0d87ea  cmpb RL4,#0x0
0d87ec  jmpr cc_EQ,0x0d8802
0d87ee  cmpb RL4,#0x1
0d87f0  jmpr cc_EQ,0x0d880e
0d87f2  cmpb RL4,#0x2
0d87f4  jmpa cc_EQ,0x0d8902
0d87f8  cmpb RL4,#0x3
0d87fa  jmpa cc_EQ,0x0d8948
0d87fe  jmpa cc_UC,0x0d896a
0d8802  LAB_0d8802: mov 0xd364,0xff1c
0d8806  mov 0xd366,0xff1c
0d880a  jmpa cc_UC,0x0d897c
0d880e  LAB_0d880e: mov r12,#0x7afe
0d8812  movbz r13,0xe2c0
0d8816  mov r14,0xd366
0d881a  calls 0x097a54
0d881e  movb RL6,RL4
0d8820  jnb 0xfd80.0xd,0x0d8888
0d8824  mov r12,#0x7b16
0d8828  movbz r13,0xe2c0
0d882c  movbz r14,0xe01f
0d8830  calls 0x097e3e
0d8834  mov r7,r4
0d8836  sub r7,#0x8000
0d883a  mov r12,r7
0d883c  movbz r13,RL6
0d883e  calls 0x098ab8
0d8842  mov 0xd36a,r4
0d8846  mov r12,#0x7af2
0d884a  movbz r13,0xe2c0
0d884e  movbz r14,0xe01f
0d8852  calls 0x097e3e
0d8856  mov r7,r4
0d8858  sub r7,#0x8000
0d885c  mov r12,r7
0d885e  mov r13,r12
0d8860  ashr r13,#0xf
0d8862  mov r14,0xc2d0
0d8866  mov r15,r14
0d8868  ashr r15,#0xf
0d886a  calls 0x098480
0d886e  mov r8,r4
0d8870  mov r9,r5
0d8872  mov r12,r8
0d8874  mov r13,r9
0d8876  mov r14,0xd36a
0d887a  mov r15,r14
0d887c  ashr r15,#0xf
0d887e  calls 0x098480
0d8882  mov r8,r4
0d8884  mov r9,r5
0d8886  jmpr cc_UC,0x0d88cc
0d8888  LAB_0d8888: mov r12,#0x7ae6
0d888c  movbz r13,0xe2c0
0d8890  movbz r14,0xe311
0d8894  calls 0x097e3e
0d8898  mov r7,r4
0d889a  sub r7,#0x8000
0d889e  mov r12,r7
0d88a0  mov r13,r12
0d88a2  ashr r13,#0xf
0d88a4  mov r14,0xc2d0
0d88a8  mov r15,r14
0d88aa  ashr r15,#0xf
0d88ac  calls 0x098480
0d88b0  mov r8,r4
0d88b2  mov r9,r5
0d88b4  mov r12,r8
0d88b6  mov r13,r9
0d88b8  movbz r14,RL6
0d88ba  calls 0x098d44
0d88be  mov r2,r5
0d88c0  shr r4,#0x7
0d88c2  ashr r5,#0x7
0d88c4  shl r2,#0x9
0d88c6  or r4,r2
0d88c8  mov r8,r4
0d88ca  mov r9,r5
0d88cc  LAB_0d88cc: cmp r9,#0x0
0d88ce  jmpr cc_SLT,0x0d88e0
0d88d0  jmpr cc_SGT,0x0d88d8
0d88d2  cmp r8,#0x7fff
0d88d6  jmpr cc_ULE,0x0d88e0
0d88d8  LAB_0d88d8: jmpr cc_UC,0x0d88da
0d88da  LAB_0d88da: mov r4,#0x7fff
0d88de  jmpr cc_UC,0x0d88f8
0d88e0  LAB_0d88e0: cmp r9,#0xffff
0d88e4  jmpr cc_SGT,0x0d88f6
0d88e6  jmpr cc_SLT,0x0d88ee
0d88e8  cmp r8,#0x8000
0d88ec  jmpr cc_NC,0x0d88f6
0d88ee  LAB_0d88ee: jmpr cc_UC,0x0d88f0
0d88f0  LAB_0d88f0: mov r4,#0x8000
0d88f4  jmpr cc_UC,0x0d88f8
0d88f6  LAB_0d88f6: mov r4,r8
0d88f8  LAB_0d88f8: mov 0xd364,r4
0d88fc  mov 0xd36c,r4
0d8900  jmpr cc_UC,0x0d897c
0d8902  LAB_0d8902: jnb 0xfd80.0xd,0x0d891e
0d8906  mov r12,#0x7af2
0d890a  movbz r13,0xe2c0
0d890e  movbz r14,0xe01f
0d8912  calls 0x097e3e
0d8916  mov r7,r4
0d8918  sub r7,#0x8000
0d891c  jmpr cc_UC,0x0d8934
0d891e  LAB_0d891e: mov r12,#0x7ae6
0d8922  movbz r13,0xe2c0
0d8926  movbz r14,0xe311
0d892a  calls 0x097e3e
0d892e  mov r7,r4
0d8930  sub r7,#0x8000
0d8934  LAB_0d8934: mov r12,r7
0d8936  mov r13,0xc2d0
0d893a  calls 0x0984b2
0d893e  mov 0xd364,r4
0d8942  mov 0xd36c,r4
0d8946  jmpr cc_UC,0x0d897c
0d8948  LAB_0d8948: mov r12,#0x7b0a
0d894c  movbz r13,0xe2c0
0d8950  mov r14,0xd366
0d8954  calls 0x097a54
0d8958  movb RL6,RL4
0d895a  mov r12,0xd36c
0d895e  movbz r13,RL6
0d8960  calls 0x098ab8
0d8964  mov 0xd364,r4
0d8968  jmpr cc_UC,0x0d897c
0d896a  LAB_0d896a: mov 0xd364,0xff1c
0d896e  mov 0xd366,0xff1c
0d8972  jmpr cc_UC,0x0d897c
0d8974  LAB_0d8974: mov 0xd364,0xff1c
0d8978  mov 0xd366,0xff1c
0d897c  LAB_0d897c: jb 0xfd14.0xe,0x0d8984
0d8980  jmpa cc_UC,0x0d8a58
0d8984  LAB_0d8984: jb 0xfd80.0xc,0x0d8a3a
0d8988  movb RL4,0x2225
0d898c  cmpb RL4,#0x0
0d898e  jmpr cc_EQ,0x0d8a02
0d8990  mov r12,#0x7af2
0d8994  movbz r13,0xe2c0
0d8998  movbz r14,0xe01f
0d899c  calls 0x097e3e
0d89a0  mov r7,r4
0d89a2  sub r7,#0x8000
0d89a6  mov r12,r7
0d89a8  mov r13,0x19f2
0d89ac  calls 0x098ba0
0d89b0  mov 0xd368,r4
0d89b4  mov r12,#0x7b16
0d89b8  movbz r13,0xe2c0
0d89bc  movbz r14,0xe01f
0d89c0  calls 0x097e3e
0d89c4  mov r7,r4
0d89c6  sub r7,#0x8000
0d89ca  cmp r7,#0x0
0d89cc  jmpr cc_SGE,0x0d89d6
0d89ce  jmpr cc_UC,0x0d89d0
0d89d0  LAB_0d89d0: mov r12,r7
0d89d2  neg r12
0d89d4  jmpr cc_UC,0x0d89d8
0d89d6  LAB_0d89d6: mov r12,r7
0d89d8  LAB_0d89d8: mov r13,0x19f4
0d89dc  calls 0x098ba0
0d89e0  mov r13,r4
0d89e2  mov r4,0xd368
0d89e6  cmp r4,#0x0
0d89e8  jmpr cc_SGE,0x0d89f4
0d89ea  jmpr cc_UC,0x0d89ec
0d89ec  LAB_0d89ec: mov r12,0xd368
0d89f0  neg r12
0d89f2  jmpr cc_UC,0x0d89f8
0d89f4  LAB_0d89f4: mov r12,0xd368
0d89f8  LAB_0d89f8: calls 0x0984b2
0d89fc  mov 0xd368,r4
0d8a00  jmpr cc_UC,0x0d8a36
0d8a02  LAB_0d8a02: mov r12,#0x7ae6
0d8a06  movbz r13,0xe2c0
0d8a0a  movbz r14,0xe311
0d8a0e  calls 0x097e3e
0d8a12  mov r7,r4
0d8a14  sub r7,#0x8000
0d8a18  mov r12,r7
0d8a1a  mov r13,0x19f2
0d8a1e  calls 0x098ba0
0d8a22  mov r7,r4
0d8a24  cmp r7,#0x0
0d8a26  jmpr cc_SGE,0x0d8a30
0d8a28  jmpr cc_UC,0x0d8a2a
0d8a2a  LAB_0d8a2a: mov r4,r7
0d8a2c  neg r4
0d8a2e  jmpr cc_UC,0x0d8a32
0d8a30  LAB_0d8a30: mov r4,r7
0d8a32  LAB_0d8a32: mov 0xd368,r4
0d8a36  LAB_0d8a36: bset 0xfd80.0xc
0d8a38  jmpr cc_UC,0x0d8a70
0d8a3a  LAB_0d8a3a: jnb 0xfd14.0xf,0x0d8a70
0d8a3e  mov r4,0xd366
0d8a42  cmp r4,#0x0
0d8a44  jmpr cc_ULE,0x0d8a70
0d8a46  mov r12,0xd368
0d8a4a  mov r13,0x207e
0d8a4e  calls 0x09909e
0d8a52  mov 0xd368,r4
0d8a56  jmpr cc_UC,0x0d8a70
0d8a58  LAB_0d8a58: bclr 0xfd80.0xc
0d8a5a  mov r4,0xd368
0d8a5e  cmp r4,#0x0
0d8a60  jmpr cc_SLE,0x0d8a70
0d8a62  mov r12,r4
0d8a64  mov r13,0x207e
0d8a68  calls 0x09909e
0d8a6c  mov 0xd368,r4
0d8a70  LAB_0d8a70: mov r6,[r0+]
0d8a72  mov r7,[r0+]
0d8a74  mov r8,[r0+]
0d8a76  mov r9,[r0+]
0d8a78  rets
*/
