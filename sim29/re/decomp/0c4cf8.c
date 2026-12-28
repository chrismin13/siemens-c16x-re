// FUN_0c4cf8 @ 0c4cf8  (32 bytes)

void FUN_0c4cf8(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00fd30;
  if ((uVar2 & 0x8000) != 0) {
    uVar2 = DAT_00fd3e;
    if ((uVar2 & 0x40) == 0) {
      DAT_00d020 = 0;
      return;
    }
    uVar1 = DAT_00e30e;
    uVar3 = FUN_09808a(0x7300,uVar1);
    DAT_00d020 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c4cf8  jnb 0xfd30.0xf,0x0c4d16
0c4cfc  jb 0xfd3e.0x6,0x0c4d06
0c4d00  mov 0xd020,0xff1c
0c4d04  rets
0c4d06  LAB_0c4d06: mov r12,#0x7300
0c4d0a  movbz r13,0xe30e
0c4d0e  calls 0x09808a
0c4d12  mov 0xd020,r4
0c4d16  LAB_0c4d16: rets
*/
