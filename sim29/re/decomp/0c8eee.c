// air_upstream_pres_10ms @ 0c8eee  (64 bytes)

/* 10 ms (0c7d9a): loads ambient baro 0xD0D8 = 0xC8EA (unless 0xF2230) and subtracts intake drop
   curve 0x934EE (0xF6454) -> upstream throttle pressure 0xD0D6 */

void air_upstream_pres_10ms(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  if (c_baro_sens_en == '\0') {
    uVar2 = v_air_baro_filt;
    v_air_p_ambient = uVar2;
  }
  else {
    v_air_p_ambient = 0;
  }
  if (c_baro_map_start_en == '\0') {
    uVar2 = v_air_cyl_flow;
    uVar1 = lib_map1d_u16_x16(0x74ee,uVar2);
    uVar2 = v_air_p_ambient;
    uVar2 = lib_sub_sat_u16(uVar2,uVar1);
    v_air_p_upstream = uVar2;
    return;
  }
  v_air_p_upstream = 0;
  return;
}


/* ---- disassembly ----
0c8eee  movb RL4,0x2230
0c8ef2  cmpb RL4,#0x0
0c8ef4  jmpr cc_EQ,0x0c8efc
0c8ef6  mov 0xd0d8,0xff1c
0c8efa  jmpr cc_UC,0x0c8f04
0c8efc  LAB_0c8efc: mov r4,0xc8ea
0c8f00  mov 0xd0d8,r4
0c8f04  LAB_0c8f04: movb RL4,0x228e
0c8f08  cmpb RL4,#0x0
0c8f0a  jmpr cc_EQ,0x0c8f12
0c8f0c  mov 0xd0d6,0xff1c
0c8f10  rets
0c8f12  LAB_0c8f12: mov r12,#0x74ee
0c8f16  mov r13,0xd04a
0c8f1a  calls 0x097dbc
0c8f1e  mov r13,r4
0c8f20  mov r12,0xd0d8
0c8f24  calls 0x09909e
0c8f28  mov 0xd0d6,r4
0c8f2c  rets
*/
