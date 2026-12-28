// FUN_0d27fa @ 0d27fa  (40 bytes)

void FUN_0d27fa(void)

{
  ushort uVar1;
  
  FUN_0dabe2();
  FUN_0dae54();
  FUN_0d3c3a();
  FUN_0c97f2();
  FUN_0c922a();
  FUN_0c7d9a();
  FUN_0a03b4();
  FUN_0d0008();
  uVar1 = DAT_00fd32;
  DAT_00fd32 = uVar1 | 8;
  FUN_0d5dee();
  return;
}


/* ---- disassembly ----
0d27fa  calls 0x0dabe2
0d27fe  calls 0x0dae54
0d2802  calls 0x0d3c3a
0d2806  calls 0x0c97f2
0d280a  calls 0x0c922a
0d280e  calls 0x0c7d9a
0d2812  calls 0x0a03b4
0d2816  calls 0x0d0008
0d281a  bset 0xfd32.0x3
0d281c  calls 0x0d5dee
0d2820  rets
*/
