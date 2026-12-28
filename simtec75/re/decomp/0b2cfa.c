// drv_clutch_soft_timeout_cb @ 0b2cfa  (6 bytes)

/* 10 ms timer 4 (0xF5F6) callback: clears FD3A.13 (armed) and FD3A.11 */

void drv_clutch_soft_timeout_cb(void)

{
  v_drv_misc_flags = v_drv_misc_flags & 0xd7ff;
  return;
}


/* ---- disassembly ----
0b2cfa  bclr 0xfd3a.0xd
0b2cfc  bclr 0xfd3a.0xb
0b2cfe  rets
*/
