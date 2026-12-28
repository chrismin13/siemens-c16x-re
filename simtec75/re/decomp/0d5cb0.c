// eng_segment_task @ 0d5cb0  (82 bytes)

/* Main engine task, once per half-turn (task 0x15): 0d4dec; above 4480 rpm (rpm/32 > 140) flips
   0xFD7A.7 so that some work runs only every second time; clears the one-time marks 0xFDC0;
   0xFDC2.8 = 0xFDC2.1 or .2 (0d5cce); and once per 10 ms (0xFD28.11, set in 0acf94) runs the pedal
   and full-load detection 0d566e and the engine state machine 0d997c. Then 0cf8a6, 0aacec, the
   immobiliser check (from 512 rpm, 0xFD36.1 = 0) and 0c2fc4 */

void eng_segment_task(void)

{
  sens_cadb_filter();
  if (v_rpm32 < 0x8d) {
    DAT_00fd7a = DAT_00fd7a & 0xff7f;
  }
  else {
    DAT_00fd7a = DAT_00fd7a & 0xff7f | ((DAT_00fd7a & 0x80) >> 7 ^ 1) << 7;
  }
  v_eng_trans_pulse = 0;
  v_eng_flags2 = v_eng_flags2 & 0xfeff | ((PSW & 4) >> 2) << 8;
  if ((v_mon_faults_c & 0x800) != 0) {
    eng_pedal_state_flags();
    eng_state_machine();
    v_mon_faults_c = v_mon_faults_c & 0xf7ff;
    DAT_00fd7a = DAT_00fd7a & 0xff7f;
  }
  fuel_start_adapt_seg();
  fuel_start_adapt();
  if ((0xf < v_rpm32) && ((v_can_flags & 2) == 0)) {
    imm_segment_check();
  }
  lam_ltft_cell_blend();
  return;
}


/* ---- disassembly ----
0d5cb0  calls 0x0d4dec
0d5cb4  movb RL1,0xcada
0d5cb8  cmpb RL1,#0x8c
0d5cbc  jmpr cc_ULE,0x0d5cc4
0d5cbe  bxor 0xfd7a.0x7,0xfd1e.0x0
0d5cc2  jmpr cc_UC,0x0d5cc6
0d5cc4  LAB_0d5cc4: bclr 0xfd7a.0x7
0d5cc6  LAB_0d5cc6: mov 0xfdc0,0xff1c
0d5cca  bcmp 0xfdc2.0x1,0xfdc2.0x2
0d5cce  bmov 0xfdc2.0x8,0xff10.0x2
0d5cd2  jnb 0xfd28.0xb,0x0d5ce2
0d5cd6  calls 0x0d566e
0d5cda  calls 0x0d997c
0d5cde  bclr 0xfd28.0xb
0d5ce0  bclr 0xfd7a.0x7
0d5ce2  LAB_0d5ce2: calls 0x0cf8a6
0d5ce6  calls 0x0aacec
0d5cea  movb RL1,0xcada
0d5cee  cmpb RL1,#0x10
0d5cf2  jmpr cc_C,0x0d5cfc
0d5cf4  jb 0xfd36.0x1,0x0d5cfc
0d5cf8  calls 0x0b1300
0d5cfc  LAB_0d5cfc: calls 0x0c2fc4
0d5d00  rets
*/
