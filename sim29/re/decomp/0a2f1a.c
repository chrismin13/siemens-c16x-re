// kwp_did_c931_get @ 0a2f1a  (1 bytes)

/* *GAP* KWP $22 DID 0xC931 getter (table 0x91444[107], 1 B) */

ushort kwp_did_c931_get(void)

{
  ushort uVar1;
  
  uVar1 = v_can_rx_flags_a;
  return uVar1 >> 4 & 1;
}


/* ---- disassembly ----
*/
