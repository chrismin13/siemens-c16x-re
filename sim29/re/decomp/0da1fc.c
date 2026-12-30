// tq_coord_lim_init @ 0da1fc  (18 bytes)

/* boot init (0dd90c): seeds v_tq_etc_fault_lim (0xD3F8)=0xF20DE (32767) and v_tq_etc_fault_cap
   (0xD416)=0xF20D6 (2560) */

void tq_coord_lim_init(void)

{
  v_tq_etc_fault_lim = c_tq_etc_normal_lim;
  v_tq_etc_fault_cap = c_tq_etc_fault_lim_hi;
  return;
}


/* ---- disassembly ----
0da1fc  mov r4,0x20de
0da200  mov 0xd3f8,r4
0da204  mov r5,0x20d6
0da208  mov 0xd416,r5
0da20c  rets
*/
