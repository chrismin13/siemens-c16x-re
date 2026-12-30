// lam_o2_dn_diag_en_1s @ 0c751a  (16 bytes)

/* 1 s (0c49ce): mirrors v_mon_flags_fd5c.12 into downstream O2 diag enable 0xFD4C.9 when KL15 on */

void lam_o2_dn_diag_en_1s(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_mon_flags_fd5c;
    if ((uVar1 & 0x1000) != 0) {
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 | 0x200;
      return;
    }
    uVar1 = v_lam_flags_b;
    v_lam_flags_b = uVar1 & 0xfdff;
  }
  return;
}


/* ---- disassembly ----
0c751a  jnb 0xfdaa.0xc,0x0c7528
0c751e  jnb 0xfd5c.0xc,0x0c7526
0c7522  bset 0xfd4c.0x9
0c7524  rets
0c7526  LAB_0c7526: bclr 0xfd4c.0x9
0c7528  LAB_0c7528: rets
*/
