// FUN_09f37a @ 09f37a  (4 bytes)

void FUN_09f37a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf2;
  DAT_00fdf2 = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
09f37a  bclr 0xfdf2.0x3
09f37c  rets
*/
