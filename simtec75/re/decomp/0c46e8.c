// air_maf_minmax_init @ 0c46e8  (14 bytes)

/* init MAF pulsation min F6AC=0xFFFF, max F6AA=0 and counter CA80=0 for task 0x5C (0c46f6) */

void air_maf_minmax_init(void)

{
  v_maf_seg_min = 0xffff;
  v_maf_seg_max = 0;
  v_air_puls_cnt = 0;
  return;
}


/* ---- disassembly ----
0c46e8  mov 0xf6ac,0xff1e
0c46ec  mov 0xf6aa,0xff1c
0c46f0  movb 0xca80,0xff1c
0c46f4  rets
*/
