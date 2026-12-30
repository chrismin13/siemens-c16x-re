// lam_o2_dn_boot_clr @ 0c644e  (8 bytes)

/* Boot init (0c4b02): clears downstream O2 ready flag 0xFDB0.0 & 0xCEDE=0 */

void lam_o2_dn_boot_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_o2_flags;
  v_lam_o2_flags = uVar1 & 0xfffe;
  DAT_00cede = 0;
  return;
}


/* ---- disassembly ----
0c644e  bclr 0xfdb0.0x0
0c6450  mov 0xcede,0xff1c
0c6454  rets
*/
