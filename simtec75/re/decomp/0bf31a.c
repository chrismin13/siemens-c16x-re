// cam_flt63_clear_cb @ 0bf31a  (18 bytes)

/* gap: fault-clear callback for id 0x63 (P0014 sym 7) -> calls cam_ex_diag_adapt_reset (0bf6a0) */

void cam_flt63_clear_cb(void)

{
  char cVar1;
  
  cVar1 = obd_fault_get_symptom(99);
  if (cVar1 == '\a') {
    cam_ex_diag_adapt_reset();
  }
  return;
}


/* ---- disassembly ----
0bf31a  mov r12,#0x63
0bf31e  calls 0x0b7460
0bf322  cmpb RL4,#0x7
0bf324  jmpr cc_NE,0x0bf32a
0bf326  calls 0x0bf6a0
0bf32a  LAB_0bf32a: rets
*/
