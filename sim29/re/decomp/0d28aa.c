// FUN_0d28aa @ 0d28aa  (50 bytes)

void FUN_0d28aa(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) == 0) {
    FUN_0b7d40();
  }
  FUN_0d03d4();
  FUN_0d04d4();
  FUN_09c7b2();
  FUN_09c6c4();
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x100) != 0) {
    FUN_0b412e();
  }
  FUN_0da416();
  FUN_0d230c();
  FUN_0d8e4c();
  FUN_0b7bf2();
  return;
}


/* ---- disassembly ----
0d28aa  jb 0xfd30.0xf,0x0d28b2
0d28ae  calls 0x0b7d40
0d28b2  LAB_0d28b2: calls 0x0d03d4
0d28b6  calls 0x0d04d4
0d28ba  calls 0x09c7b2
0d28be  calls 0x09c6c4
0d28c2  jnb 0xfd30.0x8,0x0d28ca
0d28c6  calls 0x0b412e
0d28ca  LAB_0d28ca: calls 0x0da416
0d28ce  calls 0x0d230c
0d28d2  calls 0x0d8e4c
0d28d6  calls 0x0b7bf2
0d28da  rets
*/
