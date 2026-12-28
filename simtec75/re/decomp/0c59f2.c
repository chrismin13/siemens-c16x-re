// air_ve_clear @ 0c59f2  (10 bytes)

/* clears volumetric efficiency slope 0xE096 and residual offset 0xE094 (called at shutdown/stop
   0dfd7c) */

void air_ve_clear(void)

{
  v_air_ve_slope = 0;
  v_air_ve_offset = 0;
  return;
}


/* ---- disassembly ----
0c59f2  mov 0xe096,0xff1c
0c59f6  mov 0xe094,0xff1c
0c59fa  rets
*/
