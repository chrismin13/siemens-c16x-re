// FUN_0aa3aa @ 0aa3aa  (6 bytes)

void FUN_0aa3aa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfdff;
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0aa3aa  bclr 0xfd2a.0x9
0aa3ac  bclr 0xfd2a.0xa
0aa3ae  rets
*/
