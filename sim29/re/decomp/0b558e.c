// FUN_0b558e @ 0b558e  (38 bytes)

void FUN_0b558e(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 auStack_2 [2];
  
  FUN_09aad2((short)&DAT_00d7dd,auStack_2,1);
  bVar1 = DAT_00d7f7;
  DAT_00d7f7 = bVar1 & 0xfd;
  bVar1 = DAT_00d7f8;
  DAT_00d7f8 = bVar1 & 0xfd;
  uVar2 = DAT_00fdec;
  DAT_00fdec = uVar2 & 0xfffd;
  return;
}


/* ---- disassembly ----
0b558e  sub r0,#0x2
0b5590  movb RL4,#0x33
0b5594  movb [r0],RL4
0b5596  mov r12,#0xd7dd
0b559a  mov r13,r0
0b559c  mov r14,#0x1
0b559e  calls 0x09aad2
0b55a2  movb RL4,#0xfd
0b55a6  andb 0xd7f7,RL4
0b55aa  andb 0xd7f8,RL4
0b55ae  bclr 0xfdec.0x1
0b55b0  add r0,#0x2
0b55b2  rets
*/
