// lam_o2_dn_ref_kl15_sync @ 0c4e6a  (10 bytes)

/* KL15-on hook (0ddb62): copies downstream O2 reference 0xCEE2 -> 0xCEE4; inferred: reference latch
    */

void lam_o2_dn_ref_kl15_sync(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00cee2;
  DAT_00cee4 = uVar1;
  return;
}


/* ---- disassembly ----
0c4e6a  mov r4,0xcee2
0c4e6e  mov 0xcee4,r4
0c4e72  rets
*/
