// lam_postcat_inhibit_boot_init @ 0ce796  (4 bytes)

/* Boot init (0dd90c): clears post-cat trim diag inhibit bit 0xFD5E.0 */

void lam_postcat_inhibit_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 | 1;
  return;
}


/* ---- disassembly ----
0ce796  bset 0xfd5e.0x0
0ce798  rets
*/
