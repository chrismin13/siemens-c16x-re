// io_starter_fault_latch_clr @ 0d270c  (4 bytes)

/* Helper (0d2626): clears starter relay latched fault bit 0xFD72.6 */

void io_starter_fault_latch_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0d270c  bclr 0xfd72.0x6
0d270e  rets
*/
