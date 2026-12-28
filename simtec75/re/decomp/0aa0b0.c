// misf_rough_blend_init @ 0aa0b0  (22 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* engine stopped: clears the values of misf_rough_blend_model (0xCF60, 0xCF90, 0xCF92/94,
   0xFD20.15, 0xFD22.0). CORRECTS cool_heat_input_init in 04_0a5.tsv: it belongs to the misfire
   roughness model, not to cooling. That model is switched off by stock calibration */

void misf_rough_blend_init(void)

{
  _DAT_00cf92 = 0;
  DAT_00cf94 = 0;
  v_misf_rough_blend = 0;
  DAT_00cf90 = 0;
  v_mon_faults_a = v_mon_faults_a & 0x7fff;
  v_mon_faults_b = v_mon_faults_b & 0xfffe;
  return;
}


/* ---- disassembly ----
0aa0b0  mov 0xcf92,0xff1c
0aa0b4  mov 0xcf94,0xff1c
0aa0b8  mov 0xcf60,0xff1c
0aa0bc  mov 0xcf90,0xff1c
0aa0c0  bclr 0xfd20.0xf
0aa0c2  bclr 0xfd22.0x0
0aa0c4  rets
*/
