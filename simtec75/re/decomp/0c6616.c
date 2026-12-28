// sens_map_init_sample @ 0c6616  (64 bytes)

/* startup init (0ce88e): averages initial MAP ADC accumulator 0xFCB2..FCBC -> 0xE0DC and converts
   via 0x91F0C -> 0xE0DA */

void sens_map_init_sample(void)

{
  if ((DAT_00fd18 & 1) == 0) {
    v_map_adc = lib_div_u32_u16_rnd_sat(DAT_00fcb2,DAT_00fcb4,DAT_00fcb6);
  }
  else {
    v_map_adc = lib_div_u32_u16_rnd_sat(DAT_00fcb8,DAT_00fcba,DAT_00fcbc);
  }
  v_map_pres = lib_map1d_u16_x16(0x9f0c,v_map_adc);
  return;
}


/* ---- disassembly ----
0c6616  jb 0xfd18.0x0,0x0c6630
0c661a  mov r12,0xfcb2
0c661e  mov r13,0xfcb4
0c6622  mov r14,0xfcb6
0c6626  calls 0x0a4528
0c662a  mov 0xe0dc,r4
0c662e  jmpr cc_UC,0x0c6644
0c6630  LAB_0c6630: mov r12,0xfcb8
0c6634  mov r13,0xfcba
0c6638  mov r14,0xfcbc
0c663c  calls 0x0a4528
0c6640  mov 0xe0dc,r4
0c6644  LAB_0c6644: mov r12,#0x9f0c
0c6648  mov r13,0xe0dc
0c664c  calls 0x0a363a
0c6650  mov 0xe0da,r4
0c6654  rets
*/
