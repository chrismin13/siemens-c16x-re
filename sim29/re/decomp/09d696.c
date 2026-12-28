// FUN_09d696 @ 09d696  (4 bytes)

void FUN_09d696(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
09d696  bclr 0xfdf2.0x0
09d698  rets
*/
