// FUN_0b1586 @ 0b1586  (4 bytes)

void FUN_0b1586(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xfffb;
  return;
}


/* ---- disassembly ----
0b1586  bclr 0xfd38.0x2
0b1588  rets
*/
