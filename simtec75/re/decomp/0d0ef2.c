// tq_mon_prelimit @ 0d0ef2  (348 bytes)

/* First-level torque limiter, every 40 ms (0ce75a). Runs only with ignition on (0xFD8A.11),
   throttle motor switched on (0xFD28.6 clear, 0d0efa), engine turning and not in the first cranking
   pass; otherwise it calls 0d0eca, which leaves 100 Nm in 0xE51C/0xE51E. Limit 0xE522 = permitted
   torque 0xE5F1 x 64 + margin map 0x7E164 + start allowance 0xE52C. If the torque 0xE564 is above
   it in two passes, 0xFD6E.2 is set, the limit goes to 0xE51C (spark) and 0xE51E (air) with ramps
   0x709B8/0x709B6, and 0xE52E counts one event. Stock: 0x704D5/0x704D6/0x704D7 = 1, so it never
   triggers and both limits are 0x7FFF while the engine runs normally */

void tq_mon_prelimit(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  
  if (((((v_pwr_flags & 0x800) == 0) || ((v_mon_faults_c & 0x40) != 0)) || ((v_eng_flags & 1) != 0))
     || (((v_eng_flags & 2) != 0 && ((v_tq_flags2 & 0x80) == 0)))) {
    tq_mon_prelimit_reset();
  }
  else {
    DAT_00e52c = lib_sub_sat_u16(DAT_00e52c,c_tq_prelimit_ofs_decay);
    if (DAT_00e52c == 0) {
      DAT_00e52c = 0;
    }
    lib_axis_set_a_u8(0x3a0,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x26b8,0x1f,v_mon_tq_permitted._1_1_);
    sVar3 = lib_split2d_u16(0x2164,0x1f);
    DAT_00e520 = sVar3 + -0x8000;
    uVar4 = lib_add_sat_s16(DAT_00e520,(ushort)v_mon_tq_permitted._1_1_ << 6);
    DAT_00e522 = lib_add_u16_s16_sat_s16(DAT_00e52c,uVar4);
    if ((c_tq_prelimit_off == '\0') && (DAT_00e522 < v_tq_act_ign)) {
      v_tq_flags2 = v_tq_flags2 | 8;
    }
    else {
      v_tq_flags2 = v_tq_flags2 & 0xfff7;
    }
    if (((v_tq_flags2 & 0x40) == 0) || ((v_tq_flags2 & 8) == 0)) {
      v_tq_flags2 = v_tq_flags2 & 0xffef;
    }
    else {
      v_tq_flags2 = v_tq_flags2 | 0x10;
    }
    uVar2 = ((v_tq_flags2 & 8) >> 3) << 6;
    uVar1 = v_tq_flags2 & 0xffbf | uVar2;
    if ((v_tq_flags2 & 0x10) == 0) {
      if (DAT_00e52a == 0) {
        v_tq_flags2 = v_tq_flags2 & 0xffbb | uVar2;
      }
      else {
        DAT_00e52a = DAT_00e52a + -1;
        v_tq_flags2 = uVar1;
      }
      DAT_00e524 = c_tq_prelimit_init;
    }
    else {
      v_tq_flags2 = uVar1 | 4;
      DAT_00e52a = c_tq_prelimit_hold_cnt;
      DAT_00e524 = DAT_00e522;
    }
    DAT_00e526 = lib_ratelim_up_s16(DAT_00e524,DAT_00e526,c_tq_prelimit_rate_up);
    v_tq_prelimit_fast = DAT_00e526;
    if (c_tq_prelimit_fast_off != '\0') {
      v_tq_prelimit_fast = 0x7fff;
    }
    DAT_00e528 = DAT_00e526;
    if (c_tq_prelimit_slow_off != '\0') {
      DAT_00e528 = 0x7fff;
    }
    v_tq_prelimit_slow =
         lib_ratelim_dn_s16(DAT_00e528,v_tq_prelimit_slow,c_tq_prelimit_slow_rate_dn);
    if ((((v_tq_flags2 & 0x20) == 0) && ((v_tq_flags2 & 4) != 0)) && (DAT_00e52e != -1)) {
      DAT_00e52e = DAT_00e52e + 1;
    }
    v_tq_flags2 = v_tq_flags2 & 0xffdf | ((v_tq_flags2 & 4) >> 2) << 5;
  }
  v_tq_flags2 = v_tq_flags2 & 0xff7f | ((v_eng_flags & 2) >> 1) << 7;
  return;
}


