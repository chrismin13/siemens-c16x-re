// tq_revlim_target_init @ 0c8828  (52 bytes)

/* startup init (0ce88e): sets all 9 rpm/32 caps 0xCAE7..CAEF = 0xFF, v_rpm_limit 0xE1C0 = 0x1FE0
   (8160 rpm), clears 0xFD5E.11..13 */

void tq_revlim_target_init(void)

{
  v_revlim_cam_limp = 0xff;
  v_revlim_crk_limp = 0xff;
  v_revlim_auto_stall = 0xff;
  v_revlim_overheat = 0xff;
  v_revlim_mon_limp = 0xff;
  v_revlim_thr_limp = 0xff;
  v_revlim_auto_pn = 0xff;
  v_revlim_vss_flt = 0xff;
  v_revlim_standstill = 0xff;
  v_rpm_limit = 0x1fe0;
  v_idle_revlim_flags = v_idle_revlim_flags & 0xc7ff;
  return;
}


/* ---- disassembly ----
0c8828  movb 0xcaef,0xff1e
0c882c  movb 0xcaee,0xff1e
0c8830  movb 0xcaec,0xff1e
0c8834  movb 0xcaed,0xff1e
0c8838  movb 0xcaeb,0xff1e
0c883c  movb 0xcaea,0xff1e
0c8840  movb 0xcae8,0xff1e
0c8844  movb 0xcae9,0xff1e
0c8848  movb 0xcae7,0xff1e
0c884c  mov r12,#0x1fe0
0c8850  mov 0xe1c0,r12
0c8854  bclr 0xfd5e.0xb
0c8856  bclr 0xfd5e.0xd
0c8858  bclr 0xfd5e.0xc
0c885a  rets
*/
