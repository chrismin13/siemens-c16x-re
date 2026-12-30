// lam_steady_flags_boot_clr @ 0c5478  (6 bytes)

/* Boot init (0dd90c): clears 0xFD4A.7 & 0xFDAE.5 */

void lam_steady_flags_boot_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_flags_a;
  v_lam_flags_a = uVar1 & 0xff7f;
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0c5478  bclr 0xfd4a.0x7
0c547a  bclr 0xfdae.0x5
0c547c  rets
*/
