// FUN_0d3c3a @ 0d3c3a  (80 bytes)

void FUN_0d3c3a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x100) != 0) {
    FUN_0d15f6();
    FUN_0d14e2();
  }
  FUN_0d3ce2();
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) == 0) {
    FUN_0d3b68();
    FUN_0c9c6c();
    FUN_0c9a96();
    FUN_0d40ec();
    FUN_0d399c();
    FUN_0d4366();
  }
  uVar1 = DAT_00fd74;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = DAT_00fd74;
    DAT_00fd74 = uVar1 | 0x2000;
    FUN_0bfe62();
    FUN_0bff26();
    FUN_0afff6();
  }
  else {
    uVar1 = DAT_00fd74;
    DAT_00fd74 = uVar1 & 0xdfff;
  }
  FUN_0c4cf8();
  FUN_0c4d40();
  FUN_0d3a0e();
  return;
}


/* ---- disassembly ----
0d3c3a  jnb 0xfd30.0x8,0x0d3c46
0d3c3e  calls 0x0d15f6
0d3c42  calls 0x0d14e2
0d3c46  LAB_0d3c46: calls 0x0d3ce2
0d3c4a  jb 0xfd30.0xf,0x0d3c66
0d3c4e  calls 0x0d3b68
0d3c52  calls 0x0c9c6c
0d3c56  calls 0x0c9a96
0d3c5a  calls 0x0d40ec
0d3c5e  calls 0x0d399c
0d3c62  calls 0x0d4366
0d3c66  LAB_0d3c66: jb 0xfd74.0xd,0x0d3c7a
0d3c6a  bset 0xfd74.0xd
0d3c6c  calls 0x0bfe62
0d3c70  calls 0x0bff26
0d3c74  calls 0x0afff6
0d3c78  jmpr cc_UC,0x0d3c7c
0d3c7a  LAB_0d3c7a: bclr 0xfd74.0xd
0d3c7c  LAB_0d3c7c: calls 0x0c4cf8
0d3c80  calls 0x0c4d40
0d3c84  calls 0x0d3a0e
0d3c88  rets
*/
