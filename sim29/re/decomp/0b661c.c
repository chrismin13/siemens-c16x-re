// FUN_0b661c @ 0b661c  (106 bytes)

void FUN_0b661c(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdfe;
  if ((uVar2 & 0x20) != 0) {
    uVar2 = DAT_00fdfe;
    if ((uVar2 & 0x20) != 0) {
      uVar2 = DAT_00fdfe;
      DAT_00fdfe = uVar2 & 0xffdf;
      DAT_00e7b0 = 1;
      DAT_00e7b1 = 2;
      FUN_0e82f0(1);
    }
    DAT_00d7fe = DAT_001a9e;
  }
  cVar1 = DAT_00e7a9;
  if ((cVar1 == '\x7f') || (uVar2 = DAT_00fdfe, (char)((uVar2 & 0x40) >> 6) == '\x01')) {
    uVar2 = DAT_00fdfe;
    DAT_00fdfe = uVar2 | 0x40;
    DAT_00e7b2 = 2;
    DAT_00e7b3 = 3;
    uVar2 = DAT_00fdfe;
    DAT_00fdfe = uVar2 | 8;
    DAT_00e7ac = 2;
    DAT_00e7ad = 3;
    cVar1 = DAT_00d7d0;
    if (cVar1 == '\x01') {
      FUN_0b4b5e();
      FUN_0a4ecc(0x18);
    }
  }
  return;
}


/* ---- disassembly ----
0b661c  jnb 0xfdfe.0x5,0x0b6640
0b6620  jnb 0xfdfe.0x5,0x0b6638
0b6624  bclr 0xfdfe.0x5
0b6626  movb RL4,#0x1
0b6628  movb 0xe7b0,RL4
0b662c  movb RL5,#0x2
0b662e  movb 0xe7b1,RL5
0b6632  mov r12,#0x1
0b6634  calls 0x0e82f0
0b6638  LAB_0b6638: movb RL4,0x1a9e
0b663c  movb 0xd7fe,RL4
0b6640  LAB_0b6640: movb RL4,0xe7a9
0b6644  cmpb RL4,#0x7f
0b6648  jmpr cc_EQ,0x0b6654
0b664a  movb RL5,#0x0
0b664c  bmov r5.0x0,0xfdfe.0x6
0b6650  cmpb RL5,#0x1
0b6652  jmpr cc_NE,0x0b6684
0b6654  LAB_0b6654: bset 0xfdfe.0x6
0b6656  movb RL4,#0x2
0b6658  movb 0xe7b2,RL4
0b665c  movb RL5,#0x3
0b665e  movb 0xe7b3,RL5
0b6662  bset 0xfdfe.0x3
0b6664  movb RL3,#0x2
0b6666  movb 0xe7ac,RL3
0b666a  movb RL2,#0x3
0b666c  movb 0xe7ad,RL2
0b6670  movb RL1,0xd7d0
0b6674  cmpb RL1,#0x1
0b6676  jmpr cc_NE,0x0b6684
0b6678  calls 0x0b4b5e
0b667c  mov r12,#0x18
0b6680  calls 0x0a4ecc
0b6684  LAB_0b6684: rets
*/
