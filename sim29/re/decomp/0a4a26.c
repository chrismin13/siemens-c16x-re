// ccp_daq_list_send @ 0a4a26  (166 bytes)

/* Sends pending ODTs for CCP DAQ list R12 (0..5) via can2_daq_queue_send 0e3f5c using DPP2 state
   array 0xBF38 (8B/list) and ROM table 0x91C6A; returns 1 when complete, 0 if partial */

undefined2 ccp_daq_list_send(byte param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  if (param_1 < 6) {
    sVar2 = (ushort)param_1 * 8;
    if (*(char *)((uint3)(sVar2 + 0xbf38U & 0x3fff) + 0xf0000) == '\x01') {
      sVar1 = ((ushort)*(byte *)((uint3)(sVar2 + 0xbf39U & 0x3fff) + 0xf0000) -
              (ushort)*(byte *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000)) + 1;
      uVar3 = can2_daq_queue_send(*(short *)((uint3)((ushort)param_1 * 6) + 0x91c6a) +
                                  (ushort)*(byte *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000) *
                                  0x10,param_1,sVar1);
      sVar1 = sVar1 - (uVar3 & 0xff);
      if ((ushort)*(byte *)((uint3)(sVar2 + 0xbf39U & 0x3fff) + 0xf0000) <
          (ushort)*(byte *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000) + sVar1) {
        *(undefined1 *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000) = 0;
        uVar4 = 1;
      }
      else {
        *(char *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(sVar2 + 0xbf3aU & 0x3fff) + 0xf0000) + (char)sVar1;
        uVar4 = 0;
      }
    }
    else {
      uVar4 = 1;
    }
  }
  else {
    uVar4 = 1;
  }
  return uVar4;
}


/* ---- disassembly ----
0a4a26  mov [-r0],r12
0a4a28  mov [-r0],r9
0a4a2a  mov [-r0],r8
0a4a2c  mov [-r0],r7
0a4a2e  mov [-r0],r6
0a4a30  mov r4,r12
0a4a32  movbz r4,RL4
0a4a34  cmp r4,#0x6
0a4a36  jmpr cc_SGE,0x0a4abc
0a4a38  mov r9,#0xbf38
0a4a3c  mov r4,r12
0a4a3e  movbz r4,RL4
0a4a40  shl r4,#0x3
0a4a42  add r9,r4
0a4a44  movb RL4,[r9]
0a4a46  cmpb RL4,#0x1
0a4a48  jmpr cc_NE,0x0a4ab8
0a4a4a  mov r4,r12
0a4a4c  movbz r4,RL4
0a4a4e  mov r5,r4
0a4a50  shl r5,#0x2
0a4a52  sub r5,r4
0a4a54  shl r5,#0x1
0a4a56  mov r6,[r5+#0x5c6a]
0a4a5a  mov r4,r9
0a4a5c  add r4,#0x2
0a4a5e  movb RL5,[r4]
0a4a60  movbz r4,RL5
0a4a62  shl r4,#0x4
0a4a64  add r6,r4
0a4a66  mov r4,r9
0a4a68  add r4,#0x1
0a4a6a  movb RL5,[r4]
0a4a6c  movbz r7,RL5
0a4a6e  movb RL4,[r9+#0x2]
0a4a72  movbz r4,RL4
0a4a74  sub r7,r4
0a4a76  add r7,#0x1
0a4a78  mov r12,r6
0a4a7a  movb RL4,[r0+#0x8]
0a4a7e  movbz r13,RL4
0a4a80  mov r14,r7
0a4a82  calls 0x0e3f5c
0a4a86  movbz r4,RL4
0a4a88  mov r8,r7
0a4a8a  sub r8,r4
0a4a8c  movb RL4,[r9+#0x1]
0a4a90  movbz r4,RL4
0a4a92  movb RL5,[r9+#0x2]
0a4a96  movbz r5,RL5
0a4a98  add r5,r8
0a4a9a  cmp r4,r5
0a4a9c  jmpr cc_NC,0x0a4aa8
0a4a9e  movb RL4,#0x0
0a4aa0  movb [r9+#0x2],RL4
0a4aa4  mov r8,#0x1
0a4aa6  jmpr cc_UC,0x0a4abe
0a4aa8  LAB_0a4aa8: mov r4,r8
0a4aaa  mov r5,r9
0a4aac  add r5,#0x2
0a4aae  movb RL3,[r5]
0a4ab0  addb RL3,RL4
0a4ab2  movb [r5],RL3
0a4ab4  mov r8,#0x0
0a4ab6  jmpr cc_UC,0x0a4abe
0a4ab8  LAB_0a4ab8: mov r8,#0x1
0a4aba  jmpr cc_UC,0x0a4abe
0a4abc  LAB_0a4abc: mov r8,#0x1
0a4abe  LAB_0a4abe: mov r4,r8
0a4ac0  mov r6,[r0+]
0a4ac2  mov r7,[r0+]
0a4ac4  mov r8,[r0+]
0a4ac6  mov r9,[r0+]
0a4ac8  add r0,#0x2
0a4aca  rets
*/
