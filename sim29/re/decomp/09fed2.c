// FUN_09fed2 @ 09fed2  (8 bytes)

void FUN_09fed2(void)

{
  ushort uVar1;
  
  DAT_00c2b0 = 0;
  uVar1 = DAT_00fdf4;
  DAT_00fdf4 = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09fed2  mov 0xc2b0,0xff1c
09fed6  bclr 0xfdf4.0x4
09fed8  rets
*/
