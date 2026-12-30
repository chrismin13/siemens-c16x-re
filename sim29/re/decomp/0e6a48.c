// io_adc_lin_tab_init @ 0e6a48  (18 bytes)

/* Points v_maf_curve_ptr (0xF76A) to 256-entry MAF linearisation table m_maf_curve_data (0xF0D26)
   and resets segment min/max 0xF768=0xFFFF, 0xF766=0 (S75 0943e2) */

void io_adc_lin_tab_init(void)

{
  v_maf_curve_ptr = 0xd26;
  DAT_00f768 = 0xffff;
  DAT_00f766 = 0;
  return;
}


/* ---- disassembly ----
0e6a48  mov r4,#0xd26
0e6a4c  mov 0xf76a,r4
0e6a50  mov 0xf768,0xff1e
0e6a54  mov 0xf766,0xff1c
0e6a58  rets
*/
