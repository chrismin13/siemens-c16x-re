// air_thr_inv_init @ 0c5770  (10 bytes)

/* called by thr_init (0acf2e): clears throttle angle setpoint 0xD75A and filtered desired throttle
   area 0xD76E */

void air_thr_inv_init(void)

{
  v_air_thr_angle_sp = 0;
  v_air_thr_area_sp_f = 0;
  return;
}


/* ---- disassembly ----
0c5770  mov 0xd75a,0xff1c
0c5774  mov 0xd76e,0xff1c
0c5778  rets
*/
