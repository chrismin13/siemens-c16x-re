// gear_boot_init @ 0a0000  (8 bytes)

/* Boot init (0dd90c): clears gear flag 0xFD1C.11 and sets v_gear_at (0xE063)=0xFF */

void gear_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_baro_hist_flags;
  v_baro_hist_flags = uVar1 & 0xf7ff;
  v_gear_at = 0xff;
  return;
}


/* ---- disassembly ----
0a0000  bclr 0xfd1c.0xb
0a0002  movb 0xe063,0xff1e
0a0006  rets
*/
