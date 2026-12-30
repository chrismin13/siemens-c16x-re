// fuel_main_ti_calc @ 0d40ec  (174 bytes)

/* 10 ms/segment (0d3c3a/0d3ca2) main injection pulsewidth calculation: rail-pressure corr (9391a ->
   0xF6DE), scales fuel mass 0xD0FA by injector flow 0xF19DA (39934), clamps >= min_ti 0xF2000 (125)
   -> 0xD2A4/0xD2A6 */

void fuel_main_ti_calc(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd74;
  if (((uVar3 & 0x80) == 0) || (uVar3 = DAT_00fd74, (uVar3 & 0x100) == 0)) {
    uVar1 = DAT_00cb08;
    uVar3 = v_air_map_model;
    uVar1 = lib_sub_sat_u16(uVar1,uVar3 >> 5);
    DAT_00f6dc = uVar1;
    uVar1 = lib_map1d_u16_x16(0x791a,uVar1);
    uVar1 = lib_mul_u16_shrn_sat(uVar1,0x7fff,0xe);
    DAT_00f6de = uVar1;
  }
  uVar3 = DAT_00fd74;
  if ((uVar3 & 0x80) == 0) {
    uVar1 = v_fuel_mass_final;
    uVar2 = lib_mul_u16_shrn_sat(c_fuel_inj_flow_fac,uVar1,0xe);
    DAT_00d2a2 = uVar2;
    uVar1 = DAT_00f6de;
    uVar2 = lib_mul_u16_shrn_sat(uVar1,uVar2,0xc);
    uVar1 = v_fuel_inj_deadtime;
    uVar3 = lib_add_sat_u16(uVar2,uVar1);
    if (uVar3 < c_fuel_inj_ti_min) {
      DAT_00d2a8 = 1;
      uVar1 = v_fuel_inj_deadtime;
      uVar1 = lib_sub_sat_u16(c_fuel_inj_ti_min,uVar1);
      DAT_00d2a4 = uVar1;
    }
    else {
      DAT_00d2a8 = 0;
      DAT_00d2a4 = uVar2;
    }
    if (DAT_0f22b9 == '\0') {
      uVar1 = DAT_00d2a4;
      v_fuel_ti_final = uVar1;
    }
    else {
      v_fuel_ti_final = DAT_0f1ffe;
    }
  }
  return;
}


/* ---- disassembly ----
0d40ec  mov [-r0],r9
0d40ee  mov [-r0],r8
0d40f0  jnb 0xfd74.0x7,0x0d40f8
0d40f4  jb 0xfd74.0x8,0x0d4124
0d40f8  LAB_0d40f8: mov r12,0xcb08
0d40fc  mov r13,0xd05c
0d4100  shr r13,#0x5
0d4102  calls 0x09909e
0d4106  mov 0xf6dc,r4
0d410a  mov r12,#0x791a
0d410e  mov r13,r4
0d4110  calls 0x097dbc
0d4114  mov r12,r4
0d4116  mov r13,#0x7fff
0d411a  mov r14,#0xe
0d411c  calls 0x098cda
0d4120  mov 0xf6de,r4
0d4124  LAB_0d4124: jb 0xfd74.0x7,0x0d4194
0d4128  mov r12,0x19da
0d412c  mov r13,0xd0fa
0d4130  mov r14,#0xe
0d4132  calls 0x098cda
0d4136  mov 0xd2a2,r4
0d413a  mov r12,0xf6de
0d413e  mov r13,r4
0d4140  mov r14,#0xc
0d4142  calls 0x098cda
0d4146  mov r8,r4
0d4148  mov r12,r8
0d414a  mov r13,0xf6da
0d414e  calls 0x09854e
0d4152  mov r9,r4
0d4154  cmp r9,0x2000
0d4158  jmpr cc_NC,0x0d4172
0d415a  movb RL4,#0x1
0d415c  movb 0xd2a8,RL4
0d4160  mov r12,0x2000
0d4164  mov r13,0xf6da
0d4168  calls 0x09909e
0d416c  mov 0xd2a4,r4
0d4170  jmpr cc_UC,0x0d417a
0d4172  LAB_0d4172: movb 0xd2a8,0xff1c
0d4176  mov 0xd2a4,r8
0d417a  LAB_0d417a: movb RL4,0x22b9
0d417e  cmpb RL4,#0x0
0d4180  jmpr cc_NE,0x0d418c
0d4182  mov r4,0xd2a4
0d4186  mov 0xd2a6,r4
0d418a  jmpr cc_UC,0x0d4194
0d418c  LAB_0d418c: mov r4,0x1ffe
0d4190  mov 0xd2a6,r4
0d4194  LAB_0d4194: mov r8,[r0+]
0d4196  mov r9,[r0+]
0d4198  rets
*/
