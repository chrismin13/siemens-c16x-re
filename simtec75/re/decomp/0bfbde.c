// cam_flush_enable @ 0bfbde  (48 bytes)

/* task 0x79 (100 ms): set FD50.10 when oil temp < -10 C, rpm < 512 and ubatt in window */

void cam_flush_enable(void)

{
  if ((((v_oil_temp < c_cam_flush_oil_max) && (v_rpm32 < c_cam_flush_rpm_max)) &&
      (c_cam_flush_ubatt_min < v_ubatt)) && (v_ubatt < c_cam_flush_ubatt_max)) {
    v_cam_flags = v_cam_flags | 0x400;
    return;
  }
  v_cam_flags = v_cam_flags & 0xfbff;
  return;
}


/* ---- disassembly ----
0bfbde  movb RL1,0xcb19
0bfbe2  cmpb RL1,0x3c3
0bfbe6  jmpr cc_NC,0x0bfc0a
0bfbe8  movb RL2,0xcada
0bfbec  cmpb RL2,0x249
0bfbf0  jmpr cc_NC,0x0bfc0a
0bfbf2  movb RL3,0x412
0bfbf6  cmpb RL3,0xcd3a
0bfbfa  jmpr cc_NC,0x0bfc0a
0bfbfc  movb RL4,0xcd3a
0bfc00  cmpb RL4,0x40b
0bfc04  jmpr cc_NC,0x0bfc0a
0bfc06  bset 0xfd50.0xa
0bfc08  rets
0bfc0a  LAB_0bfc0a: bclr 0xfd50.0xa
0bfc0c  rets
*/
