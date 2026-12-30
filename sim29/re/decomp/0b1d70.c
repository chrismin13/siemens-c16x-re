// obd_simcond_heal_chk @ 0b1d70  (268 bytes)

/* Evaluate whether similar-conditions DTC R12 may clear/heal using 0x92A6A, 0xC3EE, and 0xF0CD0;
   returns bool in PSW.6 */

void obd_simcond_heal_chk(short param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  bool bVar5;
  bool bVar6;
  byte bVar7;
  ushort uVar8;
  
  uVar8 = 0;
  bVar6 = false;
  bVar5 = true;
  while ((uVar8 < 5 && (!bVar6))) {
    if (*(short *)((uint3)(uVar8 << 2) + 0x92a6c) == param_1) {
      sVar1 = *(short *)((uint3)(uVar8 << 2) + 0x92a6a);
      if ((*(ushort *)
            ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) &
          0x80) == 0) {
        bVar5 = false;
      }
      else {
        bVar7 = obd_slot_find_by_id(param_1);
        uVar2 = sVar1 + 7;
        if ((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 4) == 0) {
          if ((*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar7 * 10)) & 0x80) == 0) {
            uVar3 = sVar1 + 6;
            if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) < 2) {
              *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 0;
              *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                   *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) | 4;
              bVar5 = true;
            }
            else {
              *(char *)((uint3)(uVar3 & 0x3fff) + 0xf0000) =
                   *(char *)((uint3)(uVar3 & 0x3fff) + 0xf0000) + -1;
              bVar5 = false;
            }
          }
          else {
            bVar5 = false;
          }
        }
        else {
          bVar5 = true;
        }
        if (bVar5) {
          if ((*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar7 * 10)) & 0x80) == 0) {
            *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                 *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xfe;
            *(undefined1 *)((uint3)(sVar1 + 9U & 0x3fff) + 0xf0000) = 0;
          }
          else if ((byte)(&UNK_00c3f2)[(ushort)bVar7 * 10] <=
                   *(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)(ushort)(
                                                  param_1 * 10) + 0x9231a) + 0x10U & 0x3fff) +
                                                  0xf0000) & 0xf0) >> 4) << 2) + 0xf0cd0)) {
            *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
                 *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0xfe;
            *(undefined1 *)((uint3)(sVar1 + 9U & 0x3fff) + 0xf0000) = 0;
          }
        }
      }
      bVar6 = true;
    }
    uVar8 = uVar8 + 1;
  }
  uVar4 = PSW;
  uVar8 = PSW;
  PSW = uVar8 & 0xffbf | (ushort)bVar5 << 6;
  return;
}


