// tq_runup_floor_init @ 0d8f48  (6 bytes)

/* boot init (0dd90c): clears v_tq_runup_floor (0xD38A) */

void tq_runup_floor_init(void)

{
  v_tq_runup_floor = 0;
  return;
}


/* ---- disassembly ----
0d8f48  mov 0xd38a,0xff1c
0d8f4c  rets
*/
