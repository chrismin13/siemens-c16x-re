// mon_err_init @ 096094  (6 bytes)

/* clears global L2 complement/flow error flag 0xFD9A.7 and sets its complement 0xFDF0.14 (S75
   0a54ca) */

void mon_err_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_wdm_flags;
  v_mon_wdm_flags = uVar1 & 0xff7f;
  uVar1 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar1 | 0x4000;
  return;
}


/* ---- disassembly ----
096094  bclr 0xfd9a.0x7
096096  bset 0xfdf0.0xe
096098  rets
*/
