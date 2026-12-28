// io_pump_test_irq_stop @ 09c604  (14 bytes)

/* CORRECTS io_cc30_swint_stop: switches off CC30, the timer of the fuel pump relay test (see
   09c5f0) */

void io_pump_test_irq_stop(void)

{
  CC10IC = 0;
  __atomic(1);
  CCM7 = CCM7 & 0xf0ff;
  return;
}


/* ---- disassembly ----
09c604  extr #0x1
09c606  mov 0xff8c,#0x0
09c60a  atomic #0x1
09c60c  bfldh 0xff28,#0xf,#0x0
09c610  rets
*/
