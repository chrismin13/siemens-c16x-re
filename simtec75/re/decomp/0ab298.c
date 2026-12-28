// fuel_start_adapt_lowbatt @ 0ab298  (54 bytes)

/* Start learning: counts in 0xC1CF, every 20 ms (0ce720 runs it on every second 10 ms pass), while
   the battery 0xCD3A is below 0x7041E (6.7 V) and the engine turns; at 0x70207 (8 = 0.16 s) it sets
   FD24.2, which stops the learning in 0aacec (0aad50). Not run any more once the learning has ended
   (FD22.10 clear, FD22.14 set) or if it is switched off (FD22.11) */

void fuel_start_adapt_lowbatt(void)

{
  if (((((v_mon_faults_b & 0x400) != 0) || ((v_mon_faults_b & 0x4000) == 0)) &&
      ((v_mon_faults_b & 0x800) == 0)) &&
     (((v_eng_flags & 1) == 0 && (v_ubatt < c_start_lowbatt_v)))) {
    if (DAT_00c1cf != 0xff) {
      DAT_00c1cf = DAT_00c1cf + 1;
    }
    if (c_start_lowbatt_cnt <= DAT_00c1cf) {
      DAT_00fd24 = DAT_00fd24 | 4;
    }
  }
  return;
}


/* ---- disassembly ----
0ab298  jb 0xfd22.0xa,0x0ab2a0
0ab29c  jb 0xfd22.0xe,0x0ab2cc
0ab2a0  LAB_0ab2a0: jb 0xfd22.0xb,0x0ab2cc
0ab2a4  jb 0xfdbe.0x0,0x0ab2cc
0ab2a8  movb RL1,0xcd3a
0ab2ac  cmpb RL1,0x41e
0ab2b0  jmpr cc_NC,0x0ab2cc
0ab2b2  movb RL1,0xc1cf
0ab2b6  cmpb RL1,#0xff
0ab2ba  jmpr cc_NC,0x0ab2c0
0ab2bc  subb 0xc1cf,0xff1e
0ab2c0  LAB_0ab2c0: movb RL1,0xc1cf
0ab2c4  cmpb RL1,0x207
0ab2c8  jmpr cc_C,0x0ab2cc
0ab2ca  bset 0xfd24.0x2
0ab2cc  LAB_0ab2cc: rets
*/
