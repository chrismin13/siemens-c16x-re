// mon_rpm_init @ 0a54d0  (54 bytes)

/* WARNING: Removing unreachable block (ram,0x0a54ec) */
/* WARNING: Removing unreachable block (ram,0x0a54d8) */
/* WARNING: Removing unreachable block (ram,0x0a5500) */
/* init for mon_rpm_check: clears 0xFD28.8 and 0xC1E6/0xC1E7 with complements 0xC1E9/0xC1EA */

void mon_rpm_init(void)

{
  v_mon_faults_c = v_mon_faults_c & 0xfeff;
  v_mon_faults_cpl = v_mon_faults_cpl | 0x200;
  v_mon_rpm = 0;
  DAT_00c1e9 = 0xff;
  v_mon_rpm_cnt = 0;
  DAT_00c1ea = 0xff;
  return;
}


/* ---- disassembly ----
0a54d0  bclr 0xfd28.0x8
0a54d2  bset 0xfdfa.0x9
0a54d4  jnb 0xfd28.0x8,0x0a54dc
0a54d8  bset 0xfd94.0x7
0a54da  bclr 0xfdfe.0xb
0a54dc  LAB_0a54dc: movb 0xc1e6,0xff1c
0a54e0  movb 0xc1e9,0xff1e
0a54e4  movb RL1,0xc1e6
0a54e8  cmpb RL1,#0x0
0a54ea  jmpr cc_EQ,0x0a54f0
0a54ec  bset 0xfd94.0x7
0a54ee  bclr 0xfdfe.0xb
0a54f0  LAB_0a54f0: movb 0xc1e7,0xff1c
0a54f4  movb 0xc1ea,0xff1e
0a54f8  movb RL1,0xc1e7
0a54fc  cmpb RL1,#0x0
0a54fe  jmpr cc_EQ,0x0a5504
0a5500  bset 0xfd94.0x7
0a5502  bclr 0xfdfe.0xb
0a5504  LAB_0a5504: rets
*/
