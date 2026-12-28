// io_cc10_capture_stop @ 095bf4  (14 bytes)

/* CC10IC=0, CC10 mode off */

void io_cc10_capture_stop(void)

{
  __atomic(1);
  CC10IC = CC10IC | 0xff;
  __atomic(1);
  CCM2 = CCM2 & 0xf0ff;
  return;
}


/* ---- disassembly ----
095bf4  atomic #0x1
095bf6  bfldl 0xff8c,#0x0,#0xff
095bfa  atomic #0x1
095bfc  bfldh 0xff56,#0xf,#0x0
095c00  rets
*/
