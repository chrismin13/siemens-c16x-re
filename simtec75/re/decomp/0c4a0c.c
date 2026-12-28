// air_baro_keyon_seed @ 0c4a0c  (44 bytes)

/* engine-stop/key-on init: once per cold RAM (0c66d4), seeds baro 0xD74E/0xD706 from MAP 0xE0DA if
   MAP enabled (0x704A7) and within 0x7050E..0x7050C */

void air_baro_keyon_seed(void)

{
  if (((((v_air_sens_flags & 0x400) == 0) && (c_air_map_en != '\0')) &&
      (air_baro_coldboot_once(), (PSW & 0x40) != 0)) &&
     ((c_air_baro_min < v_map_pres && (v_map_pres < c_air_baro_max)))) {
    v_air_p_amb = v_map_pres;
    v_air_baro_nvm = v_map_pres;
  }
  return;
}


/* ---- disassembly ----
0c4a0c  jb 0xfd56.0xa,0x0c4a36
0c4a10  movb RL1,0x4a7
0c4a14  jmpr cc_EQ,0x0c4a36
0c4a16  calls 0x0c66d4
0c4a1a  jnb 0xff10.0x6,0x0c4a36
0c4a1e  mov r12,0xe0da
0c4a22  cmp r12,0x50e
0c4a26  jmpr cc_ULE,0x0c4a36
0c4a28  cmp r12,0x50c
0c4a2c  jmpr cc_NC,0x0c4a36
0c4a2e  mov 0xd706,r12
0c4a32  mov 0xd74e,r12
0c4a36  LAB_0c4a36: rets
*/
