// sys_rstcnt_a_check @ 099b34  (40 bytes)

/* At start: are the check bytes of the last restart reason (0xE7E1/0xE7E3) and of the restart count
   (0xE7E2/0xE7E6) right (value - 0x93)? If not, 099b5c clears them */

void sys_rstcnt_a_check(void)

{
  sys_pair8_check(0xe7e1,0xe7e3);
  if (((PSW & 0x40) == 0) && (sys_pair8_check(0xe7e2,0xe7e6), (PSW & 0x40) == 0)) {
    PSW = PSW & 0xffbf;
    return;
  }
  PSW = PSW | 0x40;
  return;
}


/* ---- disassembly ----
099b34  mov r12,#0xe7e1
099b38  mov r13,#0xe7e3
099b3c  calls 0x099a76
099b40  jb 0xff10.0x6,0x099b54
099b44  mov r12,#0xe7e2
099b48  mov r13,#0xe7e6
099b4c  calls 0x099a76
099b50  jnb 0xff10.0x6,0x099b58
099b54  LAB_099b54: bset 0xff10.0x6
099b56  rets
099b58  LAB_099b58: bclr 0xff10.0x6
099b5a  rets
*/
