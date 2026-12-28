// sys_pwr_hook_afterrun_kl15on @ 0dfc92  (42 bytes)

/* Ignition switched on during the after-run, state 4 to 0: after-run timers cleared, crank and cam
   sensor faults cleared, throttle learning started. Does NOT start the fuel pump, so there is no
   new prime. Hook of the state machine 097fb8 */

void sys_pwr_hook_afterrun_kl15on(void)

{
  knk_window_off();
  knk_window_on();
  if ((v_sys_mode & 1) == 0) {
    v_eng_flags3 = v_eng_flags3 & 0xdfff;
    DAT_00e6d8 = 0;
    v_afterrun_tmr = 0;
    v_obd_dc_flags = v_obd_dc_flags & 0xfffd;
    crk_sensor_faults_heal();
    sys_init_e7e0();
    thr_adapt_init();
  }
  return;
}


/* ---- disassembly ----
0dfc92  calls 0x09b0d8
0dfc96  calls 0x09b0a0
0dfc9a  movb RL1,0xce0c
0dfc9e  jb r1.0x0,0x0dfcba
0dfca2  bclr 0xfd7e.0xd
0dfca4  mov 0xe6d8,0xff1c
0dfca8  mov 0xf628,0xff1c
0dfcac  bclr 0xfd60.0x1
0dfcae  calls 0x0b2f8a
0dfcb2  calls 0x095ffe
0dfcb6  calls 0x0d0000
0dfcba  LAB_0dfcba: rets
*/
