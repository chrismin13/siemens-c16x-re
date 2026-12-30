// io_fpump_diag_kl15 @ 0aca82  (6 bytes)

/* KL15 init: clears fuel-pump relay feedback debounce timer 0xE116=0 */

void io_fpump_diag_kl15(void)

{
  DAT_00e116 = 0;
  return;
}


/* ---- disassembly ----
0aca82  movb 0xe116,0xff1c
0aca86  rets
*/
