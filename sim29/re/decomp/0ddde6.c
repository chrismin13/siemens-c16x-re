// sys_seg_hook_0c8c34 @ 0ddde6  (6 bytes)

/* segment hook (via task 0x08 0d2714): thin wrapper calling 0c8c34 */

void sys_seg_hook_0c8c34(void)

{
  air_thr_rate_reset();
  return;
}


/* ---- disassembly ----
0ddde6  calls 0x0c8c34
0dddea  rets
*/
