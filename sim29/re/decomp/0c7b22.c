// FUN_0c7b22 @ 0c7b22  (30 bytes)

void FUN_0c7b22(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00fd30;
  if (((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd30, (uVar2 & 0x8000) != 0)) {
    uVar3 = DAT_00e2c0;
    uVar1 = DAT_00d046;
    uVar3 = FUN_097a54(0x741e,uVar3,uVar1);
    DAT_00e253 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c7b22  jb 0xfd30.0x8,0x0c7b3e
0c7b26  jnb 0xfd30.0xf,0x0c7b3e
0c7b2a  mov r12,#0x741e
0c7b2e  movbz r13,0xe2c0
0c7b32  mov r14,0xd046
0c7b36  calls 0x097a54
0c7b3a  movb 0xe253,RL4
0c7b3e  LAB_0c7b3e: rets
*/
