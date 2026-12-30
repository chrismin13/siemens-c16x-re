// kwp_lid_9a_read @ 0a2386  (1 bytes)

/* *GAP* KWP $21 LID 0x9A handler (table 0x913B8[10]) */

void kwp_lid_9a_read(void)

{
  lib_rt_memcpy_huge_to_near(0xc172,0x3f00,0,0x28);
  v_kwp_tx_len = 0x2a;
  return;
}


/* ---- disassembly ----
*/
