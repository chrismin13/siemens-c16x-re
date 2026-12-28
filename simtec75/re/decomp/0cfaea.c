// thr_tps_clear_cb @ 0cfaea  (30 bytes)

/* gap function (t_fault_paths[0x3C..0x3D] clear callback): clears TPS fault flags 0xFD6A.8..11 and
   plausibility integrators 0xCB6C/0xE4A4..0xE4AA */

void thr_tps_clear_cb(void)

{
  v_tps_start_flags = v_tps_start_flags & 0xf0ff;
  v_tps_plaus_cnt = 0;
  v_tps1_plaus_sum = 0;
  v_tps2_plaus_sum = 0;
  v_tps1_plaus_filt = 0;
  v_tps2_plaus_filt = 0;
  return;
}


/* ---- disassembly ----
0cfaea  bclr 0xfd6a.0x8
0cfaec  bclr 0xfd6a.0xa
0cfaee  bclr 0xfd6a.0xb
0cfaf0  bclr 0xfd6a.0x9
0cfaf2  movb 0xcb6c,0xff1c
0cfaf6  mov 0xe4a4,0xff1c
0cfafa  mov 0xe4a6,0xff1c
0cfafe  mov 0xe4a8,0xff1c
0cfb02  mov 0xe4aa,0xff1c
0cfb06  rets
*/
