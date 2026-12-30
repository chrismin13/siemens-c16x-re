// ign_coil_adc_peak_reset @ 0e638a  (18 bytes)

/* Resets two ignition coil diagnostic ADC peak words 0xF8B8 and 0xF8BA to 0x03FF at boot */

void ign_coil_adc_peak_reset(void)

{
  DAT_00f8b8 = 0x3ff;
  DAT_00f8ba = 0x3ff;
  return;
}


/* ---- disassembly ----
0e638a  mov r4,#0x3ff
0e638e  mov 0xf8b8,r4
0e6392  mov r5,#0x3ff
0e6396  mov 0xf8ba,r5
0e639a  rets
*/
