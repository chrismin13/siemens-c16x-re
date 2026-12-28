// fuel_fl_enrich_enable @ 0d5720  (14 bytes)

/* sets 0xFD7E.12 and sets 0xFDC2.10 (full-load enrichment active) when !0xFD4C.2 (no coil cut) */

void fuel_fl_enrich_enable(void)

{
  v_eng_flags3 = v_eng_flags3 | 0x1000;
  if ((v_cyl_cut_flags & 4) == 0) {
    v_eng_flags2 = v_eng_flags2 | 0x400;
    return;
  }
  v_eng_flags2 = v_eng_flags2 & 0xfbff;
  return;
}


/* ---- disassembly ----
0d5720  bset 0xfd7e.0xc
0d5722  jnb 0xfd4c.0x2,0x0d572a
0d5726  bclr 0xfdc2.0xa
0d5728  rets
0d572a  LAB_0d572a: bset 0xfdc2.0xa
0d572c  rets
*/
