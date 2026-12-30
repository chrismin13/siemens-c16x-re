// lam_o2_up_diag_en_1s @ 0c750a  (16 bytes)

/* 1 s (0c4a30): mirrors v_mon_flags_fd5c.12 into upstream O2 diag enable 0xFD4C.8 when KL15 on */

void lam_o2_up_diag_en_1s(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_mon_flags_fd5c;
    if ((uVar1 & 0x1000) != 0) {
      uVar1 = v_lam_flags_b;
      v_lam_flags_b = uVar1 | 0x100;
      return;
    }
    uVar1 = v_lam_flags_b;
    v_lam_flags_b = uVar1 & 0xfeff;
  }
  return;
}


/* ---- disassembly ----
0c750a  jnb 0xfdaa.0xc,0x0c7518
0c750e  jnb 0xfd5c.0xc,0x0c7516
0c7512  bset 0xfd4c.0x8
0c7514  rets
0c7516  LAB_0c7516: bclr 0xfd4c.0x8
0c7518  LAB_0c7518: rets
*/
