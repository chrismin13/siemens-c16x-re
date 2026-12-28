// diag_svc_3d_boot @ 0ad2a4  (18 bytes)

/* Tester service $3D (write memory): only passes the request on to the boot program, a far call
   through the pointer at 0x00214. Service table 0x91AA2, allowed with the mode mask 0x02 only */

void diag_svc_3d_boot(void)

{
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0ad2a4  extp 0x0, #0x2
0ad2a8  mov r4,0x214
0ad2ac  mov r5,0x216
0ad2b0  calls 0x0bfff8
0ad2b4  rets
*/
