// can_msgobj_int_ack @ 0e576c  (68 bytes)

/* Pop highest-priority CAN1 MO bit from [R12] via PRIOR with ESFR XP0IC (0xF186) masked; decrements
   MO1 mux counter 0xF576 before clearing bit 0 using mask table 0x906F6 (S75 09954e) */

undefined2 can_msgobj_int_ack(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  sVar3 = 0;
  if (sVar1 != 0) {
    sVar3 = LZCOUNT(sVar1);
  }
  uVar4 = CC7IC;
  CC7IC = uVar4 & 0xffbf;
  if ((char)sVar3 == '\0') {
    DAT_00f576 = DAT_00f576 + -1;
    uVar4 = 0;
    if (DAT_00f576 == '\0') {
      uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) &
              *(ushort *)((uint3)(ushort)(sVar3 << 1) + 0x906f6);
      *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar4;
    }
  }
  else {
    uVar4 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) &
            *(ushort *)((uint3)(ushort)(sVar3 << 1) + 0x906f6);
    *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar4;
  }
  uVar2 = CC7IC;
  CC7IC = uVar2 | 0x40;
  return CONCAT11((char)(uVar4 >> 8),(char)sVar3);
}


/* ---- disassembly ----
0e576c  mov [-r0],r6
0e576e  mov r5,[r12]
0e5770  prior r4,r5
0e5772  movb RL6,RL4
0e5774  extr #0x1
0e5776  bclr 0xff86.0x6
0e5778  cmpb RL6,#0x0
0e577a  jmpr cc_NE,0x0e5798
0e577c  addb 0xf576,0xff1e
0e5780  movb RL4,0xf576
0e5784  cmpb RL4,#0x0
0e5786  jmpr cc_NE,0x0e57a6
0e5788  movbz r4,RL6
0e578a  shl r4,#0x1
0e578c  mov r5,[r4+#0x46f6]
0e5790  mov r4,[r12]
0e5792  and r4,r5
0e5794  mov [r12],r4
0e5796  jmpr cc_UC,0x0e57a6
0e5798  LAB_0e5798: movbz r4,RL6
0e579a  shl r4,#0x1
0e579c  mov r5,[r4+#0x46f6]
0e57a0  mov r4,[r12]
0e57a2  and r4,r5
0e57a4  mov [r12],r4
0e57a6  LAB_0e57a6: extr #0x1
0e57a8  bset 0xff86.0x6
0e57aa  movb RL4,RL6
0e57ac  mov r6,[r0+]
0e57ae  rets
*/
