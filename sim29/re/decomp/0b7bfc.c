// fuel_cut_pattern_seg @ 0b7bfc  (10 bytes)

/* Segment task 0x09 (0d273e): call fuel_cut_pattern (0b7c06) when engine running (0xFD30.15 == 1)
    */

void fuel_cut_pattern_seg(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    fuel_cut_pattern();
  }
  return;
}


/* ---- disassembly ----
0b7bfc  jnb 0xfd30.0xf,0x0b7c04
0b7c00  calls 0x0b7c06
0b7c04  LAB_0b7c04: rets
*/
