// air_model_flags_10ms @ 0c8d38  (430 bytes)

/* 10 ms (0c7d9a, 430B): runs pulsation detect 0c9060, sets PI enable 0xFD4E.11, adapt enable
   0xFD4E.12, fault inhibit 0xFD4E.7, calls 0c8824, updates flow gradient 0xD0CC/0xD0CE & throttle
   rate 0xD0CA */

void air_model_flags_10ms(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  undefined1 uVar8;
  
  air_pulsation_detect();
  uVar4 = v_air_flags;
  if ((uVar4 & 0x4000) == 0) {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 | 0x800;
  }
  else {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 & 0xf7ff;
  }
  if (DAT_0f2251 == '\0') {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 & 0xefff;
  }
  else {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 | 0x1000;
  }
  uVar4 = DAT_00fd7c;
  if ((((((uVar4 & 0x800) == 0) || (uVar4 = DAT_00fd7c, (uVar4 & 0x1000) == 0)) &&
       (uVar4 = DAT_00fd7c, (uVar4 & 0x8000) == 0)) &&
      ((((uVar4 = DAT_00fd7e, (uVar4 & 1) == 0 && (uVar4 = DAT_00fd78, (uVar4 & 0x8000) == 0)) &&
        ((uVar4 = DAT_00fd78, (uVar4 & 2) == 0 &&
         ((uVar4 = v_mon_flags_fd2c, (uVar4 & 0x40) == 0 &&
          (uVar4 = v_air_maf_fault_flags, (uVar4 & 0x100) == 0)))))) &&
       (uVar4 = v_mon_flags_fd18, (uVar4 & 0x4000) == 0)))) &&
     (((uVar4 = v_mon_flags_fd5c, (uVar4 & 0x10) == 0 &&
       (uVar4 = v_mon_flags_fd52, (uVar4 & 8) == 0)) &&
      (uVar4 = v_air_maf_fault_flags, (uVar4 & 0x40) == 0)))) {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 & 0xff7f;
  }
  else {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 | 0x80;
  }
  uVar4 = v_air_maf_fault_flags;
  if ((uVar4 & 0x40) == 0) {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 & 0xfdff;
  }
  else {
    uVar4 = v_air_flags;
    v_air_flags = uVar4 | 0x200;
  }
  uVar4 = v_air_flags;
  v_air_flags = uVar4 & 0xfeff;
  uVar4 = v_air_flags;
  v_air_flags = uVar4 & 0xfbff;
  air_pi_int_filter();
  cVar2 = DAT_00e25a;
  if (cVar2 == '\0') {
    DAT_00e25a = DAT_0f1e34;
  }
  else {
    cVar2 = DAT_00e25a;
    DAT_00e25a = cVar2 + -1;
  }
  uVar6 = v_air_cyl_flow;
  uVar5 = DAT_00d0d0;
  uVar4 = lib_absdiff_u16(uVar6,uVar5);
  if (DAT_0f1b5a < uVar4) {
    uVar6 = v_air_cyl_flow;
    uVar5 = DAT_00d0d0;
    uVar6 = lib_sub_u16_sat_s16(uVar6,uVar5);
    DAT_00d0cc = uVar6;
  }
  else {
    DAT_00d0cc = 0;
  }
  cVar2 = DAT_00e25a;
  if (cVar2 == '\0') {
    uVar6 = DAT_00d0cc;
    uVar5 = lib_mul_s16_shr8_sat(uVar6,(ushort)DAT_0f1b5c << 6);
    uVar6 = DAT_00d0ce;
    uVar6 = lib_mul_s16_u8_shr8(uVar6,DAT_0f1b5d);
    uVar6 = lib_add_sat_s16(uVar6,uVar5);
    DAT_00d0ce = uVar6;
  }
  else {
    uVar6 = DAT_00d0cc;
    uVar5 = lib_mul_s16_shr8_sat(uVar6,(ushort)DAT_0f1b5c << 6);
    uVar6 = DAT_00d0ce;
    uVar6 = lib_add_sat_s16(uVar6,uVar5);
    DAT_00d0ce = uVar6;
  }
  uVar6 = v_air_cyl_flow;
  DAT_00d0d0 = uVar6;
  uVar4 = v_air_flags;
  if ((uVar4 & 0x2000) == 0) {
    uVar6 = DAT_00f6e0;
    DAT_00d0d4 = uVar6;
    uVar4 = v_air_flags;
    v_air_flags = uVar4 | 0x2000;
  }
  uVar5 = DAT_00f6e0;
  uVar6 = DAT_00d0d4;
  uVar7 = lib_sub_u16_sat_s16(uVar5,uVar6);
  uVar6 = DAT_00f6e0;
  DAT_00d0d4 = uVar6;
  uVar4 = uVar7;
  if ((short)uVar7 < 0) {
    uVar4 = -uVar7;
  }
  if (uVar4 < DAT_0f2032) {
    uVar6 = lib_mul_s16_u8_shr8(uVar7,DAT_0f2034);
    DAT_00d0d2 = uVar6;
  }
  else {
    DAT_00d0d2 = uVar7;
  }
  sVar1 = DAT_00d0d2;
  if (sVar1 < 1) {
    uVar8 = v_rpm_u8;
    bVar3 = lib_map1d_u8_x8(0x74e6,uVar8);
  }
  else {
    uVar8 = v_rpm_u8;
    bVar3 = lib_map1d_u8_x8(0x74de,uVar8);
  }
  sVar1 = v_air_thr_rate;
  uVar8 = DAT_0f2040;
  if (sVar1 < 1) {
    uVar8 = DAT_0f203e._1_1_;
  }
  uVar6 = DAT_00d0d2;
  uVar5 = lib_mul_s16_shr8_sat(uVar6,(ushort)bVar3 << 2);
  uVar6 = v_air_thr_rate;
  uVar6 = lib_mul_s16_u8_shr8(uVar6,uVar8);
  uVar6 = lib_add_sat_s16(uVar6,uVar5);
  v_air_thr_rate = uVar6;
  return;
}


