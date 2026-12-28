// FUN_0b5476 @ 0b5476  (88 bytes)

void FUN_0b5476(void)

{
  undefined1 auStack_2 [2];
  
  FUN_09aad2((short)&DAT_00d7dd,auStack_2,1);
  FUN_09aad2((short)&DAT_00d7de,auStack_2,1);
  FUN_09aad2((short)&DAT_00d7df,auStack_2,1);
  FUN_09aad2((short)&DAT_00d7e0,auStack_2,1);
  FUN_09aad2((short)&DAT_00d7e1,auStack_2,1);
  return;
}


/* ---- disassembly ----
0b5476  sub r0,#0x2
0b5478  movb RL4,#0x33
0b547c  movb [r0],RL4
0b547e  mov r12,#0xd7dd
0b5482  mov r13,r0
0b5484  mov r14,#0x1
0b5486  calls 0x09aad2
0b548a  movb [r0],0x1968
0b548e  mov r12,#0xd7de
0b5492  mov r13,r0
0b5494  mov r14,#0x1
0b5496  calls 0x09aad2
0b549a  movb RL4,#0x0
0b549c  movb [r0],RL4
0b549e  mov r12,#0xd7df
0b54a2  mov r13,r0
0b54a4  mov r14,#0x1
0b54a6  calls 0x09aad2
0b54aa  movb RL4,#0x2
0b54ac  movb [r0],RL4
0b54ae  mov r12,#0xd7e0
0b54b2  mov r13,r0
0b54b4  mov r14,#0x1
0b54b6  calls 0x09aad2
0b54ba  movb RL4,#0x0
0b54bc  movb [r0],RL4
0b54be  mov r12,#0xd7e1
0b54c2  mov r13,r0
0b54c4  mov r14,#0x1
0b54c6  calls 0x09aad2
0b54ca  add r0,#0x2
0b54cc  rets
*/
