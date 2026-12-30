// cat_temp_run_start @ 0d2cac  (14 bytes)

/* Crank-to-run hook (0dde06): increments restart counter 0xC286, zeroes post-lightoff offset decays
   0xE4BC/0xE4BE */

void cat_temp_run_start(void)

{
  char cVar1;
  
  cVar1 = DAT_00c286;
  DAT_00c286 = cVar1 + '\x01';
  DAT_00e4bc = 0;
  DAT_00e4be = 0;
  return;
}


/* ---- disassembly ----
0d2cac  subb 0xc286,0xff1e
0d2cb0  mov 0xe4bc,0xff1c
0d2cb4  mov 0xe4be,0xff1c
0d2cb8  rets
*/
