// lam_task_1e_diag_trim @ 0c49ce  (98 bytes)

/* Task 0x1E (10 ms Q1): runs downstream O2 sample (0c64c6) & diag (0c5d5c) at 10 ms, cat O2 purge
   (0c5590) at 20 ms, post-cat trim (0c4e74) & filters (0c4f3e) at 100 ms, 1 s diag enables (0c751a,
   0c573c) */

void lam_task_1e_diag_trim(void)

{
  char cVar1;
  
  cVar1 = v_lam_div_100ms;
  if (cVar1 == '\0') {
    lam_stat_filter_100ms();
  }
  lam_o2_dn_sample_task();
  cVar1 = v_lam_div_100ms;
  if (cVar1 == '\0') {
    lam_o2_rear_diag_en();
    lam_o2_rear_diag();
  }
  cVar1 = v_lam_div_1s;
  if (cVar1 == '\0') {
    lam_o2_dn_diag_en_1s();
    lam_diag_inhibit_a_upd();
    lam_o2_up_htr_diag();
  }
  cVar1 = v_lam_div_100ms;
  if (cVar1 == '\0') {
    lam_postcat_trim_task();
  }
  lam_o2_dn_diag_task();
  cVar1 = v_lam_div_1s;
  if (cVar1 == '\0') {
    lam_cat_purge_inhibit_1s();
  }
  cVar1 = v_lam_div_20ms;
  if (cVar1 == '\0') {
    ign_mon_inhibit_eval();
    lam_cat_o2_purge_20ms();
  }
  return;
}


/* ---- disassembly ----
0c49ce  movb RL4,0xe244
0c49d2  cmpb RL4,#0x0
0c49d4  jmpr cc_NE,0x0c49da
0c49d6  calls 0x0c4f3e
0c49da  LAB_0c49da: calls 0x0c64c6
0c49de  movb RL4,0xe244
0c49e2  cmpb RL4,#0x0
0c49e4  jmpr cc_NE,0x0c49ee
0c49e6  calls 0x0dbecc
0c49ea  calls 0x0dbb3e
0c49ee  LAB_0c49ee: movb RL4,0xe245
0c49f2  cmpb RL4,#0x0
0c49f4  jmpr cc_NE,0x0c4a02
0c49f6  calls 0x0c751a
0c49fa  calls 0x0ce87c
0c49fe  calls 0x0ceff6
0c4a02  LAB_0c4a02: movb RL4,0xe244
0c4a06  cmpb RL4,#0x0
0c4a08  jmpr cc_NE,0x0c4a0e
0c4a0a  calls 0x0c4e74
0c4a0e  LAB_0c4a0e: calls 0x0c5d5c
0c4a12  movb RL4,0xe245
0c4a16  cmpb RL4,#0x0
0c4a18  jmpr cc_NE,0x0c4a1e
0c4a1a  calls 0x0c573c
0c4a1e  LAB_0c4a1e: movb RL4,0xe243
0c4a22  cmpb RL4,#0x0
0c4a24  jmpr cc_NE,0x0c4a2e
0c4a26  calls 0x0b2602
0c4a2a  calls 0x0c5590
0c4a2e  LAB_0c4a2e: rets
*/
