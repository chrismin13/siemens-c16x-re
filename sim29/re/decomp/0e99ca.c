// FUN_0e99ca @ 0e99ca  (4 bytes)

void FUN_0e99ca(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0e99ca  bclr 0xff10.0x6
0e99cc  rets
*/
