// FUN_0e99b6 @ 0e99b6  (4 bytes)

void FUN_0e99b6(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0e99b6  bclr 0xff10.0x6
0e99b8  rets
*/
