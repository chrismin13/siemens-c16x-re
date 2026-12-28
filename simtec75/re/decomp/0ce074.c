// sens_pedal_clear_cb @ 0ce074  (6 bytes)

/* gap function (t_fault_paths[0x39..0x3B] clear callback): clears 0xFD66.1 (both-pedal-fault) and
   0xFD66.2 (correlation fault) */

void sens_pedal_clear_cb(void)

{
  v_ped_start_cat_flags = v_ped_start_cat_flags & 0xfff9;
  return;
}


/* ---- disassembly ----
0ce074  bclr 0xfd66.0x1
0ce076  bclr 0xfd66.0x2
0ce078  rets
*/
