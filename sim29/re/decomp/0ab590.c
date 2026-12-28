// FUN_0ab590 @ 0ab590  (44 bytes)

void FUN_0ab590(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  FUN_09aab2((short)&DAT_00e7a6,(short)&UNK_00e7a7,(short)&UNK_00e7a8,0);
  DAT_00ca3c = 0;
  DAT_00ca3e = 0;
  uVar1 = DAT_00c2b8;
  uVar2 = DAT_00c2ba;
  DAT_00ca4c = uVar1;
  DAT_00ca4e = uVar2;
  return;
}


/* ---- disassembly ----
0ab590  mov r12,#0xe7a6
0ab594  mov r13,#0xe7a7
0ab598  mov r14,#0xe7a8
0ab59c  mov r15,#0x0
0ab59e  calls 0x09aab2
0ab5a2  mov 0xca3c,0xff1c
0ab5a6  mov 0xca3e,0xff1c
0ab5aa  mov r4,0xc2b8
0ab5ae  mov r5,0xc2ba
0ab5b2  mov 0xca4c,r4
0ab5b6  mov 0xca4e,r5
0ab5ba  rets
*/
