// io_adc_init @ 0e302a  (58 bytes)

/* ADC init: flush ADDAT/ADDAT2, configure PEC0 (SRCP0=0xFEA0 -> DSTP0=0xD4E0, PECC0=0x2FF, 16-ch
   auto-scan), ADCIC=0x78, ADEIC=0x6B, start ADCON=0x2AF (S75 094000) */

void io_adc_init(void)

{
  undefined2 uVar1;
  
  uVar1 = ADDAT;
  v_adc_buf = uVar1;
  uVar1 = ADDAT;
  v_adc_buf = uVar1;
  uVar1 = ADDAT;
  v_adc_buf = uVar1;
  uVar1 = ADDAT;
  v_adc_buf = uVar1;
  v_adc_buf = 0;
  DAT_00fce2 = 0xd4e0;
  DAT_00fce0 = 0xfea0;
  PECC0 = 0x2ff;
  ADCIC = 0x78;
  ADEIC = 0x6b;
  ADCON = 0x2af;
  return;
}


/* ---- disassembly ----
0e302a  mov 0xd4e0,0xfea0
0e302e  extr #0x1
0e3030  mov 0xd4e0,0xfea0
0e3034  mov 0xd4e0,0xfea0
0e3038  extr #0x1
0e303a  mov 0xd4e0,0xfea0
0e303e  mov 0xd4e0,0xff1c
0e3042  mov r4,#0xd4e0
0e3046  mov 0xfce2,r4
0e304a  mov r5,#0xfea0
0e304e  mov 0xfce0,r5
0e3052  mov 0xfec0,#0x2ff
0e3056  mov 0xff98,#0x78
0e305a  mov 0xff9a,#0x6b
0e305e  mov 0xffa0,#0x2af
0e3062  rets
*/
