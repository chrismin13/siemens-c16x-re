// air_baro_nvm_clear @ 09eeec  (10 bytes)

/* NVM adapt-clear hook (0dde54): resets NVM barometric pressure 0xC298=c_baro_dflt (0xF17FE, 101.3
   kPa) */

void air_baro_nvm_clear(void)

{
  v_nvm_baro_pres = c_baro_dflt;
  return;
}


/* ---- disassembly ----
09eeec  mov r4,0x17fe
09eef0  mov 0xc298,r4
09eef4  rets
*/
