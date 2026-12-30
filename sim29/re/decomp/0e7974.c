// sys_rstcnt_clear_all @ 0e7974  (44 bytes)

/* Zeroes all three complement-protected warm-RAM watchdog/reset pairs (0xE7D6/E8, 0xE7D9/DA,
   0xE7D7/DB) via 09aac4 (S75 099b5c) */

void sys_rstcnt_clear_all(void)

{
  sys_pair8_write(0xe7d6,0xe7d8,0);
  sys_pair8_write(0xe7d9,0xe7da,0);
  sys_pair8_write(0xe7d7,0xe7db,0);
  return;
}


/* ---- disassembly ----
0e7974  mov r12,#0xe7d6
0e7978  mov r13,#0xe7d8
0e797c  mov r14,#0x0
0e797e  calls 0x09aac4
0e7982  mov r12,#0xe7d9
0e7986  mov r13,#0xe7da
0e798a  mov r14,#0x0
0e798c  calls 0x09aac4
0e7990  mov r12,#0xe7d7
0e7994  mov r13,#0xe7db
0e7998  mov r14,#0x0
0e799a  calls 0x09aac4
0e799e  rets
*/
