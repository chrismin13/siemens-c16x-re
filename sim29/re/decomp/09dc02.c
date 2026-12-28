// FUN_09dc02 @ 09dc02  (6 bytes)

void FUN_09dc02(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd1a;
  uVar3 = DAT_00fdf2;
  uVar2 = DAT_00fd1a;
  DAT_00fd1a = uVar2 & 0xfffb | ((uVar3 & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
09dc02  bmov 0xfd1a.0x2,0xfdf2.0x1
09dc06  rets
*/
