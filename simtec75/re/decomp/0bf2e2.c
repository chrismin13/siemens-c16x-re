// cam_flt64_clear_cb @ 0bf2e2  (18 bytes)

/* gap: fault-clear callback for id 0x64 (P0011 sym 6) -> calls cam_in_diag_adapt_reset (0bf678) */

void cam_flt64_clear_cb(void)

{
  char cVar1;
  
  cVar1 = obd_fault_get_symptom(100);
  if (cVar1 == '\x06') {
    cam_in_diag_adapt_reset();
  }
  return;
}


/* ---- disassembly ----
0bf2e2  mov r12,#0x64
0bf2e6  calls 0x0b7460
0bf2ea  cmpb RL4,#0x6
0bf2ec  jmpr cc_NE,0x0bf2f2
0bf2ee  calls 0x0bf678
0bf2f2  LAB_0bf2f2: rets
*/
