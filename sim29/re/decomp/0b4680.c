// FUN_0b4680 @ 0b4680  (36 bytes)

void FUN_0b4680(void)

{
  ushort uVar1;
  
  FUN_09aab2((short)&DAT_00e7a9,(short)&UNK_00e7aa,(short)&UNK_00e7ab,0);
  uVar1 = DAT_00d7c8;
  DAT_00d7c8 = uVar1 | 1;
  uVar1 = DAT_00fdec;
  DAT_00fdec = uVar1 | 0x800;
  DAT_00d7fc = 0;
  FUN_0b5b86();
  return;
}


/* ---- disassembly ----
0b4680  mov r12,#0xe7a9
0b4684  mov r13,#0xe7aa
0b4688  mov r14,#0xe7ab
0b468c  mov r15,#0x0
0b468e  calls 0x09aab2
0b4692  mov r4,#0x1
0b4694  or 0xd7c8,r4
0b4698  bset 0xfdec.0xb
0b469a  movb 0xd7fc,0xff1c
0b469e  calls 0x0b5b86
0b46a2  rets
*/
