// ac_load_cutout_check @ 0aeeb2  (72 bytes)

/* weak brake vacuum with the compressor on: drops the compressor for c_ac_load_cutout_time (4 s,
   0xFD2C.6) if intake pressure 0xD702 is above m_ac_pman_limit but below booster pressure 0xD10E +
   m_ac_load_pman_add, i.e. if that would let the engine refill the brake booster */

void ac_load_cutout_check(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  if (c_ac_load_cutout_time != 0) {
    uVar1 = lib_map2d_u16_x8y8(0x8bb8,v_rpm32,v_ac_pressure);
    uVar2 = lib_add_sat_u16(v_booster_p,uVar1);
    if ((v_air_p_man < uVar2) &&
       (uVar2 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb), uVar2 < v_air_p_man)) {
      DAT_00fd2c = DAT_00fd2c | 0x40;
      DAT_00f65c = (ushort)c_ac_load_cutout_time;
    }
  }
  return;
}


/* ---- disassembly ----
0aeeb2  movb RL1,0x2d1
0aeeb6  jmpr cc_EQ,0x0aeef8
0aeeb8  mov r12,#0x8bb8
0aeebc  movbz r13,0xcada
0aeec0  movbz r14,0xc74d
0aeec4  calls 0x0a3b5c
0aeec8  mov r13,r4
0aeeca  mov r12,0xd10e
0aeece  calls 0x0a42e6
0aeed2  cmp r4,0xd702
0aeed6  jmpr cc_ULE,0x0aeef8
0aeed8  mov r12,#0x8bac
0aeedc  movbz r13,0xcada
0aeee0  mov r14,0xd706
0aeee4  calls 0x0a3c84
0aeee8  cmp r4,0xd702
0aeeec  jmpr cc_NC,0x0aeef8
0aeeee  bset 0xfd2c.0x6
0aeef0  movbz r12,0x2d1
0aeef4  mov 0xf65c,r12
0aeef8  LAB_0aeef8: rets
*/
