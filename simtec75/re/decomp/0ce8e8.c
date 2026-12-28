// cat_temp_init @ 0ce8e8  (18 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* called by sys_app_init: calls cat_dewpoint_reset and initializes exhaust/cat target temps
   0xE456/0xE45E = cal 0x707A4 (100 degC) */

void cat_temp_init(void)

{
  cat_dewpoint_reset();
  _v_exh_temp_target = c_cat_init_temp;
  v_cat_temp_target = c_cat_init_temp;
  return;
}


/* ---- disassembly ----
0ce8e8  calls 0x0ce906
0ce8ec  mov r12,0x7a4
0ce8f0  mov 0xe456,r12
0ce8f4  mov 0xe45e,r12
0ce8f8  rets
*/
