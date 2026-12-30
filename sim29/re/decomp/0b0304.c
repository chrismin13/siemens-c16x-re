// obd_nvm_full_reset @ 0b0304  (24 bytes)

/* NVM adapt clear hook: resets slot count=10, runs full clear 0b03dc(0xFFFF), simcond threshold
   init 0b17ba & history clear 0aff30 */

void obd_nvm_full_reset(void)

{
  v_obd_dtc_slot_cnt = 10;
  obd_dtc_clear_id_or_all(0xffff);
  obd_simcond_thresh_init();
  obd_hist_clr_all();
  return;
}


/* ---- disassembly ----
0b0304  movb RL4,#0xa
0b0306  movb 0xc3d0,RL4
0b030a  mov r12,#0xffff
0b030e  calls 0x0b03dc
0b0312  calls 0x0b17ba
0b0316  calls 0x0aff30
0b031a  rets
*/
