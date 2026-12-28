// tq_gear_limit_init @ 0d21b2  (10 bytes)

/* Start value of the torque limit per gear: 0xE5EA = 0x7FFF, no limit. Called once from tq_init_all
   (0ce8c2) */

void tq_gear_limit_init(void)

{
  v_tq_gear_limit = 0x7fff;
  return;
}


/* ---- disassembly ----
0d21b2  mov r12,#0x7fff
0d21b6  mov 0xe5ea,r12
0d21ba  rets
*/
