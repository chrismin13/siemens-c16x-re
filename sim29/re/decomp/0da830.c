// tq_l1_softlim_init_boot @ 0da830  (18 bytes)

/* boot init (0dd90c): initializes L1 soft-limiter outputs 0xD418/0xD41A/0xD422 = c_tq_l1_idle_lim
   (0xF20E4=32767) */

void tq_l1_softlim_init_boot(void)

{
  v_tq_l1_ramped = c_tq_l1_idle_lim;
  v_tq_l1_air_lim = c_tq_l1_idle_lim;
  v_tq_l1_ign_lim = c_tq_l1_idle_lim;
  return;
}


/* ---- disassembly ----
0da830  mov r4,0x20e4
0da834  mov 0xd422,r4
0da838  mov 0xd41a,r4
0da83c  mov 0xd418,r4
0da840  rets
*/
