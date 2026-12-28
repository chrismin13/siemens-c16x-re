// mon_init @ 0a63fe  (78 bytes)

/* calls all 14 mon_*_init functions (from obd_dtc_clear, boot 0dcd76/0dfbd8/0dfd7c); clears all
   latched L2 faults */

void mon_init(void)

{
  mon_err_init();
  mon_prep_init();
  mon_qa_seq_init();
  mon_coolant_init();
  mon_rpm_init();
  mon_idle_tq_init();
  mon_pedal_init();
  mon_load_plaus_init();
  mon_min_tq_init();
  mon_max_tq_init();
  mon_limp_rpm_init();
  mon_ext_tq_init();
  mon_cruise_init();
  mon_loss_tq_init();
  mon_tq_actual_init();
  mon_perm_tq_init();
  mon_tq_cmp_init();
  mon_reaction_init();
  mon_freeze_init();
  return;
}


/* ---- disassembly ----
0a63fe  calls 0x0a54ca
0a6402  calls 0x0a6856
0a6406  calls 0x0a4f7a
0a640a  calls 0x0a57da
0a640e  calls 0x0a54d0
0a6412  calls 0x0a7772
0a6416  calls 0x0a55f2
0a641a  calls 0x0a517e
0a641e  calls 0x0a8260
0a6422  calls 0x0a8172
0a6426  calls 0x0a543e
0a642a  calls 0x0a5968
0a642e  calls 0x0a5fa0
0a6432  calls 0x0a7e68
0a6436  calls 0x0a7534
0a643a  calls 0x0a85da
0a643e  calls 0x0a58b4
0a6442  calls 0x0a5002
0a6446  calls 0x0a656a
0a644a  rets
*/
