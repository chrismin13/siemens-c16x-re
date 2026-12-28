// fuel_tc_afterstart_gain_init @ 0d477c  (10 bytes)

/* CORRECTS sens_e6ce_init in 11_tq.tsv: at start->run, after-start gain counter 0xE6CE = cal
   0x706D4 (1000 segments) */

void fuel_tc_afterstart_gain_init(void)

{
  v_fuel_tc_astart_cnt = c_fuel_tc_astart_segs;
  return;
}


/* ---- disassembly ----
0d477c  mov r12,0x6d4
0d4780  mov 0xe6ce,r12
0d4784  rets
*/
