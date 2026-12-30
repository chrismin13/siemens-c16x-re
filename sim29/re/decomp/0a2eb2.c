// kwp_did_1104_get @ 0a2eb2  (1 bytes)

/* *GAP* KWP $22 DID 0x1104 getter (table 0x91444[102], 1 B) */

ushort kwp_did_1104_get(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = v_tq_revlim_ac_flags;
  return in_r4 & 0xff00 | uVar1 >> 0xf;
}


/* ---- disassembly ----
*/
