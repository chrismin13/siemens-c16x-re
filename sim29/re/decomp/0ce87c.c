// FUN_0ce87c @ 0ce87c  (48 bytes)

void FUN_0ce87c(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = DAT_00fd86;
    if (((((uVar1 & 8) != 0) || (uVar1 = DAT_00fd50, (uVar1 & 0x100) != 0)) ||
        (uVar1 = DAT_00fd52, (uVar1 & 0x10) != 0)) ||
       ((uVar1 = DAT_00fd5a, (uVar1 & 0x100) != 0 || (uVar1 = DAT_00c946, (uVar1 & 0x10) != 0)))) {
      uVar1 = DAT_00fd88;
      if (((uVar1 & 0x4000) == 0) && (uVar1 = DAT_00fdf6, (uVar1 & 0x200) == 0)) {
        uVar1 = DAT_00fd5e;
        DAT_00fd5e = uVar1 & 0xfffb;
        return;
      }
      uVar1 = DAT_00fd5e;
      DAT_00fd5e = uVar1 | 4;
      return;
    }
    uVar1 = DAT_00fd5e;
    DAT_00fd5e = uVar1 & 0xfffb;
  }
  return;
}


/* ---- disassembly ----
0ce87c  jnb 0xfd30.0xf,0x0ce8aa
0ce880  jb 0xfd86.0x3,0x0ce898
0ce884  jb 0xfd50.0x8,0x0ce898
0ce888  jb 0xfd52.0x4,0x0ce898
0ce88c  jb 0xfd5a.0x8,0x0ce898
0ce890  mov r4,0xc946
0ce894  jnb r4.0x4,0x0ce8a8
0ce898  LAB_0ce898: jb 0xfd88.0xe,0x0ce8a0
0ce89c  jnb 0xfdf6.0x9,0x0ce8a4
0ce8a0  LAB_0ce8a0: bset 0xfd5e.0x2
0ce8a2  rets
0ce8a4  LAB_0ce8a4: bclr 0xfd5e.0x2
0ce8a6  rets
0ce8a8  LAB_0ce8a8: bclr 0xfd5e.0x2
0ce8aa  LAB_0ce8aa: rets
*/
