// FUN_0b55b4 @ 0b55b4  (46 bytes)

void FUN_0b55b4(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = DAT_00d7dd;
  if ((cVar1 == -0x56) && (bVar2 = DAT_00e39e, DAT_002200 < bVar2)) {
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xfe;
    uVar3 = DAT_00fdec;
    if ((uVar3 & 8) != 0) {
      uVar3 = DAT_00fdec;
      DAT_00fdec = uVar3 & 0xfff7;
      FUN_0e82f0(1);
    }
    FUN_0b558e();
  }
  return;
}


/* ---- disassembly ----
0b55b4  movb RL4,0xd7dd
0b55b8  cmpb RL4,#0xaa
0b55bc  jmpr cc_NE,0x0b55e0
0b55be  movb RL5,0xe39e
0b55c2  cmpb RL5,0x2200
0b55c6  jmpr cc_ULE,0x0b55e0
0b55c8  movb RL3,#0xfe
0b55cc  andb 0xd7f8,RL3
0b55d0  jnb 0xfdec.0x3,0x0b55dc
0b55d4  bclr 0xfdec.0x3
0b55d6  mov r12,#0x1
0b55d8  calls 0x0e82f0
0b55dc  LAB_0b55dc: calls 0x0b558e
0b55e0  LAB_0b55e0: rets
*/
