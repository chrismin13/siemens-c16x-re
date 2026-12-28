// misf_crk_adapt_chk @ 0c713a  (26 bytes)

/* called from 0cab9e (slot 0): latches crank target-wheel adaptation error flag 0xFD58.12 if 0xE0E6
   != 0, then clears 0xE0E6 */

void misf_crk_adapt_chk(void)

{
  if (DAT_00e0e6._1_1_ == '\0' && (char)DAT_00e0e6 == '\0') {
    v_misf_map_flags = v_misf_map_flags & 0xefff;
  }
  else {
    v_misf_map_flags = v_misf_map_flags | 0x1000;
  }
  DAT_00e0e6 = 0;
  return;
}


/* ---- disassembly ----
0c713a  movbz r12,0xe0e7
0c713e  movbz r13,0xe0e6
0c7142  or r12,r13
0c7144  cmp r12,#0x1
0c7146  jmpr cc_SLT,0x0c714c
0c7148  bset 0xfd58.0xc
0c714a  jmpr cc_UC,0x0c714e
0c714c  LAB_0c714c: bclr 0xfd58.0xc
0c714e  LAB_0c714e: mov 0xe0e6,0xff1c
0c7152  rets
*/
