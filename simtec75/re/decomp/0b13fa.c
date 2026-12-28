// imm_response_timeout_cb @ 0b13fa  (54 bytes)

/* immobiliser: no valid answer within 2 s (callback of timer 0xF60A, program table 0x92E10):
   withdraws the release, blocks the engine and sets 0xFD34.13 so that obd_immo_diag can store a
   fault. CORRECTS imm_relearn_start in 05_0aa.tsv: nothing is learned here */

void imm_response_timeout_cb(void)

{
  if ((v_can_flags & 0x20) == 0) {
    if (DAT_00cc80 != -1) {
      DAT_00cca3 = 0;
      DAT_00fd34 = DAT_00fd34 & 0xe7ff;
      imm_block_engine();
    }
    DAT_00cc9e = DAT_00cc9e & 0xf3 | 0x40;
    DAT_00fd34 = DAT_00fd34 | 0x2000;
  }
  return;
}


/* ---- disassembly ----
0b13fa  jb 0xfd36.0x5,0x0b142e
0b13fe  movb RL1,0xcc80
0b1402  cmpb RL1,#0xff
0b1406  jmpr cc_EQ,0x0b1414
0b1408  movb 0xcca3,0xff1c
0b140c  bclr 0xfd34.0xb
0b140e  bclr 0xfd34.0xc
0b1410  calls 0x0b1430
0b1414  LAB_0b1414: movb RL1,#0x40
0b1418  orb 0xcc9e,RL1
0b141c  movb RL2,#0xf7
0b1420  andb 0xcc9e,RL2
0b1424  movb RL3,#0xfb
0b1428  andb 0xcc9e,RL3
0b142c  bset 0xfd34.0xd
0b142e  LAB_0b142e: rets
*/
