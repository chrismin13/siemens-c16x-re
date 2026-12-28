// FUN_09b8f4 @ 09b8f4  (14 bytes)

void FUN_09b8f4(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd0e;
  if (((uVar1 & 0x20) == 0) || (uVar1 = DAT_00fd0e, (uVar1 & 0x40) == 0)) {
    uVar2 = DAT_00fd0e;
    uVar3 = DAT_00fd5a;
    uVar1 = DAT_00fd0e;
    DAT_00fd0e = uVar1 & 0xfdff | ((uVar3 & 0x10) >> 4) << 9;
  }
  return;
}


/* ---- disassembly ----
09b8f4  jnb 0xfd0e.0x5,0x09b8fc
09b8f8  jb 0xfd0e.0x6,0x09b900
09b8fc  LAB_09b8fc: bmov 0xfd0e.0x9,0xfd5a.0x4
09b900  LAB_09b900: rets
*/
