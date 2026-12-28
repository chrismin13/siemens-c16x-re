// FUN_0b5404 @ 0b5404  (38 bytes)

void FUN_0b5404(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00d7f8;
  if ((bVar1 & 1) != 1) {
    DAT_00d7e5 = DAT_001964;
    bVar1 = DAT_00d7f8;
    DAT_00d7f8 = bVar1 | 1;
  }
  uVar2 = DAT_00fdec;
  if ((uVar2 & 8) == 0) {
    uVar2 = DAT_00fdec;
    DAT_00fdec = uVar2 | 8;
    FUN_0e82f0(0);
  }
  return;
}


/* ---- disassembly ----
0b5404  movbz r4,0xd7f8
0b5408  and r4,#0x1
0b540a  cmp r4,#0x1
0b540c  jmpr cc_EQ,0x0b541c
0b540e  movb RL4,0x1964
0b5412  movb 0xd7e5,RL4
0b5416  movb RL5,#0x1
0b5418  orb 0xd7f8,RL5
0b541c  LAB_0b541c: jb 0xfdec.0x3,0x0b5428
0b5420  bset 0xfdec.0x3
0b5422  mov r12,#0x0
0b5424  calls 0x0e82f0
0b5428  LAB_0b5428: rets
*/
