// FUN_09feee @ 09feee  (42 bytes)

void FUN_09feee(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar1 = DAT_00fdd4;
  if ((uVar1 & 0x100) != 0) {
    uVar3 = DAT_00c92c;
    uVar3 = FUN_09854e(uVar3,1);
    DAT_00c92c = uVar3;
  }
  uVar1 = DAT_00fd3e;
  if (((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fd30, (uVar1 & 0x200) != 0)) {
    uVar2 = DAT_00e065;
    uVar2 = FUN_09853e(uVar2,1);
    DAT_00e065 = uVar2;
  }
  return;
}


/* ---- disassembly ----
09feee  jnb 0xfdd4.0x8,0x09ff00
09fef2  mov r12,0xc92c
09fef6  mov r13,#0x1
09fef8  calls 0x09854e
09fefc  mov 0xc92c,r4
09ff00  LAB_09ff00: jnb 0xfd3e.0x7,0x09ff16
09ff04  jnb 0xfd30.0x9,0x09ff16
09ff08  movbz r12,0xe065
09ff0c  mov r13,#0x1
09ff0e  calls 0x09853e
09ff12  movb 0xe065,RL4
09ff16  LAB_09ff16: rets
*/
