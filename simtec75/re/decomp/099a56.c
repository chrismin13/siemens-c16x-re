// sys_pair16_check @ 099a56  (20 bytes)

/* PSW.USR0 = 1 when [R12] != [R13]+0x6393 (corrupt pair) */

void sys_pair16_check(short *param_1,short *param_2)

{
  if (*param_1 != *param_2 + 0x6393) {
    PSW = PSW | 0x40;
    return;
  }
  PSW = PSW & 0xffbf;
  return;
}


/* ---- disassembly ----
099a56  mov r12,[r12]
099a58  mov r13,[r13]
099a5a  add r13,#0x6393
099a5e  cmp r12,r13
099a60  jmpr cc_NE,0x099a66
099a62  bclr 0xff10.0x6
099a64  rets
099a66  LAB_099a66: bset 0xff10.0x6
099a68  rets
*/
