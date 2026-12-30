// crk_diag_stop_reset @ 0ab07e  (26 bytes)

/* Engine-stop hook (0ddcb2): runs crk_diag_evt05_teeth 0ab12c once and resets CKP ADC peak-to-peak
   accumulators (0xE0F1=0, 0xCA36=0, 0xCA38=0x3FF, 0xCA3A=0) */

void crk_diag_stop_reset(void)

{
  crk_diag_evt05_teeth();
  v_ckp_adc_cnt = 0;
  v_ckp_adc_max = 0;
  v_ckp_adc_min = 0x3ff;
  v_ckp_adc_pp = 0;
  return;
}


/* ---- disassembly ----
0ab07e  calls 0x0ab12c
0ab082  movb 0xe0f1,0xff1c
0ab086  mov 0xca36,0xff1c
0ab08a  mov r4,#0x3ff
0ab08e  mov 0xca38,r4
0ab092  mov 0xca3a,0xff1c
0ab096  rets
*/
