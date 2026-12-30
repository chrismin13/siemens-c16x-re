// air_baro_kl15_off @ 09ef1c  (10 bytes)

/* KL15-off hook (0ddc80): saves estimated barometric pressure 0xC8EE into NVM 0xC298 */

void air_baro_kl15_off(void)

{
  undefined2 uVar1;
  
  uVar1 = v_air_baro_raw;
  v_nvm_baro_pres = uVar1;
  return;
}


/* ---- disassembly ----
09ef1c  mov r4,0xc8ee
09ef20  mov 0xc298,r4
09ef24  rets
*/
