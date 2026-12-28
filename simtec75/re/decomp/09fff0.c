// io_isr_cc10 @ 09fff0  (10 bytes)

/* CORRECTS io_isr_cc10 in 03_099.tsv: CC10 capture ISR (P2.10): when P3.1 set, latches 0xFD92.0 and
   clears P3.1 — throttle H-bridge overcurrent fault latch read/cleared every 5 ms by
   thr_diag_hbridge_5ms (0c7b78, P2118) */

void io_isr_cc10(void)

{
  if ((P3 & 2) != 0) {
    DAT_00fd92 = DAT_00fd92 | 1;
    P3 = P3 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
09fff0  jnb 0xffc4.0x1,0x09fff8
09fff4  bset 0xfd92.0x0
09fff6  bclr 0xffc4.0x1
09fff8  LAB_09fff8: reti
*/
