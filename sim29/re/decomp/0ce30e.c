// lam_trim_diag_crank_hook @ 0ce30e  (32 bytes)

/* Crank start hook (0ddd88): adds cold-start fuel-in-oil dilution 0x93692(start_ECT 0xE310) to
   0xC283 and clears peak oil temp 0xC87F */

void lam_trim_diag_crank_hook(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar2 = v_ect_at_start;
  uVar1 = lib_map1d_u8_x8(0x7692,uVar2);
  uVar2 = DAT_00c283;
  uVar2 = lib_add_sat_u8(uVar2,uVar1);
  DAT_00c283 = uVar2;
  DAT_00c87f = 0;
  return;
}


/* ---- disassembly ----
0ce30e  mov r12,#0x7692
0ce312  movbz r13,0xe310
0ce316  calls 0x0979ca
0ce31a  movbz r13,RL4
0ce31c  movbz r12,0xc283
0ce320  calls 0x09853e
0ce324  movb 0xc283,RL4
0ce328  movb 0xc87f,0xff1c
0ce32c  rets
*/
