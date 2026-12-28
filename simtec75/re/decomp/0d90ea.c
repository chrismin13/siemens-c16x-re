// diag_a9_reset @ 0d90ea  (18 bytes)

/* Ends a running fault readout: C894 = 0, CBFA = 0, FD7E.8 and .10 cleared, CC00 = 0. Called by
   0d8fb2 */

void diag_a9_reset(void)

{
  DAT_00c894 = 0;
  DAT_00cbfa = 0;
  v_eng_flags3 = v_eng_flags3 & 0xfaff;
  DAT_00cc00 = 0;
  return;
}


/* ---- disassembly ----
0d90ea  movb 0xc894,0xff1c
0d90ee  movb 0xcbfa,0xff1c
0d90f2  bclr 0xfd7e.0x8
0d90f4  bclr 0xfd7e.0xa
0d90f6  movb 0xcc00,0xff1c
0d90fa  rets
*/
