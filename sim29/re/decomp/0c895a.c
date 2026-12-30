// air_thr_sp_kl15_clr @ 0c895a  (6 bytes)

/* KL15-on (0ddb62): zeroes inverse-model throttle angle setpoint 0xD0AA */

void air_thr_sp_kl15_clr(void)

{
  v_thr_ang_sp = 0;
  return;
}


/* ---- disassembly ----
0c895a  mov 0xd0aa,0xff1c
0c895e  rets
*/
