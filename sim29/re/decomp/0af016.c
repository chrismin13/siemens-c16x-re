// obd_fault_info_query @ 0af016  (540 bytes)

/* 34-case switch querying live/cal fault attributes for fault ID via 0x92316, 0xF0CBE & 0xF0CCE..D1
   (jump table 0x922A6) [unused] */

ushort obd_fault_info_query(short param_1,undefined1 param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = *(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000) * 10;
  uVar2 = *(ushort *)((uint3)uVar3 + 0x9231c);
  uVar4 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
  uVar1 = *(ushort *)((uint3)(uVar2 & 0x3fff) + 0xf0000);
  switch(param_2) {
  case 1:
    uVar4 = (ushort)*(byte *)((uint3)(uVar2 + 3 & 0x3fff) + 0xf0000);
    break;
  case 2:
    uVar4 = (ushort)*(byte *)((uint3)(uVar2 + 2 & 0x3fff) + 0xf0000);
    break;
  case 3:
    uVar4 = uVar1 >> 5 & 1;
    break;
  case 4:
    uVar4 = uVar1 >> 6 & 1;
    break;
  case 5:
    uVar4 = uVar1 >> 4 & 1;
    break;
  case 6:
    uVar4 = uVar1 & 0xf;
    break;
  case 7:
    uVar4 = uVar1 >> 8 & 1;
    break;
  case 8:
    uVar4 = uVar1 >> 7 & 1;
    break;
  case 9:
    uVar4 = (ushort)*(byte *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000);
    break;
  case 10:
    uVar4 = (ushort)*(byte *)((uint3)(param_1 + 8U & 0x3fff) + 0xf0000);
    break;
  case 0xb:
    uVar4 = (ushort)*(byte *)((uint3)(param_1 + 7U & 0x3fff) + 0xf0000);
    break;
  case 0xc:
    uVar4 = uVar4 >> 0xc;
    break;
  case 0xd:
    uVar4 = uVar4 >> 1 & 0xf;
    break;
  case 0xe:
    uVar4 = DAT_00cafe;
    break;
  case 0xf:
    uVar4 = uVar4 >> 9 & 1;
    break;
  case 0x10:
    uVar4 = uVar4 >> 8 & 1;
    break;
  case 0x11:
    uVar4 = uVar4 >> 7 & 1;
    break;
  case 0x12:
    uVar4 = uVar4 >> 0xb & 1;
    break;
  case 0x13:
    uVar4 = uVar4 >> 10 & 1;
    break;
  case 0x14:
    uVar4 = uVar4 >> 5 & 1;
    break;
  case 0x15:
    uVar4 = uVar4 >> 6 & 1;
    break;
  case 0x16:
    uVar4 = (ushort)*(byte *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 0x10U & 0x3fff) + 0xf0000
                             );
    break;
  case 0x17:
    uVar4 = (ushort)*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 0x10U &
                                                       0x3fff) + 0xf0000) & 0xf) + 0xf0cbe);
    break;
  case 0x18:
    uVar4 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)uVar3 +
                                                                                   0x9231a) + 0x10U
                                                                        & 0x3fff) + 0xf0000) & 0xf0)
                                              >> 4) << 2) + 0xf0cd1);
    break;
  case 0x19:
    uVar4 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)uVar3 +
                                                                                   0x9231a) + 0x10U
                                                                        & 0x3fff) + 0xf0000) & 0xf0)
                                              >> 4) << 2) + 0xf0cce);
    break;
  case 0x1a:
    uVar4 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)uVar3 +
                                                                                   0x9231a) + 0x10U
                                                                        & 0x3fff) + 0xf0000) & 0xf0)
                                              >> 4) << 2) + 0xf0cd0);
    break;
  case 0x1b:
    uVar4 = (ushort)*(byte *)((uint3)(ushort)(((short)(*(byte *)((uint3)(*(short *)((uint3)uVar3 +
                                                                                   0x9231a) + 0x10U
                                                                        & 0x3fff) + 0xf0000) & 0xf0)
                                              >> 4) << 2) + 0xf0ccf);
    break;
  case 0x1c:
    uVar4 = *(ushort *)((uint3)(*(ushort *)((uint3)uVar3 + 0x9231a) & 0x3fff) + 0xf0000);
    break;
  case 0x1d:
    uVar4 = *(ushort *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 2U & 0x3fff) + 0xf0000);
    break;
  case 0x1e:
    uVar4 = *(ushort *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 4U & 0x3fff) + 0xf0000);
    break;
  case 0x1f:
    uVar4 = *(ushort *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 6U & 0x3fff) + 0xf0000);
    break;
  case 0x20:
    uVar4 = *(ushort *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 8U & 0x3fff) + 0xf0000);
    break;
  case 0x21:
    uVar4 = *(ushort *)((uint3)(*(short *)((uint3)uVar3 + 0x9231a) + 10U & 0x3fff) + 0xf0000);
    break;
  case 0x22:
    uVar4 = (param_1 + 0x3c16) / 10;
    break;
  default:
    uVar4 = 0;
  }
  return uVar4;
}


