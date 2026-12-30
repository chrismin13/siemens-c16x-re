// lam_o2_dn_ref_stall_sync @ 0c4e56  (10 bytes)

/* Stall hook (0ddcb2): copies downstream O2 reference 0xCEE2 -> 0xCEE4; inferred: reference latch
    */

void lam_o2_dn_ref_stall_sync(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00cee2;
  DAT_00cee4 = uVar1;
  return;
}


/* ---- disassembly ----
0c4e56  mov r4,0xcee2
0c4e5a  mov 0xcee4,r4
0c4e5e  rets
*/
