// diag_hist_nvm_clear @ 09f34a  (14 bytes)

/* NVM adapt-clear hook (0dde54): clears history counters/timestamps (09f49c), 4 snapshot slots
   (09fc34), and synced DTC count 0xC204=0 */

void diag_hist_nvm_clear(void)

{
  diag_hist_counters_clear();
  diag_hist_slots_clear_all();
  v_nvm_hist_dtc_last = 0;
  return;
}


/* ---- disassembly ----
09f34a  calls 0x09f49c
09f34e  calls 0x09fc34
09f352  movb 0xc204,0xff1c
09f356  rets
*/
