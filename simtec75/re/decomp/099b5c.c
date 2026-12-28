// sys_rstcnt_clear_all @ 099b5c  (44 bytes)

/* clears the three reset-counter pairs (0xE7E1, 0xE7E4, 0xE7E2) */

void sys_rstcnt_clear_all(void)

{
  sys_pair8_write(0xe7e1,0xe7e3,0);
  sys_pair8_write(0xe7e4,0xe7e5,0);
  sys_pair8_write(0xe7e2,0xe7e6,0);
  return;
}


/* ---- disassembly ----
099b5c  mov r12,#0xe7e1
099b60  mov r13,#0xe7e3
099b64  mov r14,#0x0
099b66  calls 0x099a6a
099b6a  mov r12,#0xe7e4
099b6e  mov r13,#0xe7e5
099b72  mov r14,#0x0
099b74  calls 0x099a6a
099b78  mov r12,#0xe7e2
099b7c  mov r13,#0xe7e6
099b80  mov r14,#0x0
099b82  calls 0x099a6a
099b86  rets
*/
