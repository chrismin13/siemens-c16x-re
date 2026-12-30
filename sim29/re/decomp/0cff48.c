// cool_oil_temp_flag_boot_init @ 0cff48  (6 bytes)

/* Boot init (0dd90c): sets 0xFD5E.14 (modelled oil-temp active, checked by 0d37de) and clears
   0xFD5E.13 */

void cool_oil_temp_flag_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 | 0x4000;
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xdfff;
  return;
}


/* ---- disassembly ----
0cff48  bset 0xfd5e.0xe
0cff4a  bclr 0xfd5e.0xd
0cff4c  rets
*/
