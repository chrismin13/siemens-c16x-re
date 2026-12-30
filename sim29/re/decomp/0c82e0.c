// air_adapt_nvm_clear @ 0c82e0  (34 bytes)

/* Cold/NVM reset (0dde54): zeroes additive/multiplicative throttle-area trims 0xC33A..0xC33E,
   0xD084..0xD088, reloads 0xC280=0xF18FC */

void air_adapt_nvm_clear(void)

{
  v_air_area_add_nvm = 0;
  DAT_00d084 = 0;
  v_air_area_mult_nvm = 0;
  DAT_00d086 = 0;
  v_air_area_add_lt_nvm = 0;
  DAT_00d088 = 0;
  DAT_00c280 = DAT_0f18fc;
  return;
}


/* ---- disassembly ----
0c82e0  mov 0xc33a,0xff1c
0c82e4  mov 0xd084,0xff1c
0c82e8  mov 0xc33e,0xff1c
0c82ec  mov 0xd086,0xff1c
0c82f0  mov 0xc33c,0xff1c
0c82f4  mov 0xd088,0xff1c
0c82f8  movb RL4,0x18fc
0c82fc  movb 0xc280,RL4
0c8300  rets
*/
