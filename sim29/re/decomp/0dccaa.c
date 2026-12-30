// fuel_tc_state_zero @ 0dccaa  (72 bytes)

/* helper (0dc67e/9a/790): clears wall-film states 0xD47C..0xD4A8, resets decay factors to 0xFFFF,
   clears 0xFD8C.12 (S75 0d4738) */

void fuel_tc_state_zero(void)

{
  ushort uVar1;
  
  v_fuel_tc_corr = 0;
  v_fuel_tc_fast = 0;
  v_fuel_tc_slow = 0;
  v_fuel_tc_async = 0;
  DAT_00d488 = 0xffff;
  DAT_00d48c = 0;
  DAT_00d48a = 0xffff;
  DAT_00d48e = 0;
  DAT_00d490 = 0;
  DAT_00d494 = 0;
  v_fuel_tc_delta = 0;
  uVar1 = v_vss_tc_flags;
  v_vss_tc_flags = uVar1 & 0xefff;
  DAT_00d4a0 = 0;
  DAT_00d49c = 0xffff;
  DAT_00d49e = 0;
  DAT_00d4a8 = 0;
  DAT_00d4a4 = 0xffff;
  DAT_00d4a6 = 0;
  return;
}


/* ---- disassembly ----
0dccaa  mov 0xd47c,0xff1c
0dccae  mov 0xd480,0xff1c
0dccb2  mov 0xd47e,0xff1c
0dccb6  mov 0xd482,0xff1c
0dccba  mov 0xd488,0xff1e
0dccbe  mov 0xd48c,0xff1c
0dccc2  mov 0xd48a,0xff1e
0dccc6  mov 0xd48e,0xff1c
0dccca  mov 0xd490,0xff1c
0dccce  mov 0xd494,0xff1c
0dccd2  mov 0xd492,0xff1c
0dccd6  bclr 0xfd8c.0xc
0dccd8  mov 0xd4a0,0xff1c
0dccdc  mov 0xd49c,0xff1e
0dcce0  mov 0xd49e,0xff1c
0dcce4  mov 0xd4a8,0xff1c
0dcce8  mov 0xd4a4,0xff1e
0dccec  mov 0xd4a6,0xff1c
0dccf0  ret
*/
