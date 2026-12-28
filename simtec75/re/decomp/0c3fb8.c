// sens_oil_lvl_delay_cb @ 0c3fb8  (42 bytes)

/* 1 s soft-timer callback (0xF67C): decrements oil-level warm-up delay 0xCA7C once FD8A.11 and oil
   temp 0xCB19 >= 703ce (50 C) */

void sens_oil_lvl_delay_cb(void)

{
  if (v_oil_lvl_delay != '\0') {
    if (((v_pwr_flags & 0x800) != 0) && (c_oil_lvl_temp_min <= v_oil_temp)) {
      v_air_flags = v_air_flags | 1;
    }
    if ((v_air_flags & 1) != 0) {
      v_oil_lvl_delay = v_oil_lvl_delay + -1;
    }
    DAT_00f67c = 1;
    return;
  }
  v_air_flags = v_air_flags & 0xfffe;
  return;
}


/* ---- disassembly ----
0c3fb8  movb RL1,0xca7c
0c3fbc  jmpr cc_EQ,0x0c3fde
0c3fbe  jnb 0xfd8a.0xb,0x0c3fce
0c3fc2  movb RL2,0xcb19
0c3fc6  cmpb RL2,0x3ce
0c3fca  jmpr cc_C,0x0c3fce
0c3fcc  bset 0xfd54.0x0
0c3fce  LAB_0c3fce: jnb 0xfd54.0x0,0x0c3fd6
0c3fd2  addb 0xca7c,0xff1e
0c3fd6  LAB_0c3fd6: mov r12,#0x1
0c3fd8  mov 0xf67c,r12
0c3fdc  rets
0c3fde  LAB_0c3fde: bclr 0xfd54.0x0
0c3fe0  rets
*/
