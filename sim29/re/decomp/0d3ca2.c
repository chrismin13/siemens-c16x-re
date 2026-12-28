// FUN_0d3ca2 @ 0d3ca2  (48 bytes)

void FUN_0d3ca2(void)

{
  ushort uVar1;
  
  FUN_0c9c4e();
  FUN_0d49d6();
  FUN_0dc790();
  FUN_0d4308();
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    FUN_0d3bba();
    FUN_0d419e();
    FUN_0c9a96();
    FUN_0d40ec();
    FUN_0d399c();
    FUN_0d4366();
  }
  func_0x0001bc();
  return;
}


/* ---- disassembly ----
0d3ca2  calls 0x0c9c4e
0d3ca6  calls 0x0d49d6
0d3caa  calls 0x0dc790
0d3cae  calls 0x0d4308
0d3cb2  jnb 0xfd30.0xf,0x0d3cce
0d3cb6  calls 0x0d3bba
0d3cba  calls 0x0d419e
0d3cbe  calls 0x0c9a96
0d3cc2  calls 0x0d40ec
0d3cc6  calls 0x0d399c
0d3cca  calls 0x0d4366
0d3cce  LAB_0d3cce: trap #0x0001bc
0d3cd0  rets
*/
