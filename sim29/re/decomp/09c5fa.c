// cool_byp_diag_en_clr @ 09c5fa  (4 bytes)

/* Called by 09c4ec: clears coolant-bypass diagnostic inhibit flag 0xFD14.4 */

void cool_byp_diag_en_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar1 & 0xffef;
  return;
}


/* ---- disassembly ----
09c5fa  bclr 0xfd14.0x4
09c5fc  rets
*/
