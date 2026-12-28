// obd_outdiag_tmr_init @ 0daeca  (14 bytes)

/* Start-up (0dce2a): starts the output checks: timer F63E = 1 (0.1 s) and two passes of waiting
   (CC0F = 2) */

void obd_outdiag_tmr_init(void)

{
  DAT_00f63e = 1;
  v_outdiag_div = 2;
  return;
}


/* ---- disassembly ----
0daeca  mov r12,#0x1
0daecc  mov 0xf63e,r12
0daed0  movb RL1,#0x2
0daed2  movb 0xcc0f,RL1
0daed6  rets
*/
