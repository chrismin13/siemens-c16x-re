// mon_tq_cmp_init @ 0a58b4  (14 bytes)

/* init for mon_tq_cmp_check: clears 0xFD28.15 and counter 0xC1FD/0xC1FE */

void mon_tq_cmp_init(void)

{
  v_mon_faults_c = v_mon_faults_c & 0x7fff;
  v_mon_tq_cmp_cnt = 0;
  v_mon_faults_cpl = v_mon_faults_cpl | 0x1000;
  DAT_00c1fe = 0xff;
  return;
}


/* ---- disassembly ----
0a58b4  bclr 0xfd28.0xf
0a58b6  movb 0xc1fd,0xff1c
0a58ba  bset 0xfdfa.0xc
0a58bc  movb 0xc1fe,0xff1e
0a58c0  rets
*/
