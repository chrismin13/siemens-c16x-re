// FUN_0a0008 @ 0a0008  (4 bytes)

void FUN_0a0008(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0a0008  bclr 0xfdf4.0x3
0a000a  rets
*/
