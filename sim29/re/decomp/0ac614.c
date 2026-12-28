// FUN_0ac614 @ 0ac614  (34 bytes)

void FUN_0ac614(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00d0d8;
  uVar1 = FUN_097dbc(0x5f9e,uVar1);
  DAT_00ca66 = uVar1;
  uVar1 = DAT_00d0d8;
  uVar1 = FUN_097dbc(0x5fa6,uVar1);
  DAT_00ca68 = uVar1;
  return;
}


/* ---- disassembly ----
0ac614  mov r12,#0x5f9e
0ac618  mov r13,0xd0d8
0ac61c  calls 0x097dbc
0ac620  mov 0xca66,r4
0ac624  mov r12,#0x5fa6
0ac628  mov r13,0xd0d8
0ac62c  calls 0x097dbc
0ac630  mov 0xca68,r4
0ac634  rets
*/
