// FUN_0d5e50 @ 0d5e50  (76 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d5e50(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdf8;
  DAT_00fdf8 = uVar1 | 0x20;
  FUN_09aa3e((short)&DAT_00e784,_DAT_00211c);
  FUN_09aa3e((short)&DAT_00e786,_DAT_00211e);
  FUN_09aa3e((short)&DAT_00e780,_DAT_00211c);
  FUN_09aa3e((short)&DAT_00e782,_DAT_00211e);
  FUN_09aa3e((short)&DAT_00e788,_DAT_002130);
  FUN_09aa3e((short)&DAT_00e78a,_DAT_002132);
  return;
}


/* ---- disassembly ----
0d5e50  bset 0xfdf8.0x5
0d5e52  mov r12,#0xe784
0d5e56  mov r13,0x211c
0d5e5a  calls 0x09aa3e
0d5e5e  mov r12,#0xe786
0d5e62  mov r13,0x211e
0d5e66  calls 0x09aa3e
0d5e6a  mov r12,#0xe780
0d5e6e  mov r13,0x211c
0d5e72  calls 0x09aa3e
0d5e76  mov r12,#0xe782
0d5e7a  mov r13,0x211e
0d5e7e  calls 0x09aa3e
0d5e82  mov r12,#0xe788
0d5e86  mov r13,0x2130
0d5e8a  calls 0x09aa3e
0d5e8e  mov r12,#0xe78a
0d5e92  mov r13,0x2132
0d5e96  calls 0x09aa3e
0d5e9a  rets
*/
