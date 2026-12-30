// obd_rdy_hook_0b15a4 @ 0b15a4  (6 bytes)

/* Returns 0xFFFF (all-permitted mask) to obd_readiness_step_wrap (0b220a) */

undefined2 obd_rdy_hook_0b15a4(void)

{
  return 0xffff;
}


/* ---- disassembly ----
0b15a4  mov r4,#0xffff
0b15a8  rets
*/
