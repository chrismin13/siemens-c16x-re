// air_pratio_high_hyst @ 0c4e94  (32 bytes)

/* hysteresis on pressure ratio 0xD6FE vs 0x706A6 (hyst 0x706A8): sets 0xFD54.9 when p_ratio high
   (enables baro PI, disables air-path PI) */

void air_pratio_high_hyst(void)

{
  if (v_air_pratio <= c_pratio_high - c_pratio_high_hyst) {
    v_air_flags = v_air_flags & 0xfdff;
    return;
  }
  if (c_pratio_high < v_air_pratio) {
    v_air_flags = v_air_flags | 0x200;
  }
  return;
}


/* ---- disassembly ----
0c4e94  mov r12,0x6a6
0c4e98  sub r12,0x6a8
0c4e9c  cmp r12,0xd6fe
0c4ea0  jmpr cc_C,0x0c4ea6
0c4ea2  bclr 0xfd54.0x9
0c4ea4  ret
0c4ea6  LAB_0c4ea6: mov r12,0xd6fe
0c4eaa  cmp r12,0x6a6
0c4eae  jmpr cc_ULE,0x0c4eb2
0c4eb0  bset 0xfd54.0x9
0c4eb2  LAB_0c4eb2: ret
*/
