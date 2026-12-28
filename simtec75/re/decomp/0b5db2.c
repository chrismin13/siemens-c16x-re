// misf_warmup_blend_init @ 0b5db2  (10 bytes)

/* ignition switched on: clears 0xFD42.10 to .13, the state bits of misf_warmup_blend /
   misf_rough_blend_model. CORRECTS cool_thst_flags_init in 06_0b2.tsv: nothing to do with the
   thermostat. That function is switched off by stock calibration */

void misf_warmup_blend_init(void)

{
  v_drv_flags2 = v_drv_flags2 & 0xc3ff;
  return;
}


/* ---- disassembly ----
0b5db2  bclr 0xfd42.0xb
0b5db4  bclr 0xfd42.0xd
0b5db6  bclr 0xfd42.0xc
0b5db8  bclr 0xfd42.0xa
0b5dba  rets
*/
