// obd_slot_pick_evict @ 0b0f8a  (474 bytes)

/* Picks lowest-priority DTC slot (0..9) to evict when all 10 slots are full using priority 0xF0CD1,
   healed/pending status & MIL protection; returns slot or 0xFF */

undefined2 obd_slot_pick_evict(short param_1)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  bool bVar5;
  byte bVar6;
  byte bVar7;
  undefined2 unaff_r6;
  undefined2 uVar8;
  undefined2 uVar9;
  undefined2 uVar10;
  byte bVar11;
  byte bVar12;
  undefined2 uVar13;
  undefined2 uVar14;
  undefined2 uVar15;
  byte local_c;
  byte local_b;
  byte local_a;
  
  bVar11 = *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(param_1 *
                                                                                          10) +
                                                                          0x9231a) + 0x10U & 0x3fff)
                                                       + 0xf0000) & 0xf0) >> 4) << 2) + 0xf0cd1);
  local_a = 0;
  bVar1 = 3 < bVar11;
  bVar5 = false;
  uVar13 = 0xff;
  uVar9 = 0xff;
  local_c = 0xff;
  local_b = 0xff;
  bVar7 = 10;
  do {
    bVar7 = bVar7 - 1;
    sVar4 = (ushort)bVar7 * 10;
    uVar3 = sVar4 + 0xc3ec;
    bVar2 = *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(*(short 
                                                  *)((uint3)(uVar3 & 0x3fff) + 0xf0000) * 10) +
                                                  0x9231a) + 0x10U & 0x3fff) + 0xf0000) & 0xf0) >> 4
                                      ) << 2) + 0xf0cd1);
    bVar12 = local_c;
    bVar6 = local_a;
    if ((((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(*(short *)((uint3)(uVar3 &
                                                                                            0x3fff)
                                                                                    + 0xf0000) * 10)
                                                         + 0x9231a) + 0x10U & 0x3fff) + 0xf0000) &
                            0xf) + 0xf0cbe) & 0x10) != 0) &&
        ((*(ushort *)((uint3)(sVar4 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x200) != 0)) &&
       (bVar12 = bVar7, bVar6 = bVar2, bVar2 < local_a)) {
      bVar12 = local_c;
      bVar6 = local_a;
    }
    local_a = bVar6;
    local_c = bVar12;
    if (((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(*(short *)((uint3)(uVar3 & 
                                                  0x3fff) + 0xf0000) * 10) + 0x9231a) + 0x10U &
                                             0x3fff) + 0xf0000) & 0xf) + 0xf0cbe) & 4) != 0) &&
       ((*(ushort *)((uint3)(sVar4 + 0xc3eeU & 0x3fff) + 0xf0000) & 0x80) != 0)) {
      if (bVar5) {
        local_b = 0xff;
      }
      else {
        bVar5 = true;
        local_b = bVar7;
      }
    }
  } while (bVar7 != 0);
  bVar5 = false;
  uVar8 = CONCAT11((char)((ushort)unaff_r6 >> 8),10);
  do {
    bVar2 = (char)uVar8 - 1;
    uVar8 = CONCAT11((char)((ushort)uVar8 >> 8),bVar2);
    bVar7 = *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(*(short 
                                                  *)((uint3)((ushort)bVar2 * 10 + 0xc3ec & 0x3fff) +
                                                    0xf0000) * 10) + 0x9231a) + 0x10U & 0x3fff) +
                                                  0xf0000) & 0xf0) >> 4) << 2) + 0xf0cd1);
    uVar3 = *(ushort *)((uint3)((ushort)bVar2 * 10 + 0xc3ee & 0x3fff) + 0xf0000);
    uVar14 = uVar13;
    if ((!bVar5) && ((uVar3 & 0x100) != 0)) {
      bVar5 = true;
      uVar14 = uVar8;
      bVar11 = bVar7;
    }
    bVar12 = bVar11;
    if (bVar5) {
      uVar13 = uVar14;
      if (((uVar3 & 0x100) != 0) && (uVar13 = uVar8, bVar12 = bVar7, bVar11 <= bVar7)) {
        uVar13 = uVar14;
        bVar12 = bVar11;
      }
    }
    else {
      uVar10 = uVar9;
      uVar15 = uVar14;
      if (bVar7 < bVar11) {
        if ((bVar2 != local_c) && (uVar15 = uVar8, bVar12 = bVar7, bVar2 == local_b)) {
          uVar15 = uVar14;
          bVar12 = bVar11;
        }
      }
      else if (((((bVar1) && (bVar2 != local_c)) && (bVar2 != 0)) &&
               (((uVar3 & 0x200) != 0 && ((uVar3 & 0x80) == 0)))) &&
              ((bVar7 < 6 && (uVar10 = uVar8, (char)uVar9 != -1)))) {
        uVar10 = uVar9;
      }
      uVar9 = uVar10;
      uVar13 = uVar15;
      if ((bVar2 == 0) && (uVar13 = uVar10, (char)uVar15 != -1)) {
        uVar13 = uVar15;
      }
    }
    bVar11 = bVar12;
  } while (bVar2 != 0);
  return uVar13;
}


