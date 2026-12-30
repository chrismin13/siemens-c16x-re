// cam_seg_hook_nop @ 0bca1a  (2 bytes)

/* Empty RETS hook called from cam_task_seg (0bd1ea) when segment divider fires */

void cam_seg_hook_nop(void)

{
  return;
}


/* ---- disassembly ----
0bca1a  rets
*/
