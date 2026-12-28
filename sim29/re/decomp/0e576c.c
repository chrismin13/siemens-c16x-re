// FUN_0e576c @ 0e576c  (68 bytes)

undefined2 FUN_0e576c(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = 0;
  if (*(short *)(uint3)param_1 != 0) {
    sVar2 = LZCOUNT(*(short *)(uint3)param_1);
  }
  uVar3 = CC7IC;
  CC7IC = uVar3 & 0xffbf;
  if ((char)sVar2 == '\0') {
    DAT_00f576 = DAT_00f576 + -1;
    uVar3 = 0;
    if (DAT_00f576 == '\0') {
      uVar3 = *(ushort *)(uint3)param_1 & *(ushort *)(uint3)(sVar2 * 2 + 0x46f6);
      *(ushort *)(uint3)param_1 = uVar3;
    }
  }
  else {
    uVar3 = *(ushort *)(uint3)param_1 & *(ushort *)(uint3)(sVar2 * 2 + 0x46f6);
    *(ushort *)(uint3)param_1 = uVar3;
  }
  uVar1 = CC7IC;
  CC7IC = uVar1 | 0x40;
  return CONCAT11((char)(uVar3 >> 8),(char)sVar2);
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
