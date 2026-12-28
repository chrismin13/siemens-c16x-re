// FUN_0b0c08 @ 0b0c08  (8 bytes)

void FUN_0b0c08(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xff7f;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xfeff;
  uVar1 = DAT_00fd36;
  DAT_00fd36 = uVar1 & 0xfdff;
  return;
}


/* ---- disassembly ----
0b0c08  bclr 0xfd36.0x7
0b0c0a  bclr 0xfd36.0x8
0b0c0c  bclr 0xfd36.0x9
0b0c0e  rets
*/
