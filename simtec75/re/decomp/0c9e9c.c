// lam_mon_peak_save @ 0c9e9c  (20 bytes)

/* called by sys_pwr_hook_kl15_off: latches peak 0xF5CC into NVM byte 0xCAF7 */

void lam_mon_peak_save(void)

{
  if (v_lam_mon_peak_f5cc <= v_cat_age_metric) {
    v_lam_mon_peak_f5cc = v_cat_age_metric;
  }
  return;
}


/* ---- disassembly ----
0c9e9c  movb RL1,0xcaf7
0c9ea0  cmpb RL1,0xf5cc
0c9ea4  jmpr cc_UGT,0x0c9eae
0c9ea6  movb RL2,0xf5cc
0c9eaa  movb 0xcaf7,RL2
0c9eae  LAB_0c9eae: rets
*/
