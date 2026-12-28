// FUN_0d273e @ 0d273e  (30 bytes)

void FUN_0d273e(void)

{
  ushort uVar1;
  
  FUN_0d3a4a();
  uVar1 = DAT_00fd74;
  if ((uVar1 & 0x40) == 0) {
    FUN_0c7c3e();
  }
  FUN_0cb64e();
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    FUN_0b7d40();
  }
  FUN_0b7bfc();
  return;
}


/* ---- disassembly ----
0d273e  calls 0x0d3a4a
0d2742  jb 0xfd74.0x6,0x0d274a
0d2746  calls 0x0c7c3e
0d274a  LAB_0d274a: calls 0x0cb64e
0d274e  jnb 0xfd30.0xf,0x0d2756
0d2752  calls 0x0b7d40
0d2756  LAB_0d2756: calls 0x0b7bfc
0d275a  rets
*/
