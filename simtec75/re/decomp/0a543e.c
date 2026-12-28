// mon_limp_rpm_init @ 0a543e  (34 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5446) */
/* WARNING: Removing unreachable block (ram,0x0a545a) */
/* init for mon_limp_rpm_check: clears 0xFD22.6 and counter 0xC1C9/0xC1CA */

void mon_limp_rpm_init(void)

{
  v_mon_faults_b = v_mon_faults_b & 0xffbf;
  v_mon_faults_cpl = v_mon_faults_cpl | 0x100;
  v_mon_injcut_cnt = 0;
  DAT_00c1ca = 0xff;
  return;
}


/* ---- disassembly ----
0a543e  bclr 0xfd22.0x6
0a5440  bset 0xfdfa.0x8
0a5442  jnb 0xfd22.0x6,0x0a544a
0a5446  bset 0xfd94.0x7
0a5448  bclr 0xfdfe.0xb
0a544a  LAB_0a544a: movb 0xc1c9,0xff1c
0a544e  movb 0xc1ca,0xff1e
0a5452  movb RL1,0xc1c9
0a5456  cmpb RL1,#0x0
0a5458  jmpr cc_EQ,0x0a545e
0a545a  bset 0xfd94.0x7
0a545c  bclr 0xfdfe.0xb
0a545e  LAB_0a545e: rets
*/
