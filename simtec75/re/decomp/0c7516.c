// sys_wdm_qa_perm_tq @ 0c7516  (420 bytes)

/* WARNING: Removing unreachable block (ram,0x0c7626) */
/* WARNING: Removing unreachable block (ram,0x0c75fe) */
/* WARNING: Removing unreachable block (ram,0x0c7654) */
/* computes synthetic permitted torque (0xCAA8/CAA9, IIR filtered 0xE132 using 0x70912..70916, map
   0x91F1E) for watchdog Q/A self-test */

void sys_wdm_qa_perm_tq(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  
  if ((v_misf_map_flags & 0x8000) != 0) {
    bVar3 = lib_map2d_u8_x8y8(0x9f1e,v_wdm_qa_rpm,v_wdm_qa_pedal);
    if (bVar3 <= v_wdm_qa_cruise) {
      bVar3 = v_wdm_qa_cruise;
    }
    DAT_00caa9 = bVar3;
    uVar4 = lib_sub_sat_s16(v_wdm_qa_max_tq,v_wdm_qa_min_tq);
    uVar4 = lib_mul_s16_u8_shr7_sat(uVar4,bVar3);
    uVar4 = lib_add_sat_s16(uVar4,v_wdm_qa_min_tq);
    uVar4 = lib_add_sat_s16(uVar4,v_wdm_qa_idle_tq);
    sVar5 = lib_sub_sat_s16(uVar4,v_wdm_qa_loss_tq);
    sVar7 = v_wdm_qa_ext_tq;
    if (v_wdm_qa_ext_tq <= sVar5) {
      sVar7 = sVar5;
    }
    uVar6 = lib_max_s16(sVar7,v_wdm_qa_floor_tq);
    if ((short)uVar6 < 1) {
      uVar6 = 0;
    }
    else if ((short)uVar6 < 0x3fc0) {
      uVar6 = uVar6 >> 6;
    }
    else {
      uVar6 = 0xff;
    }
    if (uVar6 * 0x100 < v_wdm_qa_perm_f) {
      if (v_wdm_qa_hold == '\0') {
        sVar7 = (short)c_wdm_qa_perm_b0 >> 0xf;
        if ((short)c_wdm_qa_perm_b0 < 0) {
          sVar7 = sVar7 * uVar6;
        }
        uVar1 = (ushort)((uint)c_wdm_qa_perm_b0 * (uint)uVar6);
        sVar5 = (short)c_wdm_qa_perm_b1 >> 0xf;
        if ((short)c_wdm_qa_perm_b1 < 0) {
          sVar5 = sVar5 * (ushort)v_wdm_qa_perm_raw;
        }
        iVar9 = (uint)c_wdm_qa_perm_b1 * (uint)(ushort)v_wdm_qa_perm_raw;
        uVar2 = (ushort)iVar9;
        sVar8 = (short)c_wdm_qa_perm_a1 >> 0xf;
        if ((short)c_wdm_qa_perm_a1 < 0) {
          sVar8 = sVar8 * v_wdm_qa_perm_f;
        }
        sVar8 = sVar8 + (short)((uint)c_wdm_qa_perm_a1 * (uint)v_wdm_qa_perm_f >> 0x10);
        iVar9 = lib_sub_sat_s32(uVar1 + uVar2,
                                sVar7 + (short)((uint)c_wdm_qa_perm_b0 * (uint)uVar6 >> 0x10) +
                                sVar5 + (short)((uint)iVar9 >> 0x10) + (ushort)CARRY2(uVar1,uVar2),
                                (ushort)((uint)c_wdm_qa_perm_a1 * (uint)v_wdm_qa_perm_f) >> 8 |
                                sVar8 * 0x100,sVar8 >> 8);
        iVar9 = iVar9 >> 6;
        v_wdm_qa_perm_f = (ushort)iVar9;
        if (iVar9 < 1) {
          v_wdm_qa_perm_f = 0;
        }
        else if ((short)(ushort)(v_wdm_qa_perm_f != 0xffff) <= (short)((uint)iVar9 >> 0x10)) {
          v_wdm_qa_perm_f = 0xffff;
        }
        v_wdm_qa_hold = '\0';
      }
      else {
        v_wdm_qa_hold = v_wdm_qa_hold + -1;
      }
    }
    else {
      v_wdm_qa_perm_f = uVar6 << 8;
      v_wdm_qa_hold = c_wdm_qa_perm_hold;
    }
    v_wdm_qa_perm_raw = (byte)uVar6;
  }
  return;
}


