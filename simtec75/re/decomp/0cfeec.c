// thr_devctl_clear_flags @ 0cfeec  (12 bytes)

/* end of the workshop throttle test: clears CE0C bit 7 and FD48.15 */

void thr_devctl_clear_flags(void)

{
  v_sys_mode = v_sys_mode & 0x7f;
  DAT_00fd48 = DAT_00fd48 & 0x7fff;
  return;
}


/* ---- disassembly ----
0cfeec  movb RL1,#0x7f
0cfef0  andb 0xce0c,RL1
0cfef4  bclr 0xfd48.0xf
0cfef6  rets
*/
