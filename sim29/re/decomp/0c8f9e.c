// FUN_0c8f9e @ 0c8f9e  (24 bytes)

void FUN_0c8f9e(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd50;
  if ((uVar2 & 0x200) == 0) {
    uVar1 = DAT_00f764;
    DAT_00d0e8 = uVar1;
    return;
  }
  uVar1 = DAT_00d0f2;
  DAT_00d0e8 = uVar1;
  return;
}


/* ---- disassembly ----
0c8f9e  jnb 0xfd50.0x9,0x0c8fac
0c8fa2  mov r4,0xd0f2
0c8fa6  mov 0xd0e8,r4
0c8faa  rets
0c8fac  LAB_0c8fac: mov r4,0xf764
0c8fb0  mov 0xd0e8,r4
0c8fb4  rets
*/
