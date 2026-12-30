// fuel_baro_fac_10ms @ 0d3b68  (18 bytes)

/* 10 ms (0d3c3a, when !running): updates barometric fuel factor 0xE315 (map 938e2 vs 0xD0D8) */

void fuel_baro_fac_10ms(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  uVar1 = v_air_p_ambient;
  uVar2 = lib_map1d_u8_x16(0x78e2,uVar1);
  DAT_00e315 = uVar2;
  return;
}


/* ---- disassembly ----
0d3b68  mov r12,#0x78e2
0d3b6c  mov r13,0xd0d8
0d3b70  calls 0x098116
0d3b74  movb 0xe315,RL4
0d3b78  rets
*/
