// FUN_0e99e8 @ 0e99e8  (26 bytes)

void FUN_0e99e8(void)

{
  ushort uVar1;
  
  FUN_0e7934();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    FUN_0e794c();
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) goto LAB_0e99fc;
  }
  FUN_0e7974();
LAB_0e99fc:
  FUN_0e6698();
  return;
}


/* ---- disassembly ----
0e99e8  calls 0x0e7934
0e99ec  jb 0xff10.0x6,0x0e99f8
0e99f0  calls 0x0e794c
0e99f4  jnb 0xff10.0x6,0x0e99fc
0e99f8  LAB_0e99f8: calls 0x0e7974
0e99fc  LAB_0e99fc: calls 0x0e6698
0e9a00  rets
*/
