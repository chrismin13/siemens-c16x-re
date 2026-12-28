// FUN_0d8a7a @ 0d8a7a  (64 bytes)

void FUN_0d8a7a(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  
  uVar1 = DAT_00fd30;
  if ((((uVar1 & 0x400) == 0) || (DAT_0022bf != '\0')) ||
     (uVar1 = DAT_00fd28, (uVar1 & 0x2000) == 0)) {
    sVar3 = 0;
  }
  else {
    uVar2 = DAT_00c9f0;
    sVar3 = FUN_097dbc(0x7b22,uVar2);
    sVar3 = sVar3 + -0x8000;
  }
  uVar2 = DAT_00d36e;
  uVar2 = FUN_0985e2(uVar2,sVar3,(ushort)DAT_0018e2 << 8);
  DAT_00d36e = uVar2;
  return;
}


/* ---- disassembly ----
0d8a7a  mov [-r0],r9
0d8a7c  jnb 0xfd30.0xa,0x0d8aa0
0d8a80  movb RL4,0x22bf
0d8a84  cmpb RL4,#0x0
0d8a86  jmpr cc_NE,0x0d8aa0
0d8a88  jnb 0xfd28.0xd,0x0d8aa0
0d8a8c  mov r12,#0x7b22
0d8a90  mov r13,0xc9f0
0d8a94  calls 0x097dbc
0d8a98  mov r9,r4
0d8a9a  add r9,#0x8000
0d8a9e  jmpr cc_UC,0x0d8aa2
0d8aa0  LAB_0d8aa0: mov r9,#0x0
0d8aa2  LAB_0d8aa2: mov r12,0xd36e
0d8aa6  mov r13,r9
0d8aa8  movbz r14,0x18e2
0d8aac  shl r14,#0x8
0d8aae  calls 0x0985e2
0d8ab2  mov 0xd36e,r4
0d8ab6  mov r9,[r0+]
0d8ab8  rets
*/
