// cam_flt65_clear_cb @ 0bf32c  (20 bytes)

/* gap: fault-clear callback for id 0x65 (P0014 sym 8) -> calls cam_ex_diag_adapt_reset (0bf6a0) */

void cam_flt65_clear_cb(void)

{
  char cVar1;
  
  cVar1 = obd_fault_get_symptom(0x65);
  if (cVar1 == '\b') {
    cam_ex_diag_adapt_reset();
  }
  return;
}


/* ---- disassembly ----
0bf32c  mov r12,#0x65
0bf330  calls 0x0b7460
0bf334  cmpb RL4,#0x8
0bf338  jmpr cc_NE,0x0bf33e
0bf33a  calls 0x0bf6a0
0bf33e  LAB_0bf33e: rets
*/
