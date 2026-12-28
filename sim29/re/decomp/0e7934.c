// FUN_0e7934 @ 0e7934  (24 bytes)

void FUN_0e7934(void)

{
  ushort uVar1;
  
  FUN_09acd8((short)&UNK_00e7d9,(short)&UNK_00e7da);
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
0e7934  mov r12,#0xe7d9
0e7938  mov r13,#0xe7da
0e793c  calls 0x09acd8
0e7940  jnb 0xff10.0x6,0x0e7948
0e7944  bset 0xff10.0x6
0e7946  rets
0e7948  LAB_0e7948: bclr 0xff10.0x6
0e794a  rets
*/
