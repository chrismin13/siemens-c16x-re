// cam_flt62_clear_cb @ 0bf308  (18 bytes)

/* gap: fault-clear callback for id 0x62 (P0014 sym 6) -> calls cam_ex_diag_adapt_reset (0bf6a0) */

void cam_flt62_clear_cb(void)

{
  char cVar1;
  
  cVar1 = obd_fault_get_symptom(0x62);
  if (cVar1 == '\x06') {
    cam_ex_diag_adapt_reset();
  }
  return;
}


/* ---- disassembly ----
0bf308  mov r12,#0x62
0bf30c  calls 0x0b7460
0bf310  cmpb RL4,#0x6
0bf312  jmpr cc_NE,0x0bf318
0bf314  calls 0x0bf6a0
0bf318  LAB_0bf318: rets
*/