/* ---- disassembly ----
0c8d38  mov [-r0],r9
0c8d3a  mov [-r0],r7
0c8d3c  mov [-r0],r6
0c8d3e  calls 0x0c9060
0c8d42  jnb 0xfd4e.0xe,0x0c8d4a
0c8d46  bclr 0xfd4e.0xb
0c8d48  jmpr cc_UC,0x0c8d4c
0c8d4a  LAB_0c8d4a: bset 0xfd4e.0xb
0c8d4c  LAB_0c8d4c: movb RL4,0x2251
0c8d50  cmpb RL4,#0x0
0c8d52  jmpr cc_EQ,0x0c8d58
0c8d54  bset 0xfd4e.0xc
0c8d56  jmpr cc_UC,0x0c8d5a
0c8d58  LAB_0c8d58: bclr 0xfd4e.0xc
0c8d5a  LAB_0c8d5a: jnb 0xfd7c.0xb,0x0c8d62
0c8d5e  jb 0xfd7c.0xc,0x0c8d8a
0c8d62  LAB_0c8d62: jb 0xfd7c.0xf,0x0c8d8a
0c8d66  jb 0xfd7e.0x0,0x0c8d8a
0c8d6a  jb 0xfd78.0xf,0x0c8d8a
0c8d6e  jb 0xfd78.0x1,0x0c8d8a
0c8d72  jb 0xfd2c.0x6,0x0c8d8a
0c8d76  jb 0xfd50.0x8,0x0c8d8a
0c8d7a  jb 0xfd18.0xe,0x0c8d8a
0c8d7e  jb 0xfd5c.0x4,0x0c8d8a
0c8d82  jb 0xfd52.0x3,0x0c8d8a
0c8d86  jnb 0xfd50.0x6,0x0c8d8e
0c8d8a  LAB_0c8d8a: bset 0xfd4e.0x7
0c8d8c  jmpr cc_UC,0x0c8d90
0c8d8e  LAB_0c8d8e: bclr 0xfd4e.0x7
0c8d90  LAB_0c8d90: jnb 0xfd50.0x6,0x0c8d98
0c8d94  bset 0xfd4e.0x9
0c8d96  jmpr cc_UC,0x0c8d9a
0c8d98  LAB_0c8d98: bclr 0xfd4e.0x9
0c8d9a  LAB_0c8d9a: bclr 0xfd4e.0x8
0c8d9c  bclr 0xfd4e.0xa
0c8d9e  calls 0x0c8824
0c8da2  movb RL4,0xe25a
0c8da6  cmpb RL4,#0x0
0c8da8  jmpr cc_NE,0x0c8db4
0c8daa  movb RL5,0x1e34
0c8dae  movb 0xe25a,RL5
0c8db2  jmpr cc_UC,0x0c8db8
0c8db4  LAB_0c8db4: addb 0xe25a,0xff1e
0c8db8  LAB_0c8db8: mov r12,0xd04a
0c8dbc  mov r13,0xd0d0
0c8dc0  calls 0x099070
0c8dc4  cmp r4,0x1b5a
0c8dc8  jmpr cc_ULE,0x0c8ddc
0c8dca  mov r12,0xd04a
0c8dce  mov r13,0xd0d0
0c8dd2  calls 0x098ffa
0c8dd6  mov 0xd0cc,r4
0c8dda  jmpr cc_UC,0x0c8de0
0c8ddc  LAB_0c8ddc: mov 0xd0cc,0xff1c
0c8de0  LAB_0c8de0: movb RL4,0xe25a
0c8de4  cmpb RL4,#0x0
0c8de6  jmpr cc_NE,0x0c8e12
0c8de8  mov r12,0xd0cc
0c8dec  movbz r13,0x1b5c
0c8df0  shl r13,#0x6
0c8df2  calls 0x098d14
0c8df6  mov [-r0],r4
0c8df8  mov r12,0xd0ce
0c8dfc  movbz r13,0x1b5d
0c8e00  calls 0x098e22
0c8e04  mov r12,r4
0c8e06  mov r13,[r0+]
0c8e08  calls 0x0984b2
0c8e0c  mov 0xd0ce,r4
0c8e10  jmpr cc_UC,0x0c8e2e
0c8e12  LAB_0c8e12: mov r12,0xd0cc
0c8e16  movbz r13,0x1b5c
0c8e1a  shl r13,#0x6
0c8e1c  calls 0x098d14
0c8e20  mov r13,r4
0c8e22  mov r12,0xd0ce
0c8e26  calls 0x0984b2
0c8e2a  mov 0xd0ce,r4
0c8e2e  LAB_0c8e2e: mov r4,0xd04a
0c8e32  mov 0xd0d0,r4
0c8e36  jb 0xfd4e.0xd,0x0c8e44
0c8e3a  mov r5,0xf6e0
0c8e3e  mov 0xd0d4,r5
0c8e42  bset 0xfd4e.0xd
0c8e44  LAB_0c8e44: mov r12,0xf6e0
0c8e48  mov r13,0xd0d4
0c8e4c  calls 0x098ffa
0c8e50  mov r9,r4
0c8e52  mov r4,0xf6e0
0c8e56  mov 0xd0d4,r4
0c8e5a  cmp r9,#0x0
0c8e5c  jmpr cc_SGE,0x0c8e66
0c8e5e  jmpr cc_UC,0x0c8e60
0c8e60  LAB_0c8e60: mov r4,r9
0c8e62  neg r4
0c8e64  jmpr cc_UC,0x0c8e68
0c8e66  LAB_0c8e66: mov r4,r9
0c8e68  LAB_0c8e68: cmp r4,0x2032
0c8e6c  jmpr cc_NC,0x0c8e7e
0c8e6e  mov r12,r9
0c8e70  movbz r13,0x2034
0c8e74  calls 0x098e22
0c8e78  mov 0xd0d2,r4
0c8e7c  jmpr cc_UC,0x0c8e82
0c8e7e  LAB_0c8e7e: mov 0xd0d2,r9
0c8e82  LAB_0c8e82: mov r4,0xd0d2
0c8e86  cmp r4,#0x0
0c8e88  jmpr cc_SLE,0x0c8e9a
0c8e8a  mov r12,#0x74de
0c8e8e  movbz r13,0xe2c0
0c8e92  calls 0x0979ca
0c8e96  movb RL7,RL4
0c8e98  jmpr cc_UC,0x0c8ea8
0c8e9a  LAB_0c8e9a: mov r12,#0x74e6
0c8e9e  movbz r13,0xe2c0
0c8ea2  calls 0x0979ca
0c8ea6  movb RL7,RL4
0c8ea8  LAB_0c8ea8: mov r4,0xd0ca
0c8eac  cmp r4,#0x0
0c8eae  jmpr cc_SLE,0x0c8eb6
0c8eb0  movb RL6,0x2040
0c8eb4  jmpr cc_UC,0x0c8eba
0c8eb6  LAB_0c8eb6: movb RL6,0x203f
0c8eba  LAB_0c8eba: mov r12,0xd0d2
0c8ebe  movbz r13,RL7
0c8ec0  shl r13,#0x2
0c8ec2  calls 0x098d14
0c8ec6  mov [-r0],r4
0c8ec8  mov r12,0xd0ca
0c8ecc  movbz r13,RL6
0c8ece  calls 0x098e22
0c8ed2  mov r12,r4
0c8ed4  mov r13,[r0+]
0c8ed6  calls 0x0984b2
0c8eda  mov 0xd0ca,r4
0c8ede  mov r6,[r0+]
0c8ee0  mov r7,[r0+]
0c8ee2  mov r9,[r0+]
0c8ee4  rets
*/
