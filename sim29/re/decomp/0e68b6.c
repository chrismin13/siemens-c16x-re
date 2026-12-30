// knk_window_angle_set @ 0e68b6  (52 bytes)

/* Set knock window angles from R12 (start, 1 degCA) and R13 (width, 1 degCA): converts (x<<4)/10
   into 36-1 1/16-tooth units (0.625 degCA/LSB) v_knk_win_start (0xF786) and 0xF788 */

void knk_window_angle_set(ushort param_1,ushort param_2)

{
  v_knk_win_start = ((param_1 & 0xff) << 4) / 10;
  v_knk_win_end = (((param_1 & 0xff) + (param_2 & 0xff)) * 0x10) / 10;
  return;
}


/* ---- disassembly ----
0e68b6  mov r4,r12
0e68b8  movbz r4,RL4
0e68ba  shl r4,#0x4
0e68bc  mov r5,#0xa
0e68be  mov 0xfe0e,r4
0e68c2  div r5
0e68c4  mov r4,0xfe0e
0e68c8  mov 0xf786,r4
0e68cc  mov r4,r12
0e68ce  movbz r4,RL4
0e68d0  mov r5,r13
0e68d2  movbz r5,RL5
0e68d4  add r4,r5
0e68d6  shl r4,#0x4
0e68d8  mov r5,#0xa
0e68da  mov 0xfe0e,r4
0e68de  div r5
0e68e0  mov r4,0xfe0e
0e68e4  mov 0xf788,r4
0e68e8  rets
*/