/* ---- disassembly ----
0d0ef2  jb 0xfd8a.0xb,0x0d0efa
0d0ef6  jmpa cc_UC,0x0d1044
0d0efa  LAB_0d0efa: jnb 0xfd28.0x6,0x0d0f02
0d0efe  jmpa cc_UC,0x0d1044
0d0f02  LAB_0d0f02: jnb 0xfdbe.0x0,0x0d0f0a
0d0f06  jmpa cc_UC,0x0d1044
0d0f0a  LAB_0d0f0a: jnb 0xfdbe.0x1,0x0d0f16
0d0f0e  jb 0xfd6e.0x7,0x0d0f16
0d0f12  jmpa cc_UC,0x0d1044
0d0f16  LAB_0d0f16: mov r12,0xe52c
0d0f1a  mov r13,0x8f2
0d0f1e  calls 0x0a4eb2
0d0f22  mov r12,r4
0d0f24  cmp r12,#0x0
0d0f26  jmpr cc_ULE,0x0d0f2a
0d0f28  jmpr cc_UC,0x0d0f2c
0d0f2a  LAB_0d0f2a: mov r12,#0x0
0d0f2c  LAB_0d0f2c: mov 0xe52c,r12
0d0f30  mov r12,#0x3a0
0d0f34  mov r13,#0x1d
0d0f38  movbz r14,0xcada
0d0f3c  calls 0x0a3002
0d0f40  mov r12,#0x26b8
0d0f44  mov r13,#0x1f
0d0f48  movbz r14,0xe5f1
0d0f4c  calls 0x0a3058
0d0f50  mov r12,#0x2164
0d0f54  mov r13,#0x1f
0d0f58  calls 0x0a3296
0d0f5c  add r4,#0x8000
0d0f60  mov 0xe520,r4
0d0f64  mov r12,r4
0d0f66  movbz r13,0xe5f1
0d0f6a  shl r13,#0x6
0d0f6c  calls 0x0a4270
0d0f70  mov r13,r4
0d0f72  mov r12,0xe52c
0d0f76  calls 0x0a4280
0d0f7a  mov 0xe522,r4
0d0f7e  movb RL1,0x4d5
0d0f82  jmpr cc_NE,0x0d0f92
0d0f84  mov r12,0xe564
0d0f88  cmp r12,0xe522
0d0f8c  jmpr cc_SLE,0x0d0f92
0d0f8e  bset 0xfd6e.0x3
0d0f90  jmpr cc_UC,0x0d0f94
0d0f92  LAB_0d0f92: bclr 0xfd6e.0x3
0d0f94  LAB_0d0f94: jnb 0xfd6e.0x6,0x0d0fa0
0d0f98  jnb 0xfd6e.0x3,0x0d0fa0
0d0f9c  bset 0xfd6e.0x4
0d0f9e  jmpr cc_UC,0x0d0fa2
0d0fa0  LAB_0d0fa0: bclr 0xfd6e.0x4
0d0fa2  LAB_0d0fa2: bmov 0xfd6e.0x6,0xfd6e.0x3
0d0fa6  jnb 0xfd6e.0x4,0x0d0fbe
0d0faa  bset 0xfd6e.0x2
0d0fac  mov r12,0x778
0d0fb0  mov 0xe52a,r12
0d0fb4  mov r13,0xe522
0d0fb8  mov 0xe524,r13
0d0fbc  jmpr cc_UC,0x0d0fd4
0d0fbe  LAB_0d0fbe: mov r12,0xe52a
0d0fc2  jmpr cc_NE,0x0d0fc8
0d0fc4  bclr 0xfd6e.0x2
0d0fc6  jmpr cc_UC,0x0d0fcc
0d0fc8  LAB_0d0fc8: add 0xe52a,0xff1e
0d0fcc  LAB_0d0fcc: mov r12,0x9d4
0d0fd0  mov 0xe524,r12
0d0fd4  LAB_0d0fd4: mov r12,0xe524
0d0fd8  mov r13,0xe526
0d0fdc  mov r14,0x9b8
0d0fe0  calls 0x0a47d6
0d0fe4  mov 0xe526,r4
0d0fe8  movb RL1,0x4d6
0d0fec  jmpr cc_NE,0x0d0ff4
0d0fee  mov 0xe51c,r4
0d0ff2  jmpr cc_UC,0x0d0ffc
0d0ff4  LAB_0d0ff4: mov r12,#0x7fff
0d0ff8  mov 0xe51c,r12
0d0ffc  LAB_0d0ffc: movb RL1,0x4d7
0d1000  jmpr cc_NE,0x0d100c
0d1002  mov r12,0xe526
0d1006  mov 0xe528,r12
0d100a  jmpr cc_UC,0x0d1014
0d100c  LAB_0d100c: mov r12,#0x7fff
0d1010  mov 0xe528,r12
0d1014  LAB_0d1014: mov r12,0xe528
0d1018  mov r13,0xe51e
0d101c  mov r14,0x9b6
0d1020  calls 0x0a47ec
0d1024  mov 0xe51e,r4
0d1028  jb 0xfd6e.0x5,0x0d103e
0d102c  jnb 0xfd6e.0x2,0x0d103e
0d1030  mov r12,0xe52e
0d1034  cmp r12,#0xffff
0d1038  jmpr cc_NC,0x0d103e
0d103a  sub 0xe52e,0xff1e
0d103e  LAB_0d103e: bmov 0xfd6e.0x5,0xfd6e.0x2
0d1042  jmpr cc_UC,0x0d1048
0d1044  LAB_0d1044: calls 0x0d0eca
0d1048  LAB_0d1048: bmov 0xfd6e.0x7,0xfdbe.0x1
0d104c  rets
*/
