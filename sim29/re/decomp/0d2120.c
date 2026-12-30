// cru_sw_boot_init @ 0d2120  (4 bytes)

/* Boot init (0dd90c): sets cruise switch OFF flag 0xFD6E.11 */

void cru_sw_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd6e;
  DAT_00fd6e = uVar1 | 0x800;
  return;
}


/* ---- disassembly ----
0d2120  bset 0xfd6e.0xb
0d2122  rets
*/
