// evap_restart_req @ 0ac2de  (6 bytes)

/* request evap phase restart (set 0xFD28.0) */

void evap_restart_req(void)

{
  v_mon_faults_c = v_mon_faults_c | 1;
  v_evap_flags = v_evap_flags & 0xfeff;
  return;
}


/* ---- disassembly ----
0ac2de  bset 0xfd28.0x0
0ac2e0  bclr 0xfd26.0x8
0ac2e2  rets
*/
