// sys_pwr_hook_first_tooth @ 0dfb04  (38 bytes)

/* First crank movement seen, state 0 to 1 or 2: stops the prime timers, switches the FUEL PUMP ON,
   starts the crank sensor check and evaluates the immobiliser answer. Hook of the state machine
   097fb8 */

void sys_pwr_hook_first_tooth(void)

{
  BUSCON0 = BUSCON0 & 0x2040 | 0x45ff;
  eng_first_tooth_init();
  crk_fault_heal_timer_stop();
  crk_sensor_monitor();
  v_pump_crank_tmr = 0;
  v_pump_prime_tmr = 0;
  fuel_pump_on();
  imm_start_check();
  return;
}


/* ---- disassembly ----
0dfb04  bfldh 0xff0c,#0xdf,#0x45
0dfb08  bfldl 0xff0c,#0xbf,#0xff
0dfb0c  calls 0x0d978e
0dfb10  calls 0x0b3012
0dfb14  calls 0x0b30ac
0dfb18  mov 0xf63a,0xff1c
0dfb1c  mov 0xf674,0xff1c
0dfb20  calls 0x0d4e32
0dfb24  calls 0x0b1274
0dfb28  rets
*/
