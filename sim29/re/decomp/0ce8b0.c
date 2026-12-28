// FUN_0ce8b0 @ 0ce8b0  (36 bytes)

void FUN_0ce8b0(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = DAT_00fd86;
    if (((((uVar1 & 8) != 0) || (uVar1 = DAT_00fd50, (uVar1 & 0x100) != 0)) ||
        (uVar1 = DAT_00fd52, (uVar1 & 0x10) != 0)) ||
       ((uVar1 = DAT_00fd5a, (uVar1 & 0x100) != 0 || (uVar1 = DAT_00c946, (uVar1 & 0x10) != 0)))) {
      uVar1 = DAT_00fd5e;
      DAT_00fd5e = uVar1 | 8;
      return;
    }
    uVar1 = DAT_00fd5e;
    DAT_00fd5e = uVar1 & 0xfff7;
  }
  return;
}


/* ---- disassembly ----
0ce8b0  jnb 0xfd30.0xf,0x0ce8d2
0ce8b4  jb 0xfd86.0x3,0x0ce8cc
0ce8b8  jb 0xfd50.0x8,0x0ce8cc
0ce8bc  jb 0xfd52.0x4,0x0ce8cc
0ce8c0  jb 0xfd5a.0x8,0x0ce8cc
0ce8c4  mov r4,0xc946
0ce8c8  jnb r4.0x4,0x0ce8d0
0ce8cc  LAB_0ce8cc: bset 0xfd5e.0x3
0ce8ce  rets
0ce8d0  LAB_0ce8d0: bclr 0xfd5e.0x3
0ce8d2  LAB_0ce8d2: rets
*/
