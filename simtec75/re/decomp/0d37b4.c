// tq_msr_init_a @ 0d37b4  (26 bytes)

/* Takes back the stability-control request for more torque (engine drag control) at power-up
   (0ce89e): 0xCBB5, 0xE65A, 0xE65C, 0xE65E, 0xE660, 0xE662 = 0. Same code as 0d37ce */

void tq_msr_init_a(void)

{
  DAT_00cbb5 = 0;
  v_msr_tq_min_slow = 0;
  v_msr_tq_min_fast = 0;
  DAT_00e65e = 0;
  DAT_00e660 = 0;
  DAT_00e662 = 0;
  return;
}


/* ---- disassembly ----
0d37b4  movb 0xcbb5,0xff1c
0d37b8  mov 0xe65c,0xff1c
0d37bc  mov 0xe65a,0xff1c
0d37c0  mov 0xe65e,0xff1c
0d37c4  mov 0xe660,0xff1c
0d37c8  mov 0xe662,0xff1c
0d37cc  rets
*/
