// obd_fuel_sys_kl15_clr @ 0b134e  (6 bytes)

/* KL15 init: clears OBD Mode $01 PID $03 fuel system status 0xE248=0 */

void obd_fuel_sys_kl15_clr(void)

{
  v_obd_fuel_sys_stat = 0;
  return;
}


/* ---- disassembly ----
0b134e  movb 0xe248,0xff1c
0b1352  rets
*/
