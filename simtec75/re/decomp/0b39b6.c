// cru_devctl_inhibit_cb @ 0b39b6  (4 bytes)

/* 10 ms timer 0x1A (0xF622) callback: clears FD3C.10 */

void cru_devctl_inhibit_cb(void)

{
  v_cru_flags = v_cru_flags & 0xfbff;
  return;
}


/* ---- disassembly ----
0b39b6  bclr 0xfd3c.0xa
0b39b8  rets
*/
