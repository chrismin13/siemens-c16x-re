// FUN_0d63ae @ 0d63ae  (30 bytes)

void FUN_0d63ae(void)

{
  ushort uVar1;
  
  FUN_09aab2((short)&DAT_00e7c6,(short)&UNK_00e7c7,(short)&UNK_00e7c8,0);
  uVar1 = DAT_00fd7c;
  DAT_00fd7c = uVar1 | 0x100;
  uVar1 = DAT_00fd7c;
  DAT_00fd7c = uVar1 & 0xffbf;
  uVar1 = DAT_00fd7c;
  DAT_00fd7c = uVar1 & 0xffdf;
  uVar1 = DAT_00fd7c;
  DAT_00fd7c = uVar1 & 0xffef;
  uVar1 = DAT_00fd7c;
  DAT_00fd7c = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0d63ae  mov r12,#0xe7c6
0d63b2  mov r13,#0xe7c7
0d63b6  mov r14,#0xe7c8
0d63ba  mov r15,#0x0
0d63bc  calls 0x09aab2
0d63c0  bset 0xfd7c.0x8
0d63c2  bclr 0xfd7c.0x6
0d63c4  bclr 0xfd7c.0x5
0d63c6  bclr 0xfd7c.0x4
0d63c8  bclr 0xfd7c.0x7
0d63ca  rets
*/
