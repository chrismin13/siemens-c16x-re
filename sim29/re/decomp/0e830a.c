// FUN_0e830a @ 0e830a  (20 bytes)

void FUN_0e830a(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00fd92;
  if ((uVar1 & 0x80) == 0) {
    uVar2 = DAT_00e3be;
    uVar2 = FUN_09853e(uVar2,1);
    DAT_00e3be = uVar2;
  }
  return;
}


/* ---- disassembly ----
0e830a  jb 0xfd92.0x7,0x0e831c
0e830e  movbz r12,0xe3be
0e8312  mov r13,#0x1
0e8314  calls 0x09853e
0e8318  movb 0xe3be,RL4
0e831c  LAB_0e831c: rets
*/
