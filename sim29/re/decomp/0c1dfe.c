// knk_adc_sample_read @ 0c1dfe  (16 bytes)

/* Stores v_adc_knk_int >> 2 into current firing cylinder's knock integrator byte
   0xE1FF[v_knk_cyl_idx] */

void knk_adc_sample_read(void)

{
  ushort uVar1;
  
  uVar1 = v_adc_knk_int;
  (&v_knk_int_cyl)[v_knk_cyl_idx] = (char)(uVar1 >> 2);
  return;
}


/* ---- disassembly ----
0c1dfe  mov r4,0xf908
0c1e02  shr r4,#0x2
0c1e04  movbz r5,0xf429
0c1e08  movb [r5+#0xe1ff],RL4
0c1e0c  ret
*/
