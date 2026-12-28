// FUN_0b7bf2 @ 0b7bf2  (10 bytes)

void FUN_0b7bf2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) == 0) {
    FUN_0b7c06();
  }
  return;
}


/* ---- disassembly ----
0b7bf2  jb 0xfd30.0xf,0x0b7bfa
0b7bf6  calls 0x0b7c06
0b7bfa  LAB_0b7bfa: rets
*/
