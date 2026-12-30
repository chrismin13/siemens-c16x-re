// obd_slot_latch_sym @ 0afca0  (292 bytes)

/* Latches active symptom nibble (or misfire cylinder masks 0xC886..8A -> 0xC64A..4E) & computes
   primary DTC code into slot +0x00 (called by 0b0634) */

void obd_slot_latch_sym(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  bool bVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  
  uVar3 = 0;
  uVar2 = (param_1 & 0xff) * 10;
  sVar1 = *(short *)((int3)&DAT_00c3ec + (uint3)uVar2);
  uVar6 = 0;
  if (((sVar1 == 0x79) || (sVar1 == 0x7a)) || (sVar1 == 0x7b)) {
    if (sVar1 == 0x79) {
      uVar3 = v_misf_cat_cyl_mask;
      v_obd_misf_cyl_conf = uVar3;
    }
    else if (sVar1 == 0x7a) {
      uVar3 = v_misf_em1_cyl_mask;
      DAT_00c64c = uVar3;
    }
    else if (sVar1 == 0x7b) {
      uVar3 = v_misf_em2_cyl_mask;
      DAT_00c64e = uVar3;
    }
    bVar4 = false;
    uVar7 = PTR_DAT_0f0d18._0_2_;
    if (((uVar3 & 0x1000) == 0) && (uVar7 = DAT_0f0d16, (uVar3 & 0x2000) == 0)) {
      uVar5 = 0;
      do {
        if (((1 << uVar5 & uVar3) != 0) && (uVar6 = DAT_0f0d16, !bVar4)) {
          bVar4 = true;
          uVar6 = *(undefined2 *)((uint3)(uVar5 << 1) + 0xf0d0e);
        }
        uVar5 = uVar5 + 1;
        uVar7 = uVar6;
      } while (uVar5 < 4);
    }
  }
  else {
    uVar3 = *(ushort *)
             ((uint3)(*(ushort *)((uint3)(ushort)(sVar1 * 10) + 0x9231c) & 0x3fff) + 0xf0000);
    *(ushort *)((uint3)(uVar2 + 0xc3ee & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)(uVar2 + 0xc3ee & 0x3fff) + 0xf0000) & 0xfff | uVar3 << 0xc;
    bVar4 = false;
    uVar5 = 0;
    do {
      if ((1 << uVar5 & uVar3 & 0xf) != 0) {
        if (bVar4) {
          uVar6 = *(undefined2 *)
                   ((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) + 8U & 0x3fff) +
                   0xf0000);
        }
        else {
          uVar6 = *(undefined2 *)
                   ((uint3)(*(short *)((uint3)(ushort)(sVar1 * 10) + 0x9231a) + uVar5 * 2 & 0x3fff)
                   + 0xf0000);
          bVar4 = true;
        }
      }
      uVar5 = uVar5 + 1;
      uVar7 = uVar6;
    } while (uVar5 < 4);
  }
  *(undefined2 *)(&v_obd_dtc_slots + uVar2) = uVar7;
  return;
}


