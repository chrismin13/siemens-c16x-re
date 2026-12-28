// FUN_0e99ba @ 0e99ba  (16 bytes)

void FUN_0e99ba(void)

{
  ushort uVar1;
  
  FUN_0e7934();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
    return;
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e99ba  calls 0x0e7934
0e99be  jnb 0xff10.0x6,0x0e99c6
0e99c2  bset 0xff10.0x6
0e99c4  rets
0e99c6  LAB_0e99c6: bclr 0xff10.0x6
0e99c8  rets
*/
