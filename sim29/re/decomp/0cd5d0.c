// idle_rpm_err_subseg @ 0cd5d0  (328 bytes)

/* WARNING: Removing unreachable block (ram,0x0cd670) */
/* WARNING: Removing unreachable block (ram,0x0cd686) */
/* Task 0x19 (30 degCA sub-seg): computes raw idle error 0xD1B0 = 0xD1AC-0xD198 (<3040 rpm),
   overrun-approach negative-error PT1 0xD1B4 (0xF1CA8/B0/B2), effective error 0xD1B2 = 0xD1B0 -
   0xD1B4*0xF1CA9>>8, and base error 0xD1B6 */

void idle_rpm_err_subseg(void)

{
  undefined2 uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  short sVar7;
  int iVar8;
  
  bVar3 = v_rpm_u8;
  if (bVar3 < 0x5f) {
    sVar6 = v_idle_rpm_target;
    sVar7 = v_rpm_u16;
    v_idle_rpm_err = sVar6 - sVar7;
  }
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x400) == 0) {
    v_idle_err_neg_pt1 = 0;
    uVar4 = v_mon_state_flags;
    v_mon_state_flags = uVar4 & 0xfbff;
  }
  else {
    uVar4 = v_mon_state_flags;
    if ((uVar4 & 0x400) == 0) {
      uVar4 = v_mon_state_flags;
      v_mon_state_flags = uVar4 | 0x400;
      uVar5 = v_idle_rpm_err;
      iVar8 = lib_rt_mul_32x32();
      iVar8 = iVar8 >> 7;
      uVar5 = (undefined2)iVar8;
      if (iVar8 < 0x8000) {
        if (iVar8 < -0x8000) {
          uVar5 = 0x8000;
        }
      }
      else {
        uVar5 = 0x7fff;
      }
      v_idle_err_neg_pt1 = uVar5;
      uVar4 = v_mon_state_flags;
      v_mon_state_flags = uVar4 | 0x800;
    }
    else {
      sVar7 = v_idle_rpm_err;
      if (sVar7 < 0) {
        sVar2 = DAT_00d1d6;
        sVar7 = v_idle_rpm_err;
        sVar6 = v_idle_rpm_err;
        if (sVar2 - sVar6 < 0 == SBORROW2(sVar2,sVar7)) {
          sVar7 = -1;
          uVar4 = v_mon_state_flags;
          v_mon_state_flags = uVar4 & 0xf7ff;
        }
        else {
          uVar4 = v_mon_state_flags;
          if (((uVar4 & 0x800) == 0) && (sVar7 = v_idle_rpm_err, -0x96 < sVar7)) {
            sVar7 = -1;
          }
          else {
            sVar7 = (ushort)DAT_0f1ca8 << 8;
            uVar4 = v_mon_state_flags;
            v_mon_state_flags = uVar4 | 0x800;
          }
        }
      }
      else {
        sVar7 = 0;
        uVar4 = v_mon_state_flags;
        v_mon_state_flags = uVar4 & 0xf7ff;
      }
      uVar1 = v_idle_err_neg_pt1;
      uVar5 = v_idle_rpm_err;
      uVar5 = lib_lerp_s16(uVar1,uVar5,sVar7);
      v_idle_err_neg_pt1 = uVar5;
    }
    sVar7 = v_idle_err_neg_pt1;
    if (sVar7 < 1) {
      sVar7 = v_idle_err_neg_pt1;
      if (sVar7 < DAT_0f1cb0) {
        v_idle_err_neg_pt1 = DAT_0f1cb0;
      }
    }
    else {
      v_idle_err_neg_pt1 = 0;
    }
  }
  uVar5 = DAT_00d1d4;
  DAT_00d1d6 = uVar5;
  uVar5 = DAT_00d1d2;
  DAT_00d1d4 = uVar5;
  uVar5 = v_idle_rpm_err;
  DAT_00d1d2 = uVar5;
  bVar3 = v_rpm_u8;
  if (bVar3 < 0x5f) {
    uVar5 = v_idle_err_neg_pt1;
    sVar6 = lib_mul_s16_u8_shr8(uVar5,DAT_0f1ca9);
    sVar7 = v_idle_rpm_err;
    v_idle_rpm_err_eff = sVar7 - sVar6;
  }
  else {
    v_idle_rpm_err_eff = 0;
  }
  bVar3 = v_idle_rpm_base_u8;
  sVar7 = v_rpm_u16;
  v_idle_base_err = (ushort)bVar3 * 0x20 - sVar7;
  return;
}


