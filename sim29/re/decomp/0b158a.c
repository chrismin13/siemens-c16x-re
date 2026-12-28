// FUN_0b158a @ 0b158a  (4 bytes)

void FUN_0b158a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd38;
  DAT_00fd38 = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
0b158a  bclr 0xfd38.0x3
0b158c  rets
*/
