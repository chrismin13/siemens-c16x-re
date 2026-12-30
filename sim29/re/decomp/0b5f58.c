// imm_outcode_mix @ 0b5f58  (196 bytes)

/* 3-byte bit-permutation / mixing transform writing 0xD7FB/0xD7FA/0xD7F9 */

void imm_outcode_mix(ushort param_1,ushort param_2,byte param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = ~((byte)((param_1 & 0xf) << 1) | (byte)param_2 & 0xe0 |
           (byte)((short)(param_3 & 0x80) >> 7)) + 1;
  bVar2 = ~((byte)param_1 & 0x30 | (byte)((short)(param_2 & 0x1e) >> 1) | (param_3 & 0x60) << 1) + 1
  ;
  bVar3 = ~((byte)((short)(param_1 & 0xc0) >> 1) | (byte)((param_2 & 1) << 7) | param_3 & 0x1f) + 1;
  DAT_00d7fb = bVar3 >> 3 | bVar2 * ' ';
  DAT_00d7fa = bVar2 >> 3 | bVar1 * ' ';
  DAT_00d7f9 = bVar1 >> 3 | bVar3 * ' ';
  return;
}


/* ---- disassembly ----
0b5f58  mov [-r0],r8
0b5f5a  mov [-r0],r7
0b5f5c  mov [-r0],r6
0b5f5e  mov r4,r12
0b5f60  movbz r4,RL4
0b5f62  and r4,#0xf
0b5f66  shl r4,#0x1
0b5f68  mov r5,r13
0b5f6a  movbz r5,RL5
0b5f6c  and r5,#0xe0
0b5f70  or r4,r5
0b5f72  mov r5,r14
0b5f74  movbz r5,RL5
0b5f76  and r5,#0x80
0b5f7a  ashr r5,#0x7
0b5f7c  or r4,r5
0b5f7e  movb RL6,RL4
0b5f80  mov r4,r12
0b5f82  movbz r4,RL4
0b5f84  and r4,#0x30
0b5f88  mov r5,r13
0b5f8a  movbz r5,RL5
0b5f8c  and r5,#0x1e
0b5f90  ashr r5,#0x1
0b5f92  or r4,r5
0b5f94  mov r5,r14
0b5f96  movbz r5,RL5
0b5f98  and r5,#0x60
0b5f9c  shl r5,#0x1
0b5f9e  or r4,r5
0b5fa0  movb RL7,RL4
0b5fa2  mov r4,r12
0b5fa4  movbz r4,RL4
0b5fa6  and r4,#0xc0
0b5faa  ashr r4,#0x1
0b5fac  mov r5,r13
0b5fae  movbz r5,RL5
0b5fb0  and r5,#0x1
0b5fb2  shl r5,#0x7
0b5fb4  or r4,r5
0b5fb6  mov r5,r14
0b5fb8  movbz r5,RL5
0b5fba  and r5,#0x1f
0b5fbe  or r4,r5
0b5fc0  mov r15,r4
0b5fc2  movb RL4,RL6
0b5fc4  cplb RL4
0b5fc6  addb RL4,#0x1
0b5fc8  movb RL6,RL4
0b5fca  movb RL4,RL7
0b5fcc  cplb RL4
0b5fce  addb RL4,#0x1
0b5fd0  movb RL7,RL4
0b5fd2  mov r4,r15
0b5fd4  cplb RL4
0b5fd6  addb RL4,#0x1
0b5fd8  mov r15,r4
0b5fda  mov r8,r6
0b5fdc  movbz r4,RL6
0b5fde  shr r4,#0x3
0b5fe0  mov r5,r15
0b5fe2  movbz r5,RL5
0b5fe4  shl r5,#0x5
0b5fe6  orb RL4,RL5
0b5fe8  movb RL6,RL4
0b5fea  mov r4,r15
0b5fec  movbz r4,RL4
0b5fee  shr r4,#0x3
0b5ff0  movbz r5,RL7
0b5ff2  shl r5,#0x5
0b5ff4  orb RL4,RL5
0b5ff6  mov r15,r4
0b5ff8  movbz r4,RL7
0b5ffa  shr r4,#0x3
0b5ffc  mov r5,r8
0b5ffe  movbz r5,RL5
0b6000  shl r5,#0x5
0b6002  orb RL4,RL5
0b6004  movb RL7,RL4
0b6006  mov r4,r15
0b6008  movb 0xd7fb,RL4
0b600c  movb 0xd7fa,RL7
0b6010  movb 0xd7f9,RL6
0b6014  mov r6,[r0+]
0b6016  mov r7,[r0+]
0b6018  mov r8,[r0+]
0b601a  rets
*/
