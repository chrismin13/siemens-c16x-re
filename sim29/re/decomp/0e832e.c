// io_kl15_wait_off @ 0e832e  (36 bytes)

/* Disables interrupts, selects single ADC ch4 (KL15), loops servicing WDT (0xEA01) until
   io_kl15_adc_check 0e8368 reports ignition off (< 0xB1) */

void io_kl15_wait_off(void)

{
  ushort uVar1;
  char cVar2;
  
  __atomic(3);
  uVar1 = PSW;
  PSW = uVar1 & 0xf7ff;
  ADCON = 4;
  uVar1 = ADCON;
  ADCON = uVar1 & 0xff7f;
  uVar1 = ADCON;
  ADCON = uVar1 | 0x80;
  while (cVar2 = io_kl15_adc_check(), cVar2 != '\0') {
    WDTCON = 0xea01;
    __service_watchdog();
  }
  return;
}


/* ---- disassembly ----
0e832e  atomic #0x3
0e8330  bclr 0xff10.0xb
0e8332  nop
0e8334  nop
0e8336  mov 0xffa0,#0x4
0e833a  bclr 0xffa0.0x7
0e833c  bset 0xffa0.0x7
0e833e  jmpr cc_UC,0x0e8348
0e8340  LAB_0e8340: mov 0xffae,#0xea01
0e8344  srvwdt
0e8348  LAB_0e8348: calls 0x0e8368
0e834c  cmpb RL4,#0x0
0e834e  jmpr cc_NE,0x0e8340
0e8350  rets
*/
