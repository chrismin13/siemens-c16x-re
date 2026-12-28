// knk_adapt_enable @ 0bff20  (36 bytes)

/* task 0x6B (100 ms): clear FD50.13 to enable knock adaptation once run_time >= 3 s or part load */

void knk_adapt_enable(void)

{
  if ((c_knk_adapt_en != '\0') &&
     ((c_knk_adapt_delay <= v_run_time_100ms ||
      ((((v_eng_flags & 4) == 0 && ((v_eng_flags & 0x10) == 0)) && ((v_eng_flags & 0x20) == 0))))))
  {
    v_cam_flags = v_cam_flags & 0xdfff;
    return;
  }
  v_cam_flags = v_cam_flags | 0x2000;
  return;
}


/* ---- disassembly ----
0bff20  movb RL1,0x2ce
0bff24  jmpr cc_EQ,0x0bff40
0bff26  movbz r12,0x310
0bff2a  cmp r12,0xe742
0bff2e  jmpr cc_ULE,0x0bff3c
0bff30  jb 0xfdbe.0x2,0x0bff40
0bff34  jb 0xfdbe.0x4,0x0bff40
0bff38  jb 0xfdbe.0x5,0x0bff40
0bff3c  LAB_0bff3c: bclr 0xfd50.0xd
0bff3e  rets
0bff40  LAB_0bff40: bset 0xfd50.0xd
0bff42  rets
*/
