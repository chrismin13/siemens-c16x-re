// FUN_0e77e4 @ 0e77e4  (30 bytes)

byte FUN_0e77e4(ushort param_1)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = *(byte *)(uint3)param_1;
  for (cVar2 = '\0'; cVar2 != '\a'; cVar2 = cVar2 + '\x01') {
    param_1 = param_1 + 1;
    bVar1 = bVar1 ^ *(byte *)(uint3)param_1;
  }
  return bVar1;
}


/* ---- disassembly ----
0e77e4  mov [-r0],r7
0e77e6  mov [-r0],r6
0e77e8  movb RL7,#0x0
0e77ea  movb RL6,[r12]
0e77ec  jmpr cc_UC,0x0e77f6
0e77ee  LAB_0e77ee: add r12,#0x1
0e77f0  movb RL4,[r12]
0e77f2  xorb RL6,RL4
0e77f4  addb RL7,#0x1
0e77f6  LAB_0e77f6: cmpb RL7,#0x7
0e77f8  jmpr cc_NE,0x0e77ee
0e77fa  movb RL4,RL6
0e77fc  mov r6,[r0+]
0e77fe  mov r7,[r0+]
0e7800  rets
*/
