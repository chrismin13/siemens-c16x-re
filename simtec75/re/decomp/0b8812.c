// diag_dpid_sched_reset @ 0b8812  (36 bytes)

/* Stops all data lists a tester has asked for with $AA: clears the three list bits 5 to 7 of D0D2
   (not C8C6 as the old text said) and the counters C8C8, C8E4, C8E6, C8E7 = 0, C8C9 and C8E5 = 15.
   Called by the $20 routine 0d8fb2 */

void diag_dpid_sched_reset(void)

{
  v_dpid_flags = v_dpid_flags & 0x1f;
  DAT_00c8c8 = 0;
  DAT_00c8c9 = 0xf;
  DAT_00c8e4 = 0;
  DAT_00c8e5 = 0xf;
  DAT_00c8e6 = 0;
  DAT_00c8e7 = 0;
  return;
}


/* ---- disassembly ----
0b8812  movb RL1,#0x1f
0b8816  andb 0xd0d2,RL1
0b881a  movb 0xc8c8,0xff1c
0b881e  movb RL2,#0xf
0b8820  movb 0xc8c9,RL2
0b8824  movb 0xc8e4,0xff1c
0b8828  movb 0xc8e5,RL2
0b882c  movb 0xc8e6,0xff1c
0b8830  movb 0xc8e7,0xff1c
0b8834  rets
*/
