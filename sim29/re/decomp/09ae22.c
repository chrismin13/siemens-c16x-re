// fuel_vid_trim_kl15_init @ 09ae22  (10 bytes)

/* KL15-on init (0ddb62): calls fuel_vid_trim_cnt_reload 09af66 and fuel_vid_trim_cnt_step 09afaa */

void fuel_vid_trim_kl15_init(void)

{
  fuel_vid_trim_cnt_reload();
  fuel_vid_trim_cnt_step();
  return;
}


/* ---- disassembly ----
09ae22  calls 0x09af66
09ae26  calls 0x09afaa
09ae2a  rets
*/
