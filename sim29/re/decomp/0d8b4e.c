// tq_gear_limit_calc @ 0d8b4e  (350 bytes)

/* WARNING: Removing unreachable block (ram,0x0d8c72) */
/* WARNING: Removing unreachable block (ram,0x0d8c88) */
/* 10 ms (task 0x14): gear/over-rev torque cap v_tq_gear_lim (0xD370) in 1500..7500 rpm from MT map
   0x93B32(rpm16,gear)-loss+J*dn/dt (caps g1=4640, >6000 rpm taper), fallback 0x93B3E, or AT
   0xE0A2*160-loss */

void tq_gear_limit_calc(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  short sVar9;
  undefined4 uVar10;
  undefined4 uVar11;
  int iVar12;
  
  cVar6 = v_rpm_accel_s8;
  uVar7 = v_tq_rpm_grad_filt;
  uVar7 = lib_lerp_s16(uVar7,(short)cVar6 << 7,DAT_0f1e10);
  v_tq_rpm_grad_filt = uVar7;
  sVar9 = DAT_0f1ff2 + -32000;
  sVar2 = v_tq_rpm_grad_filt;
  sVar3 = v_tq_rpm_grad_filt;
  if (sVar9 == sVar3 || sVar9 - sVar3 < 0 != SBORROW2(sVar9,sVar2)) {
    sVar9 = v_tq_rpm_grad_filt;
    v_tq_rpm_grad_ofs = sVar9 + 32000;
  }
  else {
    v_tq_rpm_grad_filt = sVar9;
    v_tq_rpm_grad_ofs = DAT_0f1ff2;
  }
  uVar1 = v_rpm_u16;
  if ((uVar1 < c_tq_gear_lim_rpm_lo) || (c_tq_gear_lim_rpm_hi < uVar1)) {
    v_tq_gear_lim = 0x7fff;
  }
  else {
    uVar1 = v_sys_cfg_flags;
    if ((uVar1 & 8) == 0) {
      uVar1 = v_can_rx_flags_a;
      if ((uVar1 & 0x100) == 0) {
        uVar7 = v_tq_rpm_grad_filt;
        uVar10 = lib_mul_s16_u16_s32(uVar7,DAT_0f19b6);
        lib_mul_s32_u16_sat((short)uVar10,(short)((uint)uVar10 >> 0x10),DAT_0f19b8);
        uVar10 = lib_rt_div_s32();
        uVar7 = v_rpm_u16;
        uVar4 = v_gear_mt;
        uVar7 = lib_map2d_u16_x16y8(0x7b32,uVar7,uVar4);
        sVar9 = v_tq_loss;
        uVar11 = lib_sub_sat_s32(uVar7,0,sVar9 >> 0xf);
        iVar12 = lib_add_sat_s32((short)uVar10,(short)((uint)uVar10 >> 0x10),(short)uVar11,
                                 (short)((uint)uVar11 >> 0x10));
        if (0x7ffe < iVar12) {
          iVar12 = 0x7fff;
        }
        uVar7 = (undefined2)iVar12;
        if (iVar12 < 1) {
          uVar7 = 0;
        }
        v_tq_gear_lim = uVar7;
      }
      else {
        uVar7 = v_rpm_u16;
        uVar8 = lib_map1d_u16_x16(0x7b3e,uVar7);
        uVar7 = v_tq_loss;
        sVar9 = lib_sub_u16_s16_sat_s16(uVar8,uVar7);
        if (sVar9 < 1) {
          sVar9 = 0;
        }
        v_tq_gear_lim = sVar9;
      }
    }
    else {
      bVar5 = DAT_00e0a2;
      uVar7 = v_tq_loss;
      sVar9 = lib_sub_u16_s16_sat_s16((ushort)bVar5 * 0xa0,uVar7);
      if (sVar9 < 0) {
        sVar9 = 0;
      }
      v_tq_gear_lim = sVar9;
    }
  }
  return;
}


