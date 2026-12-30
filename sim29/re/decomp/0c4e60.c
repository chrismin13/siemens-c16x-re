// lam_o2_dn_ref_boot_sync @ 0c4e60  (10 bytes)

/* Boot hook (0dd90c): copies downstream O2 reference 0xCEE2 -> 0xCEE4; inferred: reference latch */

void lam_o2_dn_ref_boot_sync(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00cee2;
  DAT_00cee4 = uVar1;
  return;
}


/* ---- disassembly ----
0c4e60  mov r4,0xcee2
0c4e64  mov 0xcee4,r4
0c4e68  rets
*/
