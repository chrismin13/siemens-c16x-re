// FUN_0c7d9a @ 0c7d9a  (58 bytes)

void FUN_0c7d9a(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar3 = DAT_00e2c0;
  FUN_0973ea(0x61c,0x3d,uVar3);
  uVar3 = FUN_0975ec(400,0x3f);
  DAT_00e255 = uVar3;
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x100) != 0) {
    uVar1 = DAT_00d0d8;
    DAT_00d05c = uVar1;
  }
  FUN_0c8d38();
  FUN_0c87c4();
  FUN_0c8eee();
  return;
}


/* ---- disassembly ----
0c7d9a  mov r12,#0x61c
0c7d9e  mov r13,#0x3d
0c7da2  movbz r14,0xe2c0
0c7da6  calls 0x0973ea
0c7daa  mov r12,#0x190
0c7dae  mov r13,#0x3f
0c7db2  calls 0x0975ec
0c7db6  movb 0xe255,RL4
0c7dba  jnb 0xfd30.0x8,0x0c7dc6
0c7dbe  mov r4,0xd0d8
0c7dc2  mov 0xd05c,r4
0c7dc6  LAB_0c7dc6: calls 0x0c8d38
0c7dca  calls 0x0c87c4
0c7dce  calls 0x0c8eee
0c7dd2  rets
*/
