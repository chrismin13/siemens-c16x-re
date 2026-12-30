// io_adc_stop @ 0e3064  (32 bytes)

/* ADC & tick stop: disable CC26IC (ESFR 0xF174) and CCM6, ADCON=0 twice, ADCIC=0; called from
   sys_hw_shutdown 0e9a18 (S75 094166) */

void io_adc_stop(void)

{
  ushort uVar1;
  
  uVar1 = SSCRIC;
  SSCRIC = uVar1 | 0xff;
  uVar1 = CCM6;
  CCM6 = uVar1 & 0xf0ff;
  uVar1 = ADCON;
  ADCON = uVar1 & 0xff;
  uVar1 = ADCON;
  ADCON = uVar1 | 0xff;
  uVar1 = ADCON;
  ADCON = uVar1 & 0xff;
  uVar1 = ADCON;
  ADCON = uVar1 | 0xff;
  uVar1 = ADCIC;
  ADCIC = uVar1 | 0xff;
  return;
}


/* ---- disassembly ----
0e3064  extr #0x1
0e3066  bfldl 0xff74,#0x0,#0xff
0e306a  bfldh 0xff26,#0xf,#0x0
0e306e  bfldh 0xffa0,#0xff,#0x0
0e3072  bfldl 0xffa0,#0x0,#0xff
0e3076  bfldh 0xffa0,#0xff,#0x0
0e307a  bfldl 0xffa0,#0x0,#0xff
0e307e  bfldl 0xff98,#0x0,#0xff
0e3082  rets
*/
