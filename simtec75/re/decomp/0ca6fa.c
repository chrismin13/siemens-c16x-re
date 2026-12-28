// lam_mon_counters_save @ 0ca6fa  (78 bytes)

/* called by sys_pwr_hook_kl15_off: latches peak O2/cat monitor bytes 0xF5A2/F5A3/F58A/F58B into NVM
   0xCAF9..0xCAFC */

void lam_mon_counters_save(void)

{
  if ((v_mon_flags_1 & 0x200) != 0) {
    if (v_lam_mon_peak_f5a2 <= DAT_00f5a2) {
      v_lam_mon_peak_f5a2 = DAT_00f5a2;
    }
    if (v_lam_mon_peak_f5a3 <= DAT_00f5a3) {
      v_lam_mon_peak_f5a3 = DAT_00f5a3;
    }
    if (v_lam_mon_peak_f58a <= DAT_00f58a) {
      v_lam_mon_peak_f58a = DAT_00f58a;
    }
    if (v_lam_mon_peak_f58b <= DAT_00f58b) {
      v_lam_mon_peak_f58b = DAT_00f58b;
    }
  }
  return;
}


/* ---- disassembly ----
0ca6fa  jnb 0xfd62.0x9,0x0ca746
0ca6fe  movb RL1,0xcaf9
0ca702  cmpb RL1,0xf5a2
0ca706  jmpr cc_UGT,0x0ca710
0ca708  movb RL2,0xf5a2
0ca70c  movb 0xcaf9,RL2
0ca710  LAB_0ca710: movb RL1,0xcafa
0ca714  cmpb RL1,0xf5a3
0ca718  jmpr cc_UGT,0x0ca722
0ca71a  movb RL2,0xf5a3
0ca71e  movb 0xcafa,RL2
0ca722  LAB_0ca722: movb RL1,0xcafb
0ca726  cmpb RL1,0xf58a
0ca72a  jmpr cc_UGT,0x0ca734
0ca72c  movb RL2,0xf58a
0ca730  movb 0xcafb,RL2
0ca734  LAB_0ca734: movb RL1,0xcafc
0ca738  cmpb RL1,0xf58b
0ca73c  jmpr cc_UGT,0x0ca746
0ca73e  movb RL2,0xf58b
0ca742  movb 0xcafc,RL2
0ca746  LAB_0ca746: rets
*/
