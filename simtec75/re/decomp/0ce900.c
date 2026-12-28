// cat_coldstart_cnt_inc @ 0ce900  (6 bytes)

/* called by eng_state_machine: increments cold-start dew-point counter 0xCB4A */

void cat_coldstart_cnt_inc(void)

{
  v_cat_coldstart_cnt = v_cat_coldstart_cnt + '\x01';
  return;
}


/* ---- disassembly ----
0ce900  subb 0xcb4a,0xff1e
0ce904  rets
*/
