// evap_canister_load_est @ 0ac172  (222 bytes)

/* canister load 0xD02A = PT1(0xD03E, max 0x70526=19661) using 0x78680/0x78700 maps */

void evap_canister_load_est(void)

{
  undefined2 uVar1;
  short sVar2;
  
  uVar1 = lib_mul_s16_u16_shr16(v_evap_trim_dev,v_evap_air_flow_dly);
  sVar2 = lib_div_s16_u16_rnd_l(uVar1,c_evap_can_load_div);
  DAT_00d056 = lib_add_u16_s16_sat_s16(DAT_00d17a >> 1,sVar2 >> 1);
  if (DAT_00c1e3 == '\0') {
    if ((DAT_00d056 < 0) || (DAT_00d076 == 0)) {
      DAT_00d03e = 0;
    }
    else {
      DAT_00d03e = lib_div_shl16_rnd_sat(DAT_00d056 >> 2,DAT_00d076);
      if (c_evap_can_load_max <= DAT_00d03e) {
        DAT_00d03e = c_evap_can_load_max;
      }
    }
    if ((((v_mon_faults_c & 0x20) != 0) && (c_evap_dp_min_probe < v_evap_dp_man)) &&
       (0 < v_evap_flow_lim)) {
      lib_axis_set_a_u8(0xa0f,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xa18,0x1c,v_air_charge_pred._1_1_);
      if (v_evap_state == 3) {
        uVar1 = lib_split2d_u16(0x700,0x1e);
      }
      else {
        uVar1 = lib_split2d_u16(0x680,0x1e);
      }
      v_evap_can_load = lib_lerp_u16(v_evap_can_load,DAT_00d03e,uVar1);
    }
  }
  else {
    DAT_00c1e3 = DAT_00c1e3 + -1;
  }
  return;
}


/* ---- disassembly ----
0ac172  mov [-r0],r8
0ac174  mov r12,0xd028
0ac178  mov r13,0xd032
0ac17c  calls 0x0a4a42
0ac180  mov r12,r4
0ac182  mov r13,0x5da
0ac186  calls 0x0a444a
0ac18a  mov r13,r4
0ac18c  ashr r13,#0x1
0ac18e  mov r12,0xd17a
0ac192  shr r12,#0x1
0ac194  calls 0x0a4280
0ac198  mov 0xd056,r4
0ac19c  movb RL1,0xc1e3
0ac1a0  jmpr cc_EQ,0x0ac1aa
0ac1a2  addb 0xc1e3,0xff1e
0ac1a6  jmpa cc_UC,0x0ac24c
0ac1aa  LAB_0ac1aa: mov r8,0xd056
0ac1ae  cmp r8,#0x0
0ac1b0  jmpr cc_SLT,0x0ac1b8
0ac1b2  mov r12,0xd076
0ac1b6  jmpr cc_NE,0x0ac1be
0ac1b8  LAB_0ac1b8: mov 0xd03e,0xff1c
0ac1bc  jmpr cc_UC,0x0ac1de
0ac1be  LAB_0ac1be: mov r12,0xd056
0ac1c2  ashr r12,#0x2
0ac1c4  mov r13,0xd076
0ac1c8  calls 0x0a4504
0ac1cc  mov r8,r4
0ac1ce  cmp r8,0x526
0ac1d2  jmpr cc_NC,0x0ac1d6
0ac1d4  jmpr cc_UC,0x0ac1da
0ac1d6  LAB_0ac1d6: mov r8,0x526
0ac1da  LAB_0ac1da: mov 0xd03e,r8
0ac1de  LAB_0ac1de: jnb 0xfd28.0x5,0x0ac24c
0ac1e2  mov r8,0xd060
0ac1e6  cmp r8,0x94c
0ac1ea  jmpr cc_SLE,0x0ac24c
0ac1ec  mov r12,0xd064
0ac1f0  cmp r12,#0x0
0ac1f2  jmpr cc_SLE,0x0ac24c
0ac1f4  mov r12,#0xa0f
0ac1f8  mov r13,#0x1c
0ac1fc  movbz r14,0xcada
0ac200  calls 0x0a3002
0ac204  mov r12,#0xa18
0ac208  mov r13,#0x1c
0ac20c  movbz r14,0xd6df
0ac210  calls 0x0a3058
0ac214  mov r8,0xd01e
0ac218  cmp r8,#0x3
0ac21a  jmpr cc_NE,0x0ac22c
0ac21c  mov r12,#0x700
0ac220  mov r13,#0x1e
0ac224  calls 0x0a3296
0ac228  mov r8,r4
0ac22a  jmpr cc_UC,0x0ac23a
0ac22c  LAB_0ac22c: mov r12,#0x680
0ac230  mov r13,#0x1e
0ac234  calls 0x0a3296
0ac238  mov r8,r4
0ac23a  LAB_0ac23a: mov r12,0xd02a
0ac23e  mov r13,0xd03e
0ac242  mov r14,r8
0ac244  calls 0x0a438a
0ac248  mov 0xd02a,r4
0ac24c  LAB_0ac24c: mov r8,[r0+]
0ac24e  rets
*/
