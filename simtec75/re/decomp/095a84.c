// io_odrvB_cfg_check1 @ 095a84  (148 bytes)

/* Same as 094e96 for chip B: compares three configuration bytes with F97E/F980. Only effective at
   start-up (094ff2) */

ushort io_odrvB_cfg_check1(ushort param_1,ushort param_2,ushort param_3)

{
  byte bVar1;
  
  bVar1 = (byte)param_3;
  return ((short)(param_3 & 0x80) >> 1 | (short)(param_3 & 0x40) >> 2 | (short)(param_3 & 0x20) >> 3
          | (short)(param_3 & 0x10) >> 4 | (param_2 & 0x55) << 8 |
         (ushort)(byte)((bVar1 & 8) << 3 | (bVar1 & 4) << 2 | (bVar1 & 2) << 1 | bVar1 & 1) << 1 |
         (param_1 & 0x55) << 9) ^ DAT_00f97e |
         ((param_2 & 0xaa) << 7 | (param_1 & 0xaa) << 8) ^ DAT_00f980;
}


/* ---- disassembly ----
095a84  mov r1,r14
095a86  mov r2,r13
095a88  movb RL3,RL1
095a8a  andb RL3,#0x8
095a8e  movbz r3,RL3
095a90  shl r3,#0x3
095a92  movb RL4,RL1
095a94  andb RL4,#0x4
095a96  movbz r4,RL4
095a98  shl r4,#0x2
095a9a  orb RL3,RL4
095a9c  movb RL4,RL1
095a9e  andb RL4,#0x2
095aa0  movbz r4,RL4
095aa2  shl r4,#0x1
095aa4  orb RL3,RL4
095aa6  movb RL4,RL1
095aa8  andb RL4,#0x1
095aaa  orb RL3,RL4
095aac  movb RL4,RL1
095aae  and r4,#0x80
095ab2  ashr r4,#0x1
095ab4  movb RL5,RL1
095ab6  and r5,#0x40
095aba  ashr r5,#0x2
095abc  or r4,r5
095abe  movb RL5,RL1
095ac0  and r5,#0x20
095ac4  ashr r5,#0x3
095ac6  or r4,r5
095ac8  and r1,#0x10
095acc  ashr r1,#0x4
095ace  or r4,r1
095ad0  movb RL1,RL4
095ad2  movbz r14,RL2
095ad4  shl r14,#0x8
095ad6  movbz r13,RL1
095ad8  or r13,r14
095ada  and r13,#0x5555
095ade  movbz r14,RL3
095ae0  shl r14,#0x1
095ae2  mov r1,r12
095ae4  movbz r15,RL1
095ae6  shl r15,#0x9
095ae8  or r14,r15
095aea  and r14,#0xaaaa
095aee  or r13,r14
095af0  movbz r14,RL2
095af2  shl r14,#0x7
095af4  and r14,#0x5555
095af8  mov r1,r12
095afa  movbz r15,RL1
095afc  shl r15,#0x8
095afe  and r15,#0xaaaa
095b02  or r14,r15
095b04  mov r12,r14
095b06  mov r14,0xf97e
095b0a  xor r13,r14
095b0c  mov r14,0xf980
095b10  xor r12,r14
095b12  mov r4,r13
095b14  or r4,r12
095b16  rets
*/
