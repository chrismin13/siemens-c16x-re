// FUN_0aa5e4 @ 0aa5e4  (8 bytes)

void FUN_0aa5e4(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd2a;
  DAT_00fd2a = uVar1 & 0xfffd;
  DAT_00c9fe = 0;
  return;
}


/* ---- disassembly ----
0aa5e4  bclr 0xfd2a.0x1
0aa5e6  mov 0xc9fe,0xff1c
0aa5ea  rets
*/
