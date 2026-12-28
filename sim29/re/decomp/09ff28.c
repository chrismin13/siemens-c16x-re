// FUN_09ff28 @ 09ff28  (4 bytes)

void FUN_09ff28(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd20;
  DAT_00fd20 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
09ff28  bclr 0xfd20.0x5
09ff2a  rets
*/