/* ---- disassembly ----
0cd5d0  mov [-r0],r9
0cd5d2  mov [-r0],r8
0cd5d4  mov [-r0],r7
0cd5d6  movb RL4,0xe2c0
0cd5da  cmpb RL4,#0x5e
0cd5de  jmpr cc_UGT,0x0cd5ec
0cd5e0  mov r4,0xd1ac
0cd5e4  sub r4,0xd198
0cd5e8  mov 0xd1b0,r4
0cd5ec  LAB_0cd5ec: jb 0xfd30.0xa,0x0cd5f4
0cd5f0  jmpa cc_UC,0x0cd6be
0cd5f4  LAB_0cd5f4: jnb 0xfd5a.0xa,0x0cd648
0cd5f8  mov r4,0xd1b0
0cd5fc  cmp r4,#0x0
0cd5fe  jmpr cc_SLT,0x0cd606
0cd600  mov r7,#0x0
0cd602  bclr 0xfd5a.0xb
0cd604  jmpr cc_UC,0x0cd634
0cd606  LAB_0cd606: mov r4,0xd1d6
0cd60a  cmp r4,0xd1b0
0cd60e  jmpr cc_SLT,0x0cd618
0cd610  mov r7,#0xffff
0cd614  bclr 0xfd5a.0xb
0cd616  jmpr cc_UC,0x0cd634
0cd618  LAB_0cd618: jb 0xfd5a.0xb,0x0cd626
0cd61c  mov r4,0xd1b0
0cd620  cmp r4,#0xff6a
0cd624  jmpr cc_SGT,0x0cd630
0cd626  LAB_0cd626: movbz r7,0x1ca8
0cd62a  shl r7,#0x8
0cd62c  bset 0xfd5a.0xb
0cd62e  jmpr cc_UC,0x0cd634
0cd630  LAB_0cd630: mov r7,#0xffff
0cd634  LAB_0cd634: mov r12,0xd1b4
0cd638  mov r13,0xd1b0
0cd63c  mov r14,r7
0cd63e  calls 0x0985e2
0cd642  mov 0xd1b4,r4
0cd646  jmpr cc_UC,0x0cd69c
0cd648  LAB_0cd648: bset 0xfd5a.0xa
0cd64a  mov r4,0xd1b0
0cd64e  mov r5,r4
0cd650  ashr r5,#0xf
0cd652  movbz r10,0x1cb2
0cd656  mov r11,#0x0
0cd658  calls 0x0df5ea
0cd65c  mov r8,r4
0cd65e  mov r9,r5
0cd660  mov r4,r9
0cd662  shr r8,#0x7
0cd664  ashr r9,#0x7
0cd666  shl r4,#0x9
0cd668  or r8,r4
0cd66a  cmp r9,#0x0
0cd66c  jmpr cc_SLT,0x0cd67e
0cd66e  jmpr cc_SGT,0x0cd676
0cd670  cmp r8,#0x7fff
0cd674  jmpr cc_ULE,0x0cd67e
0cd676  LAB_0cd676: jmpr cc_UC,0x0cd678
0cd678  LAB_0cd678: mov r4,#0x7fff
0cd67c  jmpr cc_UC,0x0cd696
0cd67e  LAB_0cd67e: cmp r9,#0xffff
0cd682  jmpr cc_SGT,0x0cd694
0cd684  jmpr cc_SLT,0x0cd68c
0cd686  cmp r8,#0x8000
0cd68a  jmpr cc_NC,0x0cd694
0cd68c  LAB_0cd68c: jmpr cc_UC,0x0cd68e
0cd68e  LAB_0cd68e: mov r4,#0x8000
0cd692  jmpr cc_UC,0x0cd696
0cd694  LAB_0cd694: mov r4,r8
0cd696  LAB_0cd696: mov 0xd1b4,r4
0cd69a  bset 0xfd5a.0xb
0cd69c  LAB_0cd69c: mov r4,0xd1b4
0cd6a0  cmp r4,#0x0
0cd6a2  jmpr cc_SLE,0x0cd6aa
0cd6a4  mov 0xd1b4,0xff1c
0cd6a8  jmpr cc_UC,0x0cd6c4
0cd6aa  LAB_0cd6aa: mov r4,0xd1b4
0cd6ae  cmp r4,0x1cb0
0cd6b2  jmpr cc_SGE,0x0cd6c4
0cd6b4  mov r5,0x1cb0
0cd6b8  mov 0xd1b4,r5
0cd6bc  jmpr cc_UC,0x0cd6c4
0cd6be  LAB_0cd6be: mov 0xd1b4,0xff1c
0cd6c2  bclr 0xfd5a.0xa
0cd6c4  LAB_0cd6c4: mov r4,0xd1d4
0cd6c8  mov 0xd1d6,r4
0cd6cc  mov r5,0xd1d2
0cd6d0  mov 0xd1d4,r5
0cd6d4  mov r2,0xd1b0
0cd6d8  mov 0xd1d2,r2
0cd6dc  movb RL4,0xe2c0
0cd6e0  cmpb RL4,#0x5e
0cd6e4  jmpr cc_UGT,0x0cd6fe
0cd6e6  mov r12,0xd1b4
0cd6ea  movbz r13,0x1ca9
0cd6ee  calls 0x098e22
0cd6f2  mov r5,0xd1b0
0cd6f6  sub r5,r4
0cd6f8  mov 0xd1b2,r5
0cd6fc  jmpr cc_UC,0x0cd702
0cd6fe  LAB_0cd6fe: mov 0xd1b2,0xff1c
0cd702  LAB_0cd702: movbz r4,0xe2cb
0cd706  shl r4,#0x5
0cd708  sub r4,0xd198
0cd70c  mov 0xd1b6,r4
0cd710  mov r7,[r0+]
0cd712  mov r8,[r0+]
0cd714  mov r9,[r0+]
0cd716  rets
*/
