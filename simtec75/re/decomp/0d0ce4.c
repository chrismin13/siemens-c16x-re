// tq_cyl_cut_apply @ 0d0ce4  (34 bytes)

/* Hands the wanted skip pattern to the injection: 0xCB79 = 0xCBB6, which is a row number 0..8 in
   the mask table 0x7194A, not a number of cylinders. If it is not 0, sets 0xFD6C.11 and 0xFD6C.12
   (0d0cf0, 0d0cf2) and starts timer 0xF62C with cal 0x702EE (2.0 s); if 0, clears 0xFD6C.11
   (0d0cfe). Then calls fuel_cut_pattern (0bb0dc). Called every 10 ms from 0d3c68 and at engine stop
   from 0d3a1c */

void tq_cyl_cut_apply(void)

{
  DAT_00cb79 = v_cyl_cut_pattern_req;
  if (v_cyl_cut_pattern_req == '\0') {
    v_tq_ctrl_flags = v_tq_ctrl_flags & 0xf7ff;
  }
  else {
    v_tq_ctrl_flags = v_tq_ctrl_flags | 0x1800;
    DAT_00f62c = (ushort)c_cyl_cut_timer;
  }
  fuel_cut_pattern();
  return;
}


/* ---- disassembly ----
0d0ce4  movb RL1,0xcbb6
0d0ce8  movb 0xcb79,RL1
0d0cec  cmpb RL1,#0x0
0d0cee  jmpr cc_ULE,0x0d0cfe
0d0cf0  bset 0xfd6c.0xb
0d0cf2  bset 0xfd6c.0xc
0d0cf4  movbz r12,0x2ee
0d0cf8  mov 0xf62c,r12
0d0cfc  jmpr cc_UC,0x0d0d00
0d0cfe  LAB_0d0cfe: bclr 0xfd6c.0xb
0d0d00  LAB_0d0d00: calls 0x0bb0dc
0d0d04  rets
*/
