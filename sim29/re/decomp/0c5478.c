// FUN_0c5478 @ 0c5478  (6 bytes)

void FUN_0c5478(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd4a;
  DAT_00fd4a = uVar1 & 0xff7f;
  uVar1 = DAT_00fdae;
  DAT_00fdae = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0c5478  bclr 0xfd4a.0x7
0c547a  bclr 0xfdae.0x5
0c547c  rets
*/
