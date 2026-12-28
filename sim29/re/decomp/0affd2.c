// FUN_0affd2 @ 0affd2  (24 bytes)

void FUN_0affd2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd58;
  if (((((uVar1 & 0x1000) == 0) && (uVar1 = DAT_00fdf6, (uVar1 & 0x4000) == 0)) &&
      (uVar1 = DAT_00fdf6, (uVar1 & 0x8000) == 0)) && (uVar1 = DAT_00fd5c, (uVar1 & 0x1000) == 0)) {
    uVar1 = DAT_00fd3e;
    DAT_00fd3e = uVar1 & 0x7fff;
    return;
  }
  uVar1 = DAT_00fd3e;
  DAT_00fd3e = uVar1 | 0x8000;
  return;
}


/* ---- disassembly ----
0affd2  jb 0xfd58.0xc,0x0affe2
0affd6  jb 0xfdf6.0xe,0x0affe2
0affda  jb 0xfdf6.0xf,0x0affe2
0affde  jnb 0xfd5c.0xc,0x0affe6
0affe2  LAB_0affe2: bset 0xfd3e.0xf
0affe4  rets
0affe6  LAB_0affe6: bclr 0xfd3e.0xf
0affe8  rets
*/
