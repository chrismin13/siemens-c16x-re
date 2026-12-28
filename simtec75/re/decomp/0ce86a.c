// tq_task_8d_seg_cut @ 0ce86a  (14 bytes)

/* task 0x8D (segment Q1): ign_start_adv (if cranking), tq_cyl_cut_eff */

void tq_task_8d_seg_cut(void)

{
  if ((v_eng_flags & 2) != 0) {
    ign_start_adv();
  }
  tq_cyl_cut_eff();
  return;
}


/* ---- disassembly ----
0ce86a  jnb 0xfdbe.0x1,0x0ce872
0ce86e  calls 0x0aa2d6
0ce872  LAB_0ce872: calls 0x0d3c70
0ce876  rets
*/
