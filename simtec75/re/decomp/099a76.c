// sys_pair8_check @ 099a76  (22 bytes)

/* PSW.USR0 = 1 when byte [R12] != [R13]-0x6D */

void sys_pair8_check(ushort param_1,ushort param_2)

{
  if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) !=
      (char)(*(char *)((uint3)(param_2 & 0x3fff) + 0x70000) + -0x6d)) {
    PSW = PSW | 0x40;
    return;
  }
  PSW = PSW & 0xffbf;
  return;
}


/* ---- disassembly ----
099a76  movb RL1,[r12]
099a78  mov r2,r13
099a7a  movb RL2,[r2]
099a7c  addb RL2,#0x93
099a80  cmpb RL1,RL2
099a82  jmpr cc_NE,0x099a88
099a84  bclr 0xff10.0x6
099a86  rets
099a88  LAB_099a88: bset 0xff10.0x6
099a8a  rets
*/
