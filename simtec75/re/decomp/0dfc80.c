// sys_pwr_hook_rundown_kl15on @ 0dfc80  (18 bytes)

/* Ignition switched on again before the engine stopped, state 3 to 2: FUEL PUMP ON. Hook of the
   state machine 097fb8 */

void sys_pwr_hook_rundown_kl15on(void)

{
  BUSCON0 = BUSCON0 & 0x2040 | 0x45ff;
  v_pump_crank_tmr = 0;
  fuel_pump_on();
  return;
}


/* ---- disassembly ----
0dfc80  bfldh 0xff0c,#0xdf,#0x45
0dfc84  bfldl 0xff0c,#0xbf,#0xff
0dfc88  mov 0xf63a,0xff1c
0dfc8c  calls 0x0d4e32
0dfc90  rets
*/
