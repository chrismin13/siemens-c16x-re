// mon_init @ 09494a  (78 bytes)

/* calls all 19 L2 monitor init routines; called from boot/DTC clear 0dd90c & 0ddb62 (S75 0a63fe) */

void mon_init(void)

{
  mon_err_init();
  mon_prep_init();
  mon_ped2_init();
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
09494a  calls 0x096094
09494e  calls 0x0950b8
094952  calls 0x094074
094956  calls 0x09609a
09495a  calls 0x0959ec
09495e  calls 0x096444
094962  calls 0x095b48
094966  calls 0x0945a8
09496a  calls 0x096e4e
09496e  calls 0x096d1a
094972  calls 0x09595c
094976  calls 0x094100
09497a  calls 0x09429c
09497e  calls 0x096bd2
094982  calls 0x09619a
094986  calls 0x097078
09498a  calls 0x096330
09498e  calls 0x094418
094992  calls 0x094a9e
094996  rets
*/
