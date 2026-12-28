// sens_cadb_filter_init @ 0d4e24  (14 bytes)

/* engine-stop init (from 0d97a8): calls 0c7c1a and clears CBD0 and CBD1 */

void sens_cadb_filter_init(void)

{
  crk_rpm_init();
  DAT_00cbd0 = 0;
  DAT_00cbd1 = 0;
  return;
}


/* ---- disassembly ----
0d4e24  calls 0x0c7c1a
0d4e28  movb 0xcbd0,0xff1c
0d4e2c  movb 0xcbd1,0xff1c
0d4e30  rets
*/
