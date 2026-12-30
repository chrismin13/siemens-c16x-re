// kwp_lid_9b_read @ 0a23a4  (1 bytes)

/* *GAP* KWP $21 LID 0x9B handler (table 0x913B8[11]) */

void kwp_lid_9b_read(void)

{
  lib_rt_memcpy_huge_to_near(0xc172,0x3f80,0,0x26);
  lib_rt_memcpy_far_to_near(0xc198,0xe4,0x3c,8);
  lib_rt_memcpy_far_to_near(0xc1a0,0xf2,0x3c,4);
  v_kwp_tx_len = 0x34;
  return;
}


/* ---- disassembly ----
*/
