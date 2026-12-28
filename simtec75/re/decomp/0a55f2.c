// mon_pedal_init @ 0a55f2  (26 bytes)

/* init for mon_pedal_check: clears 0xFD28.9/.10 and 0xC1EB/0xC1ED with complements */

void mon_pedal_init(void)

{
  v_mon_faults_c = v_mon_faults_c & 63999;
  v_mon_pedal_cnt = 0;
  v_mon_pedal = 0;
  v_mon_faults_cpl = v_mon_faults_cpl | 0xc00;
  DAT_00c1ee = 0xff;
  DAT_00c1ec = 0xff;
  return;
}


/* ---- disassembly ----
0a55f2  bclr 0xfd28.0xa
0a55f4  bclr 0xfd28.0x9
0a55f6  movb 0xc1ed,0xff1c
0a55fa  movb 0xc1eb,0xff1c
0a55fe  bset 0xfdfa.0xb
0a5600  bset 0xfdfa.0xa
0a5602  movb 0xc1ee,0xff1e
0a5606  movb 0xc1ec,0xff1e
0a560a  rets
*/
