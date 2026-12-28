// FUN_0aca68 @ 0aca68  (4 bytes)

void FUN_0aca68(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2e;
  DAT_00fd2e = uVar1 & 0x7fff;
  return;
}


/* ---- disassembly ----
0aca68  bclr 0xfd2e.0xf
0aca6a  rets
*/
