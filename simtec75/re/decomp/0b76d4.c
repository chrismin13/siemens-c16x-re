// obd_fault_count_stable @ 0b76d4  (44 bytes)

/* Task 0x49, every 100 ms (pointer 9301c): copies the number of stored faults to 0xC81B once it has
   not changed for 702f9 = 1.0 s. No effect: nothing reads 0xC81B */

void obd_fault_count_stable(void)

{
  if (v_flt_count != v_flt_count_prev) {
    v_flt_count_stable_tmr = c_flt_count_stable;
    v_flt_count_prev = v_flt_count;
  }
  if (v_flt_count_stable_tmr != '\0') {
    v_flt_count_stable_tmr = v_flt_count_stable_tmr + -1;
    return;
  }
  v_flt_count_stable = v_flt_count_prev;
  return;
}


/* ---- disassembly ----
0b76d4  movb RL1,0xc81a
0b76d8  cmpb RL1,0xc896
0b76dc  jmpr cc_EQ,0x0b76ea
0b76de  movb RL2,0x2f9
0b76e2  movb 0xc895,RL2
0b76e6  movb 0xc896,RL1
0b76ea  LAB_0b76ea: movb RL1,0xc895
0b76ee  jmpr cc_EQ,0x0b76f6
0b76f0  addb 0xc895,0xff1e
0b76f4  rets
0b76f6  LAB_0b76f6: movb RL1,0xc896
0b76fa  movb 0xc81b,RL1
0b76fe  rets
*/
