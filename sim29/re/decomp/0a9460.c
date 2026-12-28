// FUN_0a9460 @ 0a9460  (62 bytes)

void FUN_0a9460(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00d0d8;
  uVar3 = FUN_098116(0x5d96,uVar1);
  uVar2 = DAT_00e26b;
  uVar4 = FUN_0979ca(0x5d9e,uVar2);
  uVar3 = (uVar3 & 0xff) * (uVar4 & 0xff) >> 7;
  if (uVar3 < 0x100) {
    uVar2 = (undefined1)uVar3;
  }
  else {
    uVar2 = 0xff;
  }
  DAT_00e0e6 = uVar2;
  return;
}


/* ---- disassembly ----
0a9460  mov [-r0],r9
0a9462  mov r12,#0x5d96
0a9466  mov r13,0xd0d8
0a946a  calls 0x098116
0a946e  movbz r9,RL4
0a9470  mov r12,#0x5d9e
0a9474  movbz r13,0xe26b
0a9478  calls 0x0979ca
0a947c  movbz r4,RL4
0a947e  mulu r9,r4
0a9480  mov r9,0xfe0e
0a9484  shr r9,#0x7
0a9486  cmp r9,#0xff
0a948a  jmpr cc_ULE,0x0a9494
0a948c  jmpr cc_UC,0x0a948e
0a948e  LAB_0a948e: mov r4,#0xff
0a9492  jmpr cc_UC,0x0a9496
0a9494  LAB_0a9494: mov r4,r9
0a9496  LAB_0a9496: movb 0xe0e6,RL4
0a949a  mov r9,[r0+]
0a949c  rets
*/
