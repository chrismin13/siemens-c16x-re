// lam_o2_up_boot_init @ 0c759e  (6 bytes)

/* Boot init (0dd90c): zeroes upstream exhaust transport delay 0xE253 */

void lam_o2_up_boot_init(void)

{
  DAT_00e253 = 0;
  return;
}


/* ---- disassembly ----
0c759e  movb 0xe253,0xff1c
0c75a2  rets
*/
