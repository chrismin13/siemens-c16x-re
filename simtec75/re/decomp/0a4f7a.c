// mon_qa_seq_init @ 0a4f7a  (14 bytes)

/* Clears the fault "pedal reading of ECU and monitoring chip differ" (0xFD20.0, inverse 0xFDFA.0)
   and its counter 0xC1A2; called from 0a63fe */

void mon_qa_seq_init(void)

{
  v_mon_faults_a = v_mon_faults_a & 0xfffe;
  v_mon_qa_seq_cnt = 0;
  v_mon_faults_cpl = v_mon_faults_cpl | 1;
  DAT_00c1a3 = 0xff;
  return;
}


/* ---- disassembly ----
0a4f7a  bclr 0xfd20.0x0
0a4f7c  movb 0xc1a2,0xff1c
0a4f80  bset 0xfdfa.0x0
0a4f82  movb 0xc1a3,0xff1e
0a4f86  rets
*/