/* ---- disassembly ----
0b1d70  mov [-r0],r12
0b1d72  mov [-r0],r9
0b1d74  mov [-r0],r8
0b1d76  mov [-r0],r7
0b1d78  mov [-r0],r6
0b1d7a  mov r7,#0x0
0b1d7c  bclr r9.0x1
0b1d7e  bset r9.0x0
0b1d80  jmpa cc_UC,0x0b1e60
0b1d84  LAB_0b1d84: mov r1,r7
0b1d86  shl r1,#0x2
0b1d88  mov r4,[r1+#0x6a6c]
0b1d8c  mov r5,[r0+#0x8]
0b1d90  cmp r4,r5
0b1d92  jmpr cc_NE,0x0b1e5e
0b1d94  mov r8,[r1+#0x6a6a]
0b1d98  mov r4,r5
0b1d9a  shl r4,#0x2
0b1d9c  add r4,r5
0b1d9e  shl r4,#0x1
0b1da0  mov r2,[r4+#0x631c]
0b1da4  mov r4,[r2]
0b1da6  jnb r4.0x7,0x0b1e5a
0b1daa  mov r12,r5
0b1dac  calls 0x0b04e2
0b1db0  movb RL6,RL4
0b1db2  mov r1,r8
0b1db4  add r1,#0x7
0b1db6  movb RL4,[r1]
0b1db8  movbz r4,RL4
0b1dba  and r4,#0x4
0b1dbc  cmp r4,#0x0
0b1dbe  jmpr cc_EQ,0x0b1dc4
0b1dc0  bset r9.0x0
0b1dc2  jmpr cc_UC,0x0b1dfa
0b1dc4  LAB_0b1dc4: movbz r4,RL6
0b1dc6  mov r5,r4
0b1dc8  shl r5,#0x2
0b1dca  add r5,r4
0b1dcc  shl r5,#0x1
0b1dce  mov r4,[r5+#0xc3ee]
0b1dd2  jb r4.0x7,0x0b1df8
0b1dd6  mov r2,r8
0b1dd8  add r2,#0x6
0b1dda  movb RL4,[r2]
0b1ddc  cmpb RL4,#0x1
0b1dde  jmpr cc_ULE,0x0b1dea
0b1de0  movb RL4,[r2]
0b1de2  subb RL4,#0x1
0b1de4  movb [r2],RL4
0b1de6  bclr r9.0x0
0b1de8  jmpr cc_UC,0x0b1dfa
0b1dea  LAB_0b1dea: movb RL4,#0x0
0b1dec  movb [r2],RL4
0b1dee  movb RL4,[r1]
0b1df0  orb RL4,#0x4
0b1df2  movb [r1],RL4
0b1df4  bset r9.0x0
0b1df6  jmpr cc_UC,0x0b1dfa
0b1df8  LAB_0b1df8: bclr r9.0x0
0b1dfa  LAB_0b1dfa: jnb r9.0x0,0x0b1e5c
0b1dfe  movbz r4,RL6
0b1e00  mov r2,r4
0b1e02  shl r2,#0x2
0b1e04  add r2,r4
0b1e06  shl r2,#0x1
0b1e08  mov r4,[r2+#0xc3ee]
0b1e0c  jb r4.0x7,0x0b1e20
0b1e10  movb RL4,[r1]
0b1e12  andb RL4,#0xfe
0b1e16  movb [r1],RL4
0b1e18  movb RL4,#0x0
0b1e1a  movb [r8+#0x9],RL4
0b1e1e  jmpr cc_UC,0x0b1e5c
0b1e20  LAB_0b1e20: movb RL4,[r2+#0xc3f2]
0b1e24  mov r5,[r0+#0x8]
0b1e28  mov r2,r5
0b1e2a  shl r2,#0x2
0b1e2c  add r2,r5
0b1e2e  shl r2,#0x1
0b1e30  mov r3,[r2+#0x631a]
0b1e34  movb RL5,[r3+#0x10]
0b1e38  movbz r5,RL5
0b1e3a  and r5,#0xf0
0b1e3e  ashr r5,#0x4
0b1e40  shl r5,#0x2
0b1e42  movb RL3,[r5+#0xcd0]
0b1e46  cmpb RL4,RL3
0b1e48  jmpr cc_UGT,0x0b1e5c
0b1e4a  movb RL4,[r1]
0b1e4c  andb RL4,#0xfe
0b1e50  movb [r1],RL4
0b1e52  movb RL4,#0x0
0b1e54  movb [r8+#0x9],RL4
0b1e58  jmpr cc_UC,0x0b1e5c
0b1e5a  LAB_0b1e5a: bclr r9.0x0
0b1e5c  LAB_0b1e5c: bset r9.0x1
0b1e5e  LAB_0b1e5e: add r7,#0x1
0b1e60  LAB_0b1e60: cmp r7,#0x5
0b1e62  jmpr cc_NC,0x0b1e6c
0b1e64  jb r9.0x1,0x0b1e6c
0b1e68  jmpa cc_UC,0x0b1d84
0b1e6c  LAB_0b1e6c: bmov 0xff10.0x6,r9.0x0
0b1e70  mov r6,[r0+]
0b1e72  mov r7,[r0+]
0b1e74  mov r8,[r0+]
0b1e76  mov r9,[r0+]
0b1e78  add r0,#0x2
0b1e7a  rets
*/
