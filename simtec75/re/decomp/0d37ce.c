// tq_msr_init_b @ 0d37ce  (26 bytes)

/* Takes back the stability-control request for more torque (engine drag control) at engine stop
   (0d9810): 0xCBB5, 0xE65A, 0xE65C, 0xE65E, 0xE660, 0xE662 = 0. Same code as 0d37b4 */

void tq_msr_init_b(void)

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
0d37ce  movb 0xcbb5,0xff1c
0d37d2  mov 0xe65c,0xff1c
0d37d6  mov 0xe65a,0xff1c
0d37da  mov 0xe65e,0xff1c
0d37de  mov 0xe660,0xff1c
0d37e2  mov 0xe662,0xff1c
0d37e6  rets
*/
