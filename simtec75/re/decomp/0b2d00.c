// drv_clutch_soft_reset @ 0b2d00  (14 bytes)

/* init: clears 0xF5F6, FD3A.13/.11, 0xC7B8 */

void drv_clutch_soft_reset(void)

{
  v_swtmr_clutch_soft = 0;
  v_drv_misc_flags = v_drv_misc_flags & 0xd7ff;
  v_clutch_soft_acc = 0;
  return;
}


/* ---- disassembly ----
0b2d00  mov 0xf5f6,0xff1c
0b2d04  bclr 0xfd3a.0xd
0b2d06  bclr 0xfd3a.0xb
0b2d08  movb 0xc7b8,0xff1c
0b2d0c  rets
*/
