// eng_first_tooth_init @ 0d978e  (26 bytes)

/* First crankshaft tooth of a start (from 0dfb04): prepares torque loss, idle approach (0c7db6),
   start temperatures (0cf726), cooling checks and others. Runs at the beginning of a start, not
   when the engine stops (old name eng_stop_init_a) */

void eng_first_tooth_init(void)

{
  tq_loss_start_temp();
  idle_runup_init();
  sens_temp_start_relatch();
  cat_dewpoint_reset();
  cool_temp_rat_init();
  air_baro_keyon_seed();
  return;
}


/* ---- disassembly ----
0d978e  calls 0x0d35e8
0d9792  calls 0x0c7db6
0d9796  calls 0x0cf726
0d979a  calls 0x0ce906
0d979e  calls 0x0a9d1e
0d97a2  calls 0x0c4a0c
0d97a6  rets
*/