/* ---- disassembly ----
0af016  mov [-r0],r9
0af018  mov [-r0],r6
0af01a  sub r0,#0x4
0af01c  mov r15,[r12+#0x2]
0af020  mov r6,r15
0af022  shl r6,#0x2
0af024  add r6,r15
0af026  shl r6,#0x1
0af028  mov r9,[r6+#0x631c]
0af02c  mov r4,r12
0af02e  add r4,#0x4
0af030  mov [r0],[r4]
0af032  mov r5,[r9]
0af034  mov [r0+#0x2],r5
0af038  mov r4,r13
0af03a  subb RL4,#0x1
0af03c  cmpb RL4,#0x21
0af040  default: jmpa cc_UGT,0x0af226
0af044  movbz r4,RL4
0af046  shl r4,#0x1
0af048  add r4,#0x62a6
0af04c  mov r4,[r4]
0af04e  switchD: jmpi cc_UC,[r4]
0af050  caseD_1: movb RL4,[r9+#0x3]
0af054  movbz r14,RL4
0af056  jmpa cc_UC,0x0af228
0af05a  caseD_2: movb RL4,[r9+#0x2]
0af05e  movbz r14,RL4
0af060  jmpa cc_UC,0x0af228
0af064  caseD_3: mov r4,[r0+#0x2]
0af068  shr r4,#0x5
0af06a  and r4,#0x1
0af06c  mov r14,r4
0af06e  jmpa cc_UC,0x0af228
0af072  caseD_4: mov r4,[r0+#0x2]
0af076  shr r4,#0x6
0af078  and r4,#0x1
0af07a  mov r14,r4
0af07c  jmpa cc_UC,0x0af228
0af080  caseD_5: mov r4,[r0+#0x2]
0af084  shr r4,#0x4
0af086  and r4,#0x1
0af088  mov r14,r4
0af08a  jmpa cc_UC,0x0af228
0af08e  caseD_6: mov r4,[r0+#0x2]
0af092  and r4,#0xf
0af096  mov r14,r4
0af098  jmpa cc_UC,0x0af228
0af09c  caseD_7: mov r4,[r0+#0x2]
0af0a0  shr r4,#0x8
0af0a2  and r4,#0x1
0af0a4  mov r14,r4
0af0a6  jmpa cc_UC,0x0af228
0af0aa  caseD_8: mov r4,[r0+#0x2]
0af0ae  shr r4,#0x7
0af0b0  and r4,#0x1
0af0b2  mov r14,r4
0af0b4  jmpa cc_UC,0x0af228
0af0b8  caseD_9: movb RL4,[r12+#0x6]
0af0bc  movbz r14,RL4
0af0be  jmpa cc_UC,0x0af228
0af0c2  caseD_a: movb RL4,[r12+#0x8]
0af0c6  movbz r14,RL4
0af0c8  jmpa cc_UC,0x0af228
0af0cc  caseD_b: movb RL4,[r12+#0x7]
0af0d0  movbz r14,RL4
0af0d2  jmpa cc_UC,0x0af228
0af0d6  caseD_c: mov r4,[r0]
0af0d8  shr r4,#0xc
0af0da  and r4,#0xf
0af0de  mov r14,r4
0af0e0  jmpa cc_UC,0x0af228
0af0e4  caseD_d: mov r4,[r0]
0af0e6  shr r4,#0x1
0af0e8  and r4,#0xf
0af0ec  mov r14,r4
0af0ee  jmpa cc_UC,0x0af228
0af0f2  caseD_e: mov r14,0xcafe
0af0f6  jmpa cc_UC,0x0af228
0af0fa  caseD_14: mov r4,[r0]
0af0fc  shr r4,#0x5
0af0fe  and r4,#0x1
0af100  mov r14,r4
0af102  jmpa cc_UC,0x0af228
0af106  caseD_f: mov r4,[r0]
0af108  shr r4,#0x9
0af10a  and r4,#0x1
0af10c  mov r14,r4
0af10e  jmpa cc_UC,0x0af228
0af112  caseD_10: mov r4,[r0]
0af114  shr r4,#0x8
0af116  and r4,#0x1
0af118  mov r14,r4
0af11a  jmpa cc_UC,0x0af228
0af11e  caseD_11: mov r4,[r0]
0af120  shr r4,#0x7
0af122  and r4,#0x1
0af124  mov r14,r4
0af126  jmpa cc_UC,0x0af228
0af12a  caseD_12: mov r4,[r0]
0af12c  shr r4,#0xb
0af12e  and r4,#0x1
0af130  mov r14,r4
0af132  jmpa cc_UC,0x0af228
0af136  caseD_13: mov r4,[r0]
0af138  shr r4,#0xa
0af13a  and r4,#0x1
0af13c  mov r14,r4
0af13e  jmpa cc_UC,0x0af228
0af142  caseD_15: mov r4,[r0]
0af144  shr r4,#0x6
0af146  and r4,#0x1
0af148  mov r14,r4
0af14a  jmpr cc_UC,0x0af228
0af14c  caseD_16: mov r4,[r6+#0x631a]
0af150  movb RL5,[r4+#0x10]
0af154  movbz r14,RL5
0af156  jmpr cc_UC,0x0af228
0af158  caseD_17: mov r4,[r6+#0x631a]
0af15c  movb RL5,[r4+#0x10]
0af160  movbz r4,RL5
0af162  and r4,#0xf
0af166  movb RL5,[r4+#0xcbe]
0af16a  movbz r14,RL5
0af16c  jmpr cc_UC,0x0af228
0af16e  caseD_18: mov r4,[r6+#0x631a]
0af172  movb RL5,[r4+#0x10]
0af176  movbz r4,RL5
0af178  and r4,#0xf0
0af17c  ashr r4,#0x4
0af17e  shl r4,#0x2
0af180  movb RL5,[r4+#0xcd1]
0af184  movbz r14,RL5
0af186  jmpr cc_UC,0x0af228
0af188  caseD_19: mov r4,[r6+#0x631a]
0af18c  movb RL5,[r4+#0x10]
0af190  movbz r4,RL5
0af192  and r4,#0xf0
0af196  ashr r4,#0x4
0af198  shl r4,#0x2
0af19a  movb RL5,[r4+#0xcce]
0af19e  movbz r14,RL5
0af1a0  jmpr cc_UC,0x0af228
0af1a2  caseD_1a: mov r4,[r6+#0x631a]
0af1a6  movb RL5,[r4+#0x10]
0af1aa  movbz r4,RL5
0af1ac  and r4,#0xf0
0af1b0  ashr r4,#0x4
0af1b2  shl r4,#0x2
0af1b4  movb RL5,[r4+#0xcd0]
0af1b8  movbz r14,RL5
0af1ba  jmpr cc_UC,0x0af228
0af1bc  caseD_1b: mov r4,[r6+#0x631a]
0af1c0  movb RL5,[r4+#0x10]
0af1c4  movbz r4,RL5
0af1c6  and r4,#0xf0
0af1ca  ashr r4,#0x4
0af1cc  shl r4,#0x2
0af1ce  movb RL5,[r4+#0xccf]
0af1d2  movbz r14,RL5
0af1d4  jmpr cc_UC,0x0af228
0af1d6  caseD_1c: mov r4,[r6+#0x631a]
0af1da  mov r14,[r4]
0af1dc  jmpr cc_UC,0x0af228
0af1de  caseD_1d: mov r4,[r6+#0x631a]
0af1e2  mov r14,[r4+#0x2]
0af1e6  jmpr cc_UC,0x0af228
0af1e8  caseD_1e: mov r4,[r6+#0x631a]
0af1ec  mov r14,[r4+#0x4]
0af1f0  jmpr cc_UC,0x0af228
0af1f2  caseD_1f: mov r4,[r6+#0x631a]
0af1f6  mov r14,[r4+#0x6]
0af1fa  jmpr cc_UC,0x0af228
0af1fc  caseD_20: mov r4,[r6+#0x631a]
0af200  mov r14,[r4+#0x8]
0af204  jmpr cc_UC,0x0af228
0af206  caseD_21: mov r4,[r6+#0x631a]
0af20a  mov r14,[r4+#0xa]
0af20e  jmpr cc_UC,0x0af228
0af210  caseD_22: mov r14,r12
0af212  mov r4,#0xc3ea
0af216  sub r14,r4
0af218  mov r5,#0xa
0af21a  mov 0xfe0e,r14
0af21e  div r5
0af220  mov r14,0xfe0e
0af224  jmpr cc_UC,0x0af228
0af226  LAB_0af226: mov r14,#0x0
0af228  LAB_0af228: mov r4,r14
0af22a  add r0,#0x4
0af22c  mov r6,[r0+]
0af22e  mov r9,[r0+]
0af230  rets
*/