/* ---- disassembly ----
0c7516  mov [-r0],r9
0c7518  mov [-r0],r8
0c751a  jb 0xfd58.0xf,0x0c7522
0c751e  jmpa cc_UC,0x0c76b4
0c7522  LAB_0c7522: mov r12,#0x9f1e
0c7526  movbz r13,0xcaa5
0c752a  movbz r14,0xcaa7
0c752e  calls 0x0a36bc
0c7532  movbz r9,RL4
0c7534  movbz r8,0xca9f
0c7538  cmp r8,r9
0c753a  jmpr cc_C,0x0c7540
0c753c  movbz r9,0xca9f
0c7540  LAB_0c7540: mov r1,r9
0c7542  movb 0xcaa9,RL1
0c7546  mov r12,0xe122
0c754a  mov r13,0xe120
0c754e  calls 0x0a4e2a
0c7552  mov r12,r4
0c7554  mov r13,r9
0c7556  calls 0x0a4996
0c755a  mov r12,r4
0c755c  mov r13,0xe120
0c7560  calls 0x0a4270
0c7564  mov r8,r4
0c7566  mov r12,r8
0c7568  mov r13,0xe124
0c756c  calls 0x0a4270
0c7570  mov r12,r4
0c7572  mov r13,0xe11e
0c7576  calls 0x0a4e2a
0c757a  mov r9,r4
0c757c  cmp r9,0xe126
0c7580  jmpr cc_SGE,0x0c7586
0c7582  mov r9,0xe126
0c7586  LAB_0c7586: mov r12,r9
0c7588  mov r13,0xe128
0c758c  calls 0x0a4848
0c7590  mov r9,r4
0c7592  mov r12,r9
0c7594  cmp r12,#0x0
0c7596  jmpr cc_SLE,0x0c75a8
0c7598  cmp r12,#0x3fc0
0c759c  jmpr cc_SGE,0x0c75a2
0c759e  shr r9,#0x6
0c75a0  jmpr cc_UC,0x0c75aa
0c75a2  LAB_0c75a2: mov r9,#0xff
0c75a6  jmpr cc_UC,0x0c75aa
0c75a8  LAB_0c75a8: mov r9,#0x0
0c75aa  LAB_0c75aa: mov r12,0xe132
0c75ae  mov r13,#0x0
0c75b0  mov r8,r9
0c75b2  shl r8,#0x8
0c75b4  cmp r12,r8
0c75b6  jmpr cc_UGT,0x0c75cc
0c75b8  mov r12,r9
0c75ba  mov r8,r12
0c75bc  shl r12,#0x8
0c75be  shl r13,#0x8
0c75c0  shr r8,#0x8
0c75c2  or r13,r8
0c75c4  movbz r8,0x34a
0c75c8  jmpa cc_UC,0x0c76a4
0c75cc  LAB_0c75cc: movbz r8,0xcaaa
0c75d0  mov r1,r8
0c75d2  cmpb RL1,#0x0
0c75d4  jmpr cc_ULE,0x0c75dc
0c75d6  sub r8,#0x1
0c75d8  jmpa cc_UC,0x0c76a4
0c75dc  LAB_0c75dc: movbz r8,0xcaa8
0c75e0  mov r14,r12
0c75e2  mov r15,r13
0c75e4  mov r12,0x912
0c75e8  mov r13,r12
0c75ea  ashr r13,#0xf
0c75ec  mov r1,r9
0c75ee  mov r2,#0x0
0c75f0  or r13,r13
0c75f2  jmpr cc_EQ,0x0c75fa
0c75f4  mulu r13,r1
0c75f6  mov r13,0xfe0e
0c75fa  LAB_0c75fa: or r2,r2
0c75fc  jmpr cc_EQ,0x0c7604
0c75fe  mulu r2,r12
0c7600  add r13,0xfe0e
0c7604  LAB_0c7604: mulu r12,r1
0c7606  add r13,0xfe0c
0c760a  mov r12,0xfe0e
0c760e  mov r1,0x914
0c7612  mov r2,r1
0c7614  ashr r2,#0xf
0c7616  mov r3,#0x0
0c7618  or r2,r2
0c761a  jmpr cc_EQ,0x0c7622
0c761c  mulu r2,r8
0c761e  mov r2,0xfe0e
0c7622  LAB_0c7622: or r3,r3
0c7624  jmpr cc_EQ,0x0c762c
0c7626  mulu r3,r1
0c7628  add r2,0xfe0e
0c762c  LAB_0c762c: mulu r1,r8
0c762e  add r2,0xfe0c
0c7632  mov r1,0xfe0e
0c7636  add r12,r1
0c7638  addc r13,r2
0c763a  mov r8,r14
0c763c  mov r2,r15
0c763e  mov r14,0x916
0c7642  mov r15,r14
0c7644  ashr r15,#0xf
0c7646  or r15,r15
0c7648  jmpr cc_EQ,0x0c7650
0c764a  mulu r15,r8
0c764c  mov r15,0xfe0e
0c7650  LAB_0c7650: or r2,r2
0c7652  jmpr cc_EQ,0x0c765a
0c7654  mulu r2,r14
0c7656  add r15,0xfe0e
0c765a  LAB_0c765a: mulu r14,r8
0c765c  add r15,0xfe0c
0c7660  mov r14,0xfe0e
0c7664  mov r8,r15
0c7666  shr r14,#0x8
0c7668  ashr r15,#0x8
0c766a  shl r8,#0x8
0c766c  or r14,r8
0c766e  calls 0x0a4ef6
0c7672  mov r8,r5
0c7674  shr r4,#0x6
0c7676  ashr r5,#0x6
0c7678  shl r8,#0xa
0c767a  or r4,r8
0c767c  mov r12,r4
0c767e  mov r13,r5
0c7680  mov r8,r12
0c7682  mov r14,r13
0c7684  sub r8,#0x0
0c7686  subc r14,#0x0
0c7688  jmpr cc_SLE,0x0c769e
0c768a  mov r8,r12
0c768c  mov r14,r13
0c768e  sub r8,#0xffff
0c7692  subc r14,#0x0
0c7694  jmpr cc_SLT,0x0c76a2
0c7696  mov r12,#0xffff
0c769a  mov r13,#0x0
0c769c  jmpr cc_UC,0x0c76a2
0c769e  LAB_0c769e: mov r12,#0x0
0c76a0  mov r13,#0x0
0c76a2  LAB_0c76a2: mov r8,#0x0
0c76a4  LAB_0c76a4: mov 0xe132,r12
0c76a8  mov r1,r9
0c76aa  movb 0xcaa8,RL1
0c76ae  mov r2,r8
0c76b0  movb 0xcaaa,RL2
0c76b4  LAB_0c76b4: mov r8,[r0+]
0c76b6  mov r9,[r0+]
0c76b8  rets
*/
