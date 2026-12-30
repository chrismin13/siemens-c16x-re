// cru_if_boot_init @ 0d23aa  (4 bytes)

/* Boot init (0dd90c): sets 0xFD70.7 */

void cru_if_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 | 0x80;
  return;
}


/* ---- disassembly ----
0d23aa  bset 0xfd70.0x7
0d23ac  rets
*/
