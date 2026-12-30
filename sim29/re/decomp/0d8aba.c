// tq_launch_reserve @ 0d8aba  (104 bytes)

/* 10 ms (task 0x0F): manual standstill/launch torque reserve v_tq_launch_res (0xF716) = map
   0x93B2A(rpm)-0x8000 below 10/11 km/h when 0xFD1C.13, decays by 0xF2084 */

void tq_launch_reserve(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  
  uVar3 = v_vss_tc_flags;
  if ((((uVar3 & 0x10) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x100) == 0)) &&
     (uVar3 = v_sys_cfg_flags, (uVar3 & 8) == 0)) {
    uVar3 = v_baro_hist_flags;
    if ((((uVar3 & 0x2000) == 0) || (bVar2 = v_vss_kmh, c_tq_launch_res_vss_on <= bVar2)) ||
       (uVar3 = v_mon_flags_fd2c, (uVar3 & 0x2000) != 0)) {
      uVar3 = v_baro_hist_flags;
      if ((((uVar3 & 0x2000) == 0) || (bVar2 = v_vss_kmh, c_tq_launch_res_vss_off <= bVar2)) ||
         (uVar3 = v_mon_flags_fd2c, (uVar3 & 0x2000) != 0)) {
        uVar3 = v_tq_flags_a;
        v_tq_flags_a = uVar3 & 0xbfff;
      }
    }
    else {
      uVar3 = v_tq_flags_a;
      v_tq_flags_a = uVar3 | 0x4000;
    }
    uVar3 = v_tq_flags_a;
    if ((uVar3 & 0x4000) != 0) {
      uVar1 = v_rpm_u8;
      sVar4 = lib_map1d_u16_x8(0x7b2a,uVar1);
      v_tq_launch_res = sVar4 + -0x8000;
      return;
    }
    sVar4 = v_tq_launch_res;
    if (0 < sVar4) {
      uVar5 = lib_sub_sat_u16(sVar4,c_tq_launch_res_decay);
      v_tq_launch_res = uVar5;
    }
  }
  return;
}


/* ---- disassembly ----
0d8aba  jb 0xfd8c.0x4,0x0d8b20
0d8abe  jb 0xfd30.0x8,0x0d8b20
0d8ac2  jb 0xfdf4.0x3,0x0d8b20
0d8ac6  jnb 0xfd1c.0xd,0x0d8adc
0d8aca  movb RL4,0xe39e
0d8ace  cmpb RL4,0x21d8
0d8ad2  jmpr cc_NC,0x0d8adc
0d8ad4  jb 0xfd2c.0xd,0x0d8adc
0d8ad8  bset 0xfd80.0xe
0d8ada  jmpr cc_UC,0x0d8af0
0d8adc  LAB_0d8adc: jnb 0xfd1c.0xd,0x0d8aee
0d8ae0  movb RL4,0xe39e
0d8ae4  cmpb RL4,0x21d7
0d8ae8  jmpr cc_NC,0x0d8aee
0d8aea  jnb 0xfd2c.0xd,0x0d8af0
0d8aee  LAB_0d8aee: bclr 0xfd80.0xe
0d8af0  LAB_0d8af0: jnb 0xfd80.0xe,0x0d8b0a
0d8af4  mov r12,#0x7b2a
0d8af8  movbz r13,0xe2c0
0d8afc  calls 0x09808a
0d8b00  sub r4,#0x8000
0d8b04  mov 0xf716,r4
0d8b08  rets
0d8b0a  LAB_0d8b0a: mov r4,0xf716
0d8b0e  cmp r4,#0x0
0d8b10  jmpr cc_SLE,0x0d8b20
0d8b12  mov r12,r4
0d8b14  mov r13,0x2084
0d8b18  calls 0x09909e
0d8b1c  mov 0xf716,r4
0d8b20  LAB_0d8b20: rets
*/
