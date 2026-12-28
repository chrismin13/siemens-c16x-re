// FUN_0a2b54 @ 0a2b54  (124 bytes)

void FUN_0a2b54(void)

{
  char cVar1;
  undefined1 uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd06;
  if ((uVar5 & 0x20) == 0) {
    DAT_00c10e = 3;
    uVar2 = DAT_00c061;
    DAT_00c172 = uVar2;
    uVar2 = DAT_00c05d;
    DAT_00c171 = uVar2;
    DAT_00c170 = 0x7f;
  }
  DAT_00c0f6 = 0xc170;
  DAT_00c0f4 = 0xc170;
  uVar4 = DAT_00c10e;
  DAT_00c0fc = uVar4;
  DAT_00c934 = 0x15;
  DAT_00c936 = 0x19;
  FUN_0e4200((short)&DAT_00c934);
  sVar3 = DAT_00c108;
  if ((((sVar3 != 1) || (cVar1 = DAT_00c05c, cVar1 != '\x01')) ||
      (cVar1 = DAT_00e072, cVar1 != '\0')) || (cVar1 = DAT_00e073, cVar1 == '\x02')) {
    DAT_00f818 = 0x32;
  }
  FUN_0b560e();
  return;
}


/* ---- disassembly ----
0a2b54  jb 0xfd06.0x5,0x0a2b76
0a2b58  mov r4,#0x3
0a2b5a  mov 0xc10e,r4
0a2b5e  movb RL4,0xc061
0a2b62  movb 0xc172,RL4
0a2b66  movb RL5,0xc05d
0a2b6a  movb 0xc171,RL5
0a2b6e  movb RL3,#0x7f
0a2b72  movb 0xc170,RL3
0a2b76  LAB_0a2b76: mov r4,#0xc170
0a2b7a  mov 0xc0f6,r4
0a2b7e  mov 0xc0f4,r4
0a2b82  mov r5,0xc10e
0a2b86  mov 0xc0fc,r5
0a2b8a  movb RL4,#0x15
0a2b8e  movb 0xc934,RL4
0a2b92  movb RL5,#0x19
0a2b96  movb 0xc936,RL5
0a2b9a  mov r12,#0xc934
0a2b9e  calls 0x0e4200
0a2ba2  mov r4,0xc108
0a2ba6  cmp r4,#0x1
0a2ba8  jmpr cc_NE,0x0a2bc2
0a2baa  movbz r5,0xc05c
0a2bae  cmp r5,#0x1
0a2bb0  jmpr cc_NE,0x0a2bc2
0a2bb2  movb RL4,0xe072
0a2bb6  cmpb RL4,#0x0
0a2bb8  jmpr cc_NE,0x0a2bc2
0a2bba  movb RL5,0xe073
0a2bbe  cmpb RL5,#0x2
0a2bc0  jmpr cc_NE,0x0a2bca
0a2bc2  LAB_0a2bc2: mov r4,#0x32
0a2bc6  mov 0xf818,r4
0a2bca  LAB_0a2bca: calls 0x0b560e
0a2bce  rets
*/
