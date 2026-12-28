// tq_cyl_cut_clear_flag @ 0d0d06  (4 bytes)

/* Clears the "cylinders were cut" flag 0xFD6C.12 when its timer 0xF62C (100 ms ticks, loaded from
   0x702EE = 2.0 s by tq_cyl_cut_apply 0d0ce4) runs out; from then closed-loop mixture control may
   work again (0da456). Called through the timer table entry 0x92E54 */

void tq_cyl_cut_clear_flag(void)

{
  v_tq_ctrl_flags = v_tq_ctrl_flags & 0xefff;
  return;
}


/* ---- disassembly ----
0d0d06  bclr 0xfd6c.0xc
0d0d08  rets
*/
