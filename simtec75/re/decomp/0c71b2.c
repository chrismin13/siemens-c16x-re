// misf_peak_update @ 0c71b2  (38 bytes)

/* updates persisted peak misfire counts 0xE10E (from 0xE10A) and 0xE110 (from 0xE10C) */

void misf_peak_update(void)

{
  if (v_misf_cat_peak_nvm <= v_misf_cat_peak_dc) {
    v_misf_cat_peak_nvm = v_misf_cat_peak_dc;
  }
  if (v_misf_emiss_peak_nvm <= v_misf_emiss_peak_dc) {
    v_misf_emiss_peak_nvm = v_misf_emiss_peak_dc;
  }
  return;
}


/* ---- disassembly ----
0c71b2  mov r12,0xe10e
0c71b6  cmp r12,0xe10a
0c71ba  jmpr cc_UGT,0x0c71c4
0c71bc  mov r13,0xe10a
0c71c0  mov 0xe10e,r13
0c71c4  LAB_0c71c4: mov r12,0xe110
0c71c8  cmp r12,0xe10c
0c71cc  jmpr cc_UGT,0x0c71d6
0c71ce  mov r13,0xe10c
0c71d2  mov 0xe110,r13
0c71d6  LAB_0c71d6: rets
*/