/* ---- disassembly ----
0afca0  mov [-r0],r9
0afca2  mov [-r0],r8
0afca4  mov [-r0],r7
0afca6  mov [-r0],r6
0afca8  mov r8,#0x0
0afcaa  mov r4,r12
0afcac  movbz r4,RL4
0afcae  mov r6,r4
0afcb0  shl r6,#0x2
0afcb2  add r6,r4
0afcb4  shl r6,#0x1
0afcb6  mov r13,[r6+#0xc3ec]
0afcba  mov r15,#0x0
0afcbc  cmp r13,#0x79
0afcc0  jmpr cc_EQ,0x0afd3a
0afcc2  cmp r13,#0x7a
0afcc6  jmpr cc_EQ,0x0afd3a
0afcc8  cmp r13,#0x7b
0afccc  jmpr cc_EQ,0x0afd3a
0afcce  mov r4,r13
0afcd0  shl r4,#0x2
0afcd2  add r4,r13
0afcd4  shl r4,#0x1
0afcd6  mov r5,[r4+#0x631c]
0afcda  mov r4,[r5]
0afcdc  and r4,#0xf
0afce0  mov r7,r4
0afce2  mov r5,#0xc3ee
0afce6  add r5,r6
0afce8  and r4,#0xf
0afcec  shl r4,#0xc
0afcee  mov r2,[r5]
0afcf0  and r2,#0xfff
0afcf4  or r2,r4
0afcf6  mov [r5],r2
0afcf8  bclr r9.0x0
0afcfa  mov r14,#0x0
0afcfc  LAB_0afcfc: mov r4,#0x1
0afcfe  shl r4,r14
0afd00  and r4,r7
0afd02  cmp r4,#0x0
0afd04  jmpr cc_EQ,0x0afd32
0afd06  jnb r9.0x0,0x0afd1c
0afd0a  mov r4,r13
0afd0c  shl r4,#0x2
0afd0e  add r4,r13
0afd10  shl r4,#0x1
0afd12  mov r5,[r4+#0x631a]
0afd16  mov r15,[r5+#0x8]
0afd1a  jmpr cc_UC,0x0afd32
0afd1c  LAB_0afd1c: mov r4,r13
0afd1e  shl r4,#0x2
0afd20  add r4,r13
0afd22  shl r4,#0x1
0afd24  mov r5,[r4+#0x631a]
0afd28  mov r4,r14
0afd2a  shl r4,#0x1
0afd2c  add r5,r4
0afd2e  mov r15,[r5]
0afd30  bset r9.0x0
0afd32  LAB_0afd32: add r14,#0x1
0afd34  cmp r14,#0x4
0afd36  jmpr cc_C,0x0afcfc
0afd38  jmpr cc_UC,0x0afdb6
0afd3a  LAB_0afd3a: cmp r13,#0x79
0afd3e  jmpr cc_NE,0x0afd4c
0afd40  mov r4,0xc886
0afd44  mov 0xc64a,r4
0afd48  mov r8,r4
0afd4a  jmpr cc_UC,0x0afd6e
0afd4c  LAB_0afd4c: cmp r13,#0x7a
0afd50  jmpr cc_NE,0x0afd5e
0afd52  mov r4,0xc888
0afd56  mov 0xc64c,r4
0afd5a  mov r8,r4
0afd5c  jmpr cc_UC,0x0afd6e
0afd5e  LAB_0afd5e: cmp r13,#0x7b
0afd62  jmpr cc_NE,0x0afd6e
0afd64  mov r4,0xc88a
0afd68  mov 0xc64e,r4
0afd6c  mov r8,r4
0afd6e  LAB_0afd6e: bclr r9.0x0
0afd70  mov r4,#0x1000
0afd74  and r4,r8
0afd76  cmp r4,#0x0
0afd78  jmpr cc_EQ,0x0afd80
0afd7a  mov r15,0xd18
0afd7e  jmpr cc_UC,0x0afdb6
0afd80  LAB_0afd80: mov r4,#0x2000
0afd84  and r4,r8
0afd86  cmp r4,#0x0
0afd88  jmpr cc_EQ,0x0afd90
0afd8a  mov r15,0xd16
0afd8e  jmpr cc_UC,0x0afdb6
0afd90  LAB_0afd90: mov r14,#0x0
0afd92  LAB_0afd92: mov r4,#0x1
0afd94  shl r4,r14
0afd96  and r4,r8
0afd98  cmp r4,#0x0
0afd9a  jmpr cc_EQ,0x0afdb0
0afd9c  jnb r9.0x0,0x0afda6
0afda0  mov r15,0xd16
0afda4  jmpr cc_UC,0x0afdb0
0afda6  LAB_0afda6: mov r4,r14
0afda8  shl r4,#0x1
0afdaa  mov r15,[r4+#0xd0e]
0afdae  bset r9.0x0
0afdb0  LAB_0afdb0: add r14,#0x1
0afdb2  cmp r14,#0x4
0afdb4  jmpr cc_C,0x0afd92
0afdb6  LAB_0afdb6: mov [r6+#0xc3ea],r15
0afdba  mov r6,[r0+]
0afdbc  mov r7,[r0+]
0afdbe  mov r8,[r0+]
0afdc0  mov r9,[r0+]
0afdc2  rets
*/
