// air_adapt_nvm_default @ 0c491c  (30 bytes)

/* NVM default for baro/air-path group: 0xD74E = cal 0x7050A (11819 = 1013 hPa), clears
   0xD750/D752/D754/D710/D712 */

void air_adapt_nvm_default(void)

{
  v_air_baro_nvm = c_air_baro_default;
  DAT_00d750 = 0;
  v_air_adapt_add_nvm = 0;
  DAT_00d710 = 0;
  v_air_adapt_mul_nvm = 0;
  DAT_00d712 = 0;
  return;
}


/* ---- disassembly ----
0c491c  mov r12,0x50a
0c4920  mov 0xd74e,r12
0c4924  mov 0xd750,0xff1c
0c4928  mov 0xd752,0xff1c
0c492c  mov 0xd710,0xff1c
0c4930  mov 0xd754,0xff1c
0c4934  mov 0xd712,0xff1c
0c4938  rets
*/
