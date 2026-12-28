// FUN_0e794c @ 0e794c  (40 bytes)

void FUN_0e794c(void)

{
  ushort uVar1;
  
  FUN_09acd8((short)&DAT_00e7d6,(short)&UNK_00e7d8);
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    FUN_09acd8((short)&DAT_00e7d7,(short)&UNK_00e7db);
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
      return;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e794c  mov r12,#0xe7d6
0e7950  mov r13,#0xe7d8
0e7954  calls 0x09acd8
0e7958  jb 0xff10.0x6,0x0e796c
0e795c  mov r12,#0xe7d7
0e7960  mov r13,#0xe7db
0e7964  calls 0x09acd8
0e7968  jnb 0xff10.0x6,0x0e7970
0e796c  LAB_0e796c: bset 0xff10.0x6
0e796e  rets
0e7970  LAB_0e7970: bclr 0xff10.0x6
0e7972  rets
*/
