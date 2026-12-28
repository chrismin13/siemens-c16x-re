// io_adc_stop @ 094166  (14 bytes)

/* ADCON=0 twice, ADCIC=0 (ADC off; shutdown / flash entry table 0x90420) */

void io_adc_stop(void)

{
  ADCON = 0;
  ADCIC = 0;
  return;
}


/* ---- disassembly ----
094166  mov 0xffa0,#0x0
09416a  mov 0xffa0,#0x0
09416e  mov 0xff98,#0x0
094172  rets
*/
