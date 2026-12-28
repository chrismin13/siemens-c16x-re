// FUN_0a09de @ 0a09de  (4 bytes)

void FUN_0a09de(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0a09de  bset 0xfdf4.0x6
0a09e0  rets
*/
