// cam_diag_stop_inhibit @ 0bbbfa  (14 bytes)

/* Engine-stop hook (0ddb62): sets cam tracking diagnostic inhibit flags 0xCC66=1 and 0xCD7C=1 */

void cam_diag_stop_inhibit(void)

{
  DAT_00cc66 = 1;
  DAT_00cd7c = 1;
  return;
}


/* ---- disassembly ----
0bbbfa  movb RL4,#0x1
0bbbfc  movb 0xcc66,RL4
0bbc00  movb RL5,#0x1
0bbc02  movb 0xcd7c,RL5
0bbc06  rets
*/
