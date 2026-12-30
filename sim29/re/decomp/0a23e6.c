// kwp_lid_9c_read @ 0a23e6  (1 bytes)

/* *GAP* KWP $21 LID 0x9C handler (table 0x913B8[12]) */

void kwp_lid_9c_read(void)

{
  lib_rt_memcpy_huge_to_near(0xc172,0x3fda,0,0xc);
  lib_rt_memcpy_far_to_near(0xc17e,0x130,0x24,0xc);
  lib_rt_memcpy_far_to_near(0xc18a,0x42,0x3c,0xc);
  v_kwp_tx_len = 0x26;
  return;
}


/* ---- disassembly ----
*/
