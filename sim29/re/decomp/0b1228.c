// obd_clr_extra_hooks @ 0b1228  (14 bytes)

/* Called by 0b03dc on full DTC clear: calls 0ceb1c, sys_qovf_cnt_clr (0ac608) & clears OBD fuel
   system status 0xE248=0 */

void obd_clr_extra_hooks(void)

{
  lam_o2_down_resp_clear_cb();
  sys_qovf_cnt_clr();
  v_obd_fuel_sys_stat = 0;
  return;
}


/* ---- disassembly ----
0b1228  calls 0x0ceb1c
0b122c  calls 0x0ac608
0b1230  movb 0xe248,0xff1c
0b1234  rets
*/
