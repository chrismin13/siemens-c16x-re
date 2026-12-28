// ign_isr_epilogue @ 09ffda  (10 bytes)

/* shared epilogue of the coil ISRs (pop MDL/MDH/MDC/CP, RETI); not a function */

void ign_isr_epilogue(void)

{
  return;
}


/* ---- disassembly ----
09ffda  pop 0xfe0e
09ffdc  pop 0xfe0c
09ffde  pop 0xff0e
09ffe0  pop 0xfe10
09ffe2  reti
*/
