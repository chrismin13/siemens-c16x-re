// diag_svc_31_boot @ 0ad2b6  (18 bytes)

/* Tester service $31 (start routine): only passes the request on to the boot program, a far call
   through the pointer at 0x00210. Service table 0x91A9A, allowed with the mode mask 0x02 only */

void diag_svc_31_boot(void)

{
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0ad2b6  extp 0x0, #0x2
0ad2ba  mov r4,0x210
0ad2be  mov r5,0x212
0ad2c2  calls 0x0bfff8
0ad2c6  rets
*/
