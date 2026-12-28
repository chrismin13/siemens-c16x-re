// FUN_0c9c4e @ 0c9c4e  (30 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c9c4e(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x100) == 0) {
    uVar1 = DAT_00d046;
    uVar2 = FUN_098c20(uVar1,_DAT_001be4);
    DAT_00d102 = uVar2 >> 3;
    return;
  }
  DAT_00d102 = 0;
  return;
}


/* ---- disassembly ----
0c9c4e  jnb 0xfd30.0x8,0x0c9c58
0c9c52  mov 0xd102,0xff1c
0c9c56  rets
0c9c58  LAB_0c9c58: mov r12,0xd046
0c9c5c  mov r13,0x1be4
0c9c60  calls 0x098c20
0c9c64  shr r4,#0x3
0c9c66  mov 0xd102,r4
0c9c6a  rets
*/
