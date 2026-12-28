// drv_vss_capture_stop @ 09b08a  (22 bytes)

/* Switches off the input for a separate speed sensor at shutdown (called at 097ba4): interrupt
   CC28IC = 0, capture CC28 off, ring write index 0xCD4E and read index 0xCD4F = 0 */

void drv_vss_capture_stop(void)

{
  CC0IC = CC0IC | 0xff;
  __atomic(1);
  CCM7 = CCM7 | 0xf;
  DAT_00cd4f = 0;
  DAT_00cd4e = 0;
  return;
}


/* ---- disassembly ----
09b08a  extr #0x1
09b08c  bfldl 0xff78,#0x0,#0xff
09b090  atomic #0x1
09b092  bfldl 0xff28,#0x0,#0xf
09b096  movb 0xcd4f,0xff1c
09b09a  movb 0xcd4e,0xff1c
09b09e  rets
*/