/* ---- disassembly ----
0b0f8a  mov [-r0],r9
0b0f8c  mov [-r0],r8
0b0f8e  mov [-r0],r7
0b0f90  mov [-r0],r6
0b0f92  sub r0,#0x6
0b0f94  mov r4,r12
0b0f96  shl r4,#0x2
0b0f98  add r4,r12
0b0f9a  shl r4,#0x1
0b0f9c  mov r5,[r4+#0x631a]
0b0fa0  movb RL4,[r5+#0x10]
0b0fa4  movbz r4,RL4
0b0fa6  and r4,#0xf0
0b0faa  ashr r4,#0x4
0b0fac  shl r4,#0x2
0b0fae  movb RL5,[r4+#0xcd1]
0b0fb2  mov r14,r5
0b0fb4  movb RL4,#0x0
0b0fb6  movb [r0+#0x4],RL4
0b0fba  bclr r9.0x0
0b0fbc  bclr r9.0x2
0b0fbe  mov r5,r14
0b0fc0  cmpb RL5,#0x4
0b0fc2  jmpr cc_C,0x0b0fc6
0b0fc4  bset r9.0x2
0b0fc6  LAB_0b0fc6: mov r15,#0xff
0b0fca  mov r8,#0xff
0b0fce  movb RL4,#0xff
0b0fd2  movb [r0+#0x2],RL4
0b0fd6  movb RL5,#0xff
0b0fda  movb [r0+#0x3],RL5
0b0fde  movb RL6,#0xa
0b0fe0  LAB_0b0fe0: subb RL6,#0x1
0b0fe2  mov r13,#0xc3ea
0b0fe6  movbz r4,RL6
0b0fe8  mov r5,r4
0b0fea  shl r5,#0x2
0b0fec  add r5,r4
0b0fee  shl r5,#0x1
0b0ff0  add r13,r5
0b0ff2  mov r1,r13
0b0ff4  add r1,#0x2
0b0ff6  mov r4,[r1]
0b0ff8  mov r5,r4
0b0ffa  shl r5,#0x2
0b0ffc  add r5,r4
0b0ffe  shl r5,#0x1
0b1000  mov r4,[r5+#0x631a]
0b1004  movb RL5,[r4+#0x10]
0b1008  movbz r4,RL5
0b100a  and r4,#0xf0
0b100e  ashr r4,#0x4
0b1010  shl r4,#0x2
0b1012  movb RL7,[r4+#0xcd1]
0b1016  mov r4,r13
0b1018  add r4,#0x4
0b101a  mov [r0],[r4]
0b101c  mov r5,[r1]
0b101e  mov r2,r5
0b1020  shl r2,#0x2
0b1022  add r2,r5
0b1024  shl r2,#0x1
0b1026  mov r5,[r2+#0x631a]
0b102a  movb RL4,[r5+#0x10]
0b102e  movbz r4,RL4
0b1030  and r4,#0xf
0b1034  movb RL5,[r4+#0xcbe]
0b1038  movbz r4,RL5
0b103a  and r4,#0x10
0b103e  cmp r4,#0x0
0b1040  jmpr cc_EQ,0x0b105a
0b1042  mov r4,[r13+#0x4]
0b1046  jnb r4.0x9,0x0b105a
0b104a  movb RL4,[r0+#0x4]
0b104e  cmpb RL7,RL4
0b1050  jmpr cc_C,0x0b105a
0b1052  movb [r0+#0x4],RL7
0b1056  movb [r0+#0x2],RL6
0b105a  LAB_0b105a: mov r4,[r1]
0b105c  mov r5,r4
0b105e  shl r5,#0x2
0b1060  add r5,r4
0b1062  shl r5,#0x1
0b1064  mov r4,[r5+#0x631a]
0b1068  movb RL5,[r4+#0x10]
0b106c  movbz r4,RL5
0b106e  and r4,#0xf
0b1072  movb RL5,[r4+#0xcbe]
0b1076  andb RL5,#0x4
0b1078  cmpb RL5,#0x0
0b107a  jmpr cc_EQ,0x0b1096
0b107c  mov r4,[r0]
0b107e  jnb r4.0x7,0x0b1096
0b1082  jnb r9.0x0,0x0b1090
0b1086  movb RL4,#0xff
0b108a  movb [r0+#0x3],RL4
0b108e  jmpr cc_UC,0x0b1096
0b1090  LAB_0b1090: movb [r0+#0x3],RL6
0b1094  bset r9.0x0
0b1096  LAB_0b1096: cmpb RL6,#0x0
0b1098  jmpr cc_UGT,0x0b0fe0
0b109a  bclr r9.0x1
0b109c  movb RL6,#0xa
0b109e  LAB_0b109e: subb RL6,#0x1
0b10a0  mov r13,#0xc3ea
0b10a4  movbz r4,RL6
0b10a6  mov r5,r4
0b10a8  shl r5,#0x2
0b10aa  add r5,r4
0b10ac  shl r5,#0x1
0b10ae  add r13,r5
0b10b0  mov r4,[r13+#0x2]
0b10b4  mov r5,r4
0b10b6  shl r5,#0x2
0b10b8  add r5,r4
0b10ba  shl r5,#0x1
0b10bc  mov r4,[r5+#0x631a]
0b10c0  movb RL5,[r4+#0x10]
0b10c4  movbz r4,RL5
0b10c6  and r4,#0xf0
0b10ca  ashr r4,#0x4
0b10cc  shl r4,#0x2
0b10ce  movb RL7,[r4+#0xcd1]
0b10d2  mov r4,r13
0b10d4  add r4,#0x4
0b10d6  mov [r0],[r4]
0b10d8  jb r9.0x1,0x0b10e8
0b10dc  mov r5,[r0]
0b10de  jnb r5.0x8,0x0b10e8
0b10e2  bset r9.0x1
0b10e4  mov r14,r7
0b10e6  mov r15,r6
0b10e8  LAB_0b10e8: jb r9.0x1,0x0b1142
0b10ec  mov r4,r14
0b10ee  cmpb RL7,RL4
0b10f0  jmpr cc_NC,0x0b1108
0b10f2  movb RL4,[r0+#0x2]
0b10f6  cmpb RL6,RL4
0b10f8  jmpr cc_EQ,0x0b1132
0b10fa  movb RL5,[r0+#0x3]
0b10fe  cmpb RL6,RL5
0b1100  jmpr cc_EQ,0x0b1132
0b1102  mov r14,r7
0b1104  mov r15,r6
0b1106  jmpr cc_UC,0x0b1132
0b1108  LAB_0b1108: jnb r9.0x2,0x0b1132
0b110c  movb RL4,[r0+#0x2]
0b1110  cmpb RL6,RL4
0b1112  jmpr cc_EQ,0x0b1132
0b1114  cmpb RL6,#0x0
0b1116  jmpr cc_EQ,0x0b1132
0b1118  mov r4,[r0]
0b111a  jnb r4.0x9,0x0b1132
0b111e  mov r5,[r0]
0b1120  jb r5.0x7,0x0b1132
0b1124  cmpb RL7,#0x6
0b1126  jmpr cc_NC,0x0b1132
0b1128  mov r4,r8
0b112a  cmpb RL4,#0xff
0b112e  jmpr cc_NE,0x0b1132
0b1130  mov r8,r6
0b1132  LAB_0b1132: cmpb RL6,#0x0
0b1134  jmpr cc_NE,0x0b1152
0b1136  mov r4,r15
0b1138  cmpb RL4,#0xff
0b113c  jmpr cc_NE,0x0b1152
0b113e  mov r15,r8
0b1140  jmpr cc_UC,0x0b1152
0b1142  LAB_0b1142: mov r4,[r0]
0b1144  jnb r4.0x8,0x0b1152
0b1148  mov r4,r14
0b114a  cmpb RL7,RL4
0b114c  jmpr cc_NC,0x0b1152
0b114e  mov r14,r7
0b1150  mov r15,r6
0b1152  LAB_0b1152: cmpb RL6,#0x0
0b1154  jmpr cc_UGT,0x0b109e
0b1156  mov r4,r15
0b1158  add r0,#0x6
0b115a  mov r6,[r0+]
0b115c  mov r7,[r0+]
0b115e  mov r8,[r0+]
0b1160  mov r9,[r0+]
0b1162  rets
*/
