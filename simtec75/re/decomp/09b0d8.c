// knk_window_off @ 09b0d8  (22 bytes)

/* CC12IC = 0, CC12 mode 0, P2.12 driven low */

void knk_window_off(void)

{
  __atomic(1);
  CC12IC = CC12IC | 0xff;
  __atomic(1);
  CCM3 = CCM3 | 0xf;
  P2 = P2 & 0xefff;
  DP2 = DP2 & 0xefff | 0x1000;
  return;
}


/* ---- disassembly ----
09b0d8  atomic #0x1
09b0da  bfldl 0xff90,#0x0,#0xff
09b0de  atomic #0x1
09b0e0  bfldl 0xff58,#0x0,#0xf
09b0e4  extr #0x1
09b0e6  bclr 0xffc2.0xc
09b0e8  bclr 0xffc0.0xc
09b0ea  bset 0xffc2.0xc
09b0ec  rets
*/
