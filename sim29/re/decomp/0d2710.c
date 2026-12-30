// io_starter_diag_inhibit_clr @ 0d2710  (4 bytes)

/* Helper (0d2662): clears starter feedback diag inhibit bit 0xFD72.7 */

void io_starter_diag_inhibit_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xff7f;
  return;
}


/* ---- disassembly ----
0d2710  bclr 0xfd72.0x7
0d2712  rets
*/
