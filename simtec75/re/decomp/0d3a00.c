// tq_eff_init_b @ 0d3a00  (18 bytes)

/* Start value 1.0 (0x8000) for 0xE66E, 0xE668 and 0xE666 = no injection skipped. Called once from
   tq_init_all (0ce8b2) */

void tq_eff_init_b(void)

{
  v_cyl_eff_default = 0x8000;
  DAT_00e668 = 0x8000;
  v_cyl_cut_eff = 0x8000;
  return;
}


/* ---- disassembly ----
0d3a00  mov r12,#0x8000
0d3a04  mov 0xe66e,r12
0d3a08  mov 0xe668,r12
0d3a0c  mov 0xe666,r12
0d3a10  rets
*/
