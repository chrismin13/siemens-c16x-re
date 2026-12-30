// air_port_temp_init @ 0c9a80  (22 bytes)

/* Boot init (0c988a): initializes modelled port air temperatures 0xE26A..0xE26D = IAT (0xE311) */

void air_port_temp_init(void)

{
  undefined1 uVar1;
  
  uVar1 = v_iat;
  DAT_00e26d = uVar1;
  v_air_port_temp_thr = uVar1;
  DAT_00e26c = uVar1;
  v_air_port_temp_cyl = uVar1;
  return;
}


/* ---- disassembly ----
0c9a80  movb RL4,0xe311
0c9a84  movb 0xe26d,RL4
0c9a88  movb 0xe26b,RL4
0c9a8c  movb 0xe26c,RL4
0c9a90  movb 0xe26a,RL4
0c9a94  ret
*/
