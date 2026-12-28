// io_pump_test_irq_init @ 09c5f0  (20 bytes)

/* CORRECTS io_cc30_swint_init: CC30 is a one-shot timer for the test of the fuel pump relay output,
   not a software interrupt. Here: compare off, CC30IC = 0x46. The test 0da6cc pulls P7.6 low
   (0da736) and starts CC30 for 0x70 ticks (0.6 ms, 0da738 to 0da742); the interrupt 0a2620 then
   reads the feedback P4.4 and puts P7.6 back to what FDE8.14 asks */

void io_pump_test_irq_init(void)

{
  __atomic(1);
  CCM7 = CCM7 & 0xf0ff;
  CC10IC = 0x46;
  return;
}


/* ---- disassembly ----
09c5f0  extr #0x1
09c5f2  mov 0xff8c,#0x0
09c5f6  atomic #0x1
09c5f8  bfldh 0xff28,#0xf,#0x0
09c5fc  extr #0x1
09c5fe  mov 0xff8c,#0x46
09c602  rets
*/
