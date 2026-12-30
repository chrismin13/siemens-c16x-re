// kwp_did_a44a_get @ 0a2f24  (1 bytes)

/* *GAP* KWP $22 DID 0xA44A getter (table 0x91444[108], 2 B) */

short kwp_did_a44a_get(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd22;
  return ((uVar1 & 0x2000) >> 0xd) << 3;
}


/* ---- disassembly ----
*/
