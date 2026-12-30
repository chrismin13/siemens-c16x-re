// drv_clutch_sw_boot_a @ 09c2aa  (10 bytes)

/* Boot init (0dd90c): initializes clutch-switch diagnostic placeholder 0xC8B4=0x2F1C */

void drv_clutch_sw_boot_a(void)

{
  DAT_00c8b4 = 0x2f1c;
  return;
}


/* ---- disassembly ----
09c2aa  mov r4,#0x2f1c
09c2ae  mov 0xc8b4,r4
09c2b2  rets
*/
