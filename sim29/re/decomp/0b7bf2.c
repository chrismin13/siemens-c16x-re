// fuel_cut_pattern_10ms @ 0b7bf2  (10 bytes)

/* 10 ms task 0x15 (0d28aa): call fuel_cut_pattern (0b7c06) when engine not synced/running
   (0xFD30.15 == 0) */

void fuel_cut_pattern_10ms(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) == 0) {
    fuel_cut_pattern();
  }
  return;
}


/* ---- disassembly ----
0b7bf2  jb 0xfd30.0xf,0x0b7bfa
0b7bf6  calls 0x0b7c06
0b7bfa  LAB_0b7bfa: rets
*/
