// ign_can_fault_kl15_clr @ 0aff7e  (4 bytes)

/* KL15 init: clears 0xFD38.11 */

void ign_can_fault_kl15_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_ign_flags_a;
  v_ign_flags_a = uVar1 & 0xf7ff;
  return;
}


/* ---- disassembly ----
0aff7e  bclr 0xfd38.0xb
0aff80  rets
*/