/* ---- disassembly ----
0d8b4e  mov [-r0],r9
0d8b50  mov [-r0],r8
0d8b52  mov [-r0],r7
0d8b54  mov [-r0],r6
0d8b56  movbs r8,0xe2c1
0d8b5a  shl r8,#0x7
0d8b5c  mov r12,0xd372
0d8b60  mov r13,r8
0d8b62  mov r14,0x1e10
0d8b66  calls 0x0985e2
0d8b6a  mov 0xd372,r4
0d8b6e  mov r1,0x1ff2
0d8b72  sub r1,#0x7d00
0d8b76  cmp r1,0xd372
0d8b7a  jmpr cc_SLE,0x0d8b8a
0d8b7c  mov 0xd372,r1
0d8b80  mov r4,0x1ff2
0d8b84  mov 0xd374,r4
0d8b88  jmpr cc_UC,0x0d8b96
0d8b8a  LAB_0d8b8a: mov r4,0xd372
0d8b8e  add r4,#0x7d00
0d8b92  mov 0xd374,r4
0d8b96  LAB_0d8b96: mov r4,0xd198
0d8b9a  cmp r4,0x1c0a
0d8b9e  jmpa cc_C,0x0d8c9a
0d8ba2  cmp r4,0x1bd0
0d8ba6  jmpa cc_UGT,0x0d8c9a
0d8baa  jnb 0xfdf4.0x3,0x0d8bd8
0d8bae  movbz r5,0xe0a2
0d8bb2  mov r9,r5
0d8bb4  shl r9,#0x2
0d8bb6  add r9,r5
0d8bb8  shl r9,#0x5
0d8bba  mov r12,r9
0d8bbc  mov r13,0xd376
0d8bc0  calls 0x0990c6
0d8bc4  mov r8,r4
0d8bc6  cmp r8,#0x0
0d8bc8  jmpr cc_SGE,0x0d8bd0
0d8bca  jmpr cc_UC,0x0d8bcc
0d8bcc  LAB_0d8bcc: mov r4,#0x0
0d8bce  jmpr cc_UC,0x0d8bd2
0d8bd0  LAB_0d8bd0: mov r4,r8
0d8bd2  LAB_0d8bd2: mov 0xd370,r4
0d8bd6  jmpr cc_UC,0x0d8ca2
0d8bd8  LAB_0d8bd8: mov r4,0xc946
0d8bdc  jnb r4.0x8,0x0d8c0c
0d8be0  mov r12,#0x7b3e
0d8be4  mov r13,0xd198
0d8be8  calls 0x097dbc
0d8bec  mov r9,r4
0d8bee  mov r12,r9
0d8bf0  mov r13,0xd376
0d8bf4  calls 0x0990c6
0d8bf8  mov r8,r4
0d8bfa  cmp r8,#0x0
0d8bfc  jmpr cc_SLE,0x0d8c04
0d8bfe  jmpr cc_UC,0x0d8c00
0d8c00  LAB_0d8c00: mov r4,r8
0d8c02  jmpr cc_UC,0x0d8c06
0d8c04  LAB_0d8c04: mov r4,#0x0
0d8c06  LAB_0d8c06: mov 0xd370,r4
0d8c0a  jmpr cc_UC,0x0d8ca2
0d8c0c  LAB_0d8c0c: mov r12,0xd372
0d8c10  mov r13,0x19b6
0d8c14  calls 0x098bfa
0d8c18  mov r12,r4
0d8c1a  mov r13,r5
0d8c1c  movbz r14,0x19b8
0d8c20  calls 0x098d44
0d8c24  mov r6,r4
0d8c26  mov r7,r5
0d8c28  mov r10,#0x2710
0d8c2c  mov r11,#0x0
0d8c2e  mov r4,r6
0d8c30  mov r5,r7
0d8c32  calls 0x0df60a
0d8c36  mov r6,r4
0d8c38  mov r7,r5
0d8c3a  mov r12,#0x7b32
0d8c3e  mov r13,0xd198
0d8c42  movbz r14,0xe062
0d8c46  calls 0x097c9a
0d8c4a  mov r9,r4
0d8c4c  mov r12,r9
0d8c4e  mov r13,#0x0
0d8c50  mov r14,0xd376
0d8c54  mov r15,r14
0d8c56  ashr r15,#0xf
0d8c58  calls 0x0990ec
0d8c5c  mov r14,r4
0d8c5e  mov r15,r5
0d8c60  mov r12,r6
0d8c62  mov r13,r7
0d8c64  calls 0x098480
0d8c68  mov r6,r4
0d8c6a  mov r7,r5
0d8c6c  cmp r7,#0x0
0d8c6e  jmpr cc_SGT,0x0d8c7c
0d8c70  jmpr cc_SLT,0x0d8c78
0d8c72  cmp r6,#0x7fff
0d8c76  jmpr cc_NC,0x0d8c7c
0d8c78  LAB_0d8c78: jmpr cc_UC,0x0d8c7a
0d8c7a  LAB_0d8c7a: jmpr cc_UC,0x0d8c82
0d8c7c  LAB_0d8c7c: mov r6,#0x7fff
0d8c80  mov r7,#0x0
0d8c82  LAB_0d8c82: cmp r7,#0x0
0d8c84  jmpr cc_SLT,0x0d8c92
0d8c86  jmpr cc_SGT,0x0d8c8c
0d8c88  cmp r6,#0x0
0d8c8a  jmpr cc_ULE,0x0d8c92
0d8c8c  LAB_0d8c8c: jmpr cc_UC,0x0d8c8e
0d8c8e  LAB_0d8c8e: mov r4,r6
0d8c90  jmpr cc_UC,0x0d8c94
0d8c92  LAB_0d8c92: mov r4,#0x0
0d8c94  LAB_0d8c94: mov 0xd370,r4
0d8c98  jmpr cc_UC,0x0d8ca2
0d8c9a  LAB_0d8c9a: mov r4,#0x7fff
0d8c9e  mov 0xd370,r4
0d8ca2  LAB_0d8ca2: mov r6,[r0+]
0d8ca4  mov r7,[r0+]
0d8ca6  mov r8,[r0+]
0d8ca8  mov r9,[r0+]
0d8caa  rets
*/
