// io_adc_lin_tab_init @ 0943e2  (34 bytes)

/* Points F69A/F69C at calibration table 0x7174A. The 1 ms interrupt uses it to linearise ADC
   channel 12 (0xF9B2) before averaging (0a1b02 to 0a1b12) */

void io_adc_lin_tab_init(void)

{
  DAT_00f69a = SUB32(&c_maf_adc_lin,0);
  DAT_00f69c = DPP0;
  return;
}


/* ---- disassembly ----
0943e2  mov r13,#0x174a
0943e6  mov r12,r13
0943e8  and r12,#0x3fff
0943ec  mov 0xf69a,r12
0943f0  mov r14,#0x174a
0943f4  mov r13,r14
0943f6  shr r13,#0xe
0943f8  shl r13,#0x1
0943fa  mov r13,[r13+#0xfe00]
0943fe  mov 0xf69c,r13
094402  rets
*/
