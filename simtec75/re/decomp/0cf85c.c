// fuel_start_adapt_arm @ 0cf85c  (4 bytes)

/* arms the key-off fuel level snapshot */

void fuel_start_adapt_arm(void)

{
  v_tps_start_flags = v_tps_start_flags | 4;
  return;
}


/* ---- disassembly ----
0cf85c  bset 0xfd6a.0x2
0cf85e  rets
*/
