// crk_rpm_init @ 0c7c1a  (6 bytes)

/* wrapper calling crk_rpm_reset (called by sens_cadb_filter_init 0d4e24) */

void crk_rpm_init(void)

{
  crk_rpm_reset();
  return;
}


/* ---- disassembly ----
0c7c1a  calls 0x0c7be6
0c7c1e  rets
*/
