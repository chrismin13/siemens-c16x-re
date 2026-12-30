// lam_bank_boot_flag_set @ 0c572e  (14 bytes)

/* Boot init (0dd90c): sets bank-1 status bit 0xCE28.8; inferred: initial bank status */

void lam_bank_boot_flag_set(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_bank1_struct;
  v_lam_bank1_struct = uVar1 | 0x100;
  return;
}


/* ---- disassembly ----
0c572e  mov r4,0xce28
0c5732  or r4,#0x100
0c5736  mov 0xce28,r4
0c573a  rets
*/
