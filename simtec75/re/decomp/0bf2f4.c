// cam_flt66_clear_cb @ 0bf2f4  (20 bytes)

/* gap: fault-clear callback for id 0x66 (P0011 sym 8) -> calls cam_in_diag_adapt_reset (0bf678) */

void cam_flt66_clear_cb(void)

{
  char cVar1;
  
  cVar1 = obd_fault_get_symptom(0x66);
  if (cVar1 == '\b') {
    cam_in_diag_adapt_reset();
  }
  return;
}


/* ---- disassembly ----
0bf2f4  mov r12,#0x66
0bf2f8  calls 0x0b7460
0bf2fc  cmpb RL4,#0x8
0bf300  jmpr cc_NE,0x0bf306
0bf302  calls 0x0bf678
0bf306  LAB_0bf306: rets
*/
