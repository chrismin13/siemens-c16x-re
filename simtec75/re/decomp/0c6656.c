// sens_map_seg_task @ 0c6656  (86 bytes)

/* task 0x00 (segment Q1) & from 0c66ac: averages MAP ADC bank -> 0xE0DC, converts via 0x91F0C ->
   raw 0xE0DE / working 0xE0DA (fallback to modeled 0xD702 if MAP fault 0xFD56.10), calls 0c67a2 */

void sens_map_seg_task(void)

{
  if ((DAT_00fd18 & 1) == 0) {
    v_map_adc = lib_div_u32_u16_rnd_sat(DAT_00fcb8,DAT_00fcba,DAT_00fcbc);
  }
  else {
    v_map_adc = lib_div_u32_u16_rnd_sat(DAT_00fcb2,DAT_00fcb4,DAT_00fcb6);
  }
  v_map_pres_raw = lib_map1d_u16_x16(0x9f0c,v_map_adc);
  v_map_pres = v_map_pres_raw;
  if ((v_air_sens_flags & 0x400) != 0) {
    v_map_pres = v_air_p_man;
  }
  sens_map_grad_filter();
  return;
}


/* ---- disassembly ----
0c6656  jnb 0xfd18.0x0,0x0c6670
0c665a  mov r12,0xfcb2
0c665e  mov r13,0xfcb4
0c6662  mov r14,0xfcb6
0c6666  calls 0x0a4528
0c666a  mov 0xe0dc,r4
0c666e  jmpr cc_UC,0x0c6684
0c6670  LAB_0c6670: mov r12,0xfcb8
0c6674  mov r13,0xfcba
0c6678  mov r14,0xfcbc
0c667c  calls 0x0a4528
0c6680  mov 0xe0dc,r4
0c6684  LAB_0c6684: mov r12,#0x9f0c
0c6688  mov r13,0xe0dc
0c668c  calls 0x0a363a
0c6690  mov 0xe0de,r4
0c6694  jb 0xfd56.0xa,0x0c669e
0c6698  mov 0xe0da,r4
0c669c  jmpr cc_UC,0x0c66a6
0c669e  LAB_0c669e: mov r12,0xd702
0c66a2  mov 0xe0da,r12
0c66a6  LAB_0c66a6: calls 0x0c67a2
0c66aa  rets
*/
