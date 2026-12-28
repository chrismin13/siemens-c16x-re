// FUN_0c8824 @ 0c8824  (32 bytes)

void FUN_0c8824(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = DAT_00d080;
  DAT_00d09a = uVar2;
  uVar1 = DAT_00d082;
  uVar2 = DAT_00d080;
  uVar2 = FUN_0985e2(uVar1,uVar2,(ushort)DAT_0018c9 << 8);
  DAT_00d082 = uVar2;
  return;
}


/* ---- disassembly ----
0c8824  mov r4,0xd080
0c8828  mov 0xd09a,r4
0c882c  mov r12,0xd082
0c8830  mov r13,0xd080
0c8834  movbz r14,0x18c9
0c8838  shl r14,#0x8
0c883a  calls 0x0985e2
0c883e  mov 0xd082,r4
0c8842  rets
*/
