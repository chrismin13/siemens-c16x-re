// sens_ect_adc_filter @ 0cf70c  (26 bytes)

/* called by tq_task_84_ect_fc (10 ms): filters raw ECT ADC 0xF9B8 into 0xE47A with gain cal 0x7053E
   (=0xFFFF, unfiltered) */

void sens_ect_adc_filter(void)

{
  v_ect_adc_filt = lib_lerp_u16(v_ect_adc_filt,DAT_00f9b8 & 0x3ff,c_ect_adc_filt);
  return;
}


/* ---- disassembly ----
0cf70c  mov r12,0xe47a
0cf710  mov r13,0xf9b8
0cf714  and r13,#0x3ff
0cf718  mov r14,0x53e
0cf71c  calls 0x0a438a
0cf720  mov 0xe47a,r4
0cf724  rets
*/
