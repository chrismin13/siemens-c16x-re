// can2_init @ 0e31fe  (14 bytes)

/* CAN2 (0xEE00, CCP dev bus) boot init: calls can2_msgstate_clear 0e3ae2, can2_obj_init 0e3a94,
   can2_nm_init 0e3b08 (S75 09b75c) */

void can2_init(void)

{
  can2_msgstate_clear();
  can2_obj_init();
  can2_nm_init();
  return;
}


/* ---- disassembly ----
0e31fe  calls 0x0e3ae2
0e3202  calls 0x0e3a94
0e3206  calls 0x0e3b08
0e320a  rets
*/
