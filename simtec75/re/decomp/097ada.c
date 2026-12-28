// sys_hw_resume @ 097ada  (16 bytes)

/* Starts the hardware again after a flash write: clock tick 096538, interrupts on, ignition input
   0941e8, ADC 094000. Reached through pointer 0x9042C and called after each settings write (0b2190,
   0b7faa, 0b98a4, 0d4ef4, 0dcfb4) */

void sys_hw_resume(void)

{
  sys_tick_init();
  PSW = PSW | 0x800;
  io_kl15_init();
  io_adc_init();
  return;
}


/* ---- disassembly ----
097ada  calls 0x096538
097ade  bset 0xff10.0xb
097ae0  calls 0x0941e8
097ae4  calls 0x094000
097ae8  rets
*/
