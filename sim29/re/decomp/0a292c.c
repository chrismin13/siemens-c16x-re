// kwp_b1_8012_handler @ 0a292c  (1 bytes)

/* *GAP* KWP $B1 sub-ID 0x8012 handler (table 0x9180C[8], sess 0x0500, sec 0x0A) */

void kwp_b1_8012_handler(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = v_kwp_sec_mask;
  if ((cVar1 != '\b') && (cVar1 = v_kwp_sec_mask, cVar1 != '\x02')) {
    v_kwp_nrc = 0x33;
    return;
  }
  uVar2 = v_eng_state_flags;
  if ((uVar2 & 0x100) != 0) {
    sys_adapt_reset_trigger();
    v_kwp_nrc = 0;
    return;
  }
  v_kwp_nrc = 0x22;
  return;
}


/* ---- disassembly ----
*/
