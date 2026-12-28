// FUN_0b7bfc @ 0b7bfc  (10 bytes)

void FUN_0b7bfc(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    FUN_0b7c06();
  }
  return;
}


/* ---- disassembly ----
0b7bfc  jnb 0xfd30.0xf,0x0b7c04
0b7c00  calls 0x0b7c06
0b7c04  LAB_0b7c04: rets
*/
