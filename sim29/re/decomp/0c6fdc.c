// lam_htr2_boot_init @ 0c6fdc  (8 bytes)

/* Boot init (0dd90c): clears 0xFD4C.5 & dewpoint accumulator 0xCF5A=0 */

void lam_htr2_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_flags_b;
  v_lam_flags_b = uVar1 & 0xffdf;
  DAT_00cf5a = 0;
  return;
}


/* ---- disassembly ----
0c6fdc  bclr 0xfd4c.0x5
0c6fde  mov 0xcf5a,0xff1c
0c6fe2  rets
*/
