// can_rx_380 @ 0b0c80  (676 bytes)

/* Receives CAN message 0x380: cruise switches (with counter and check, limit 0x700CD), A/C request,
   outside temperature 0xC786, compressor load data 0xC78E (cap 0x7097A) */

void can_rx_380(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  byte bVar6;
  byte bVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  DAT_00d152 = DAT_00d152 | 0x2000;
  if ((v_flt_active_50 & 0x20) != 0) {
    return;
  }
  uVar9 = (ushort)v_can_tx_buf;
  bVar7 = v_can_tx_buf >> 6;
  if (DAT_00c78b == '\x03') {
    DAT_00c78b = 0;
  }
  else {
    DAT_00c78b = DAT_00c78b + 1;
  }
  if (bVar7 == DAT_00c78b) {
    if (((DAT_00c789 != 0) || ((DAT_00fd34 & 2) != 0)) &&
       (DAT_00c789 = DAT_00c789 + 1, 9 < DAT_00c789)) {
      DAT_00c789 = 0;
      DAT_00c788 = 0;
      DAT_00fd34 = DAT_00fd34 & 0xfffd;
    }
  }
  else {
    DAT_00c78b = bVar7;
    if ((v_can_flags & 0x2000) != 0) {
      DAT_00c788 = DAT_00c788 + 1;
      if ((DAT_00fd34 & 2) == 0) {
        DAT_00c789 = DAT_00c789 + 1;
      }
      else {
        DAT_00c789 = 0;
      }
      if (2 < DAT_00c788) {
        DAT_00fd34 = DAT_00fd34 | 2;
        DAT_00c788 = 0;
        DAT_00c789 = 0;
      }
    }
  }
  DAT_00fd34 = DAT_00fd34 & 0xfffb | ((uVar9 & 8) >> 3) << 2;
  DAT_00fd32 = DAT_00fd32 & 0xff94 | uVar9 & 0x20 | ((uVar9 & 0x10) >> 4) << 6 | (uVar9 & 4) >> 2 |
               uVar9 & 2 | (uVar9 & 1) << 3;
  DAT_00fdb2 = (ushort)DAT_00d125;
  DAT_00c78c = (byte)((DAT_00fdb2 & 4) >> 2) | (byte)(((DAT_00fdb2 & 8) >> 3) << 1);
  if (((DAT_00d125 & 0x80) == 0) || ((DAT_00d125 & 0x40) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar9 = (PSW & 0x40) >> 6;
  DAT_00fd30 = DAT_00fd30 & 0xbfff | uVar9 << 0xe | 0x8000;
  if ((uVar9 != 0) && ((v_pwr_flags & 0x800) != 0)) {
    imm_rx_0x380_eval();
  }
  if ((v_can_flags & 0x2000) != 0) {
    DAT_00fd32 = DAT_00fd32 & 0xfeff | (DAT_00fdb2 & 1) << 8;
  }
  if (((DAT_00fdb2 & 2) == 0) || ((v_can_flags & 0x2000) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  DAT_00fd32 = DAT_00fd32 & 0xfdff | ((PSW & 0x40) >> 6) << 9;
  cVar5 = lib_muldiv_u16_rnd_sat(DAT_00d126,0x7fff,0xbfff);
  DAT_00c786 = cVar5 + '\n';
  DAT_00c78e = DAT_00d127;
  uVar9 = v_rpm;
  if (3000 < v_rpm) {
    uVar9 = 3000;
  }
  uVar8 = lib_muldiv_u16_rnd_sat(DAT_00d127,0x1999,0x7ff);
  uVar8 = lib_muldiv_u16_rnd_sat(uVar8,v_ac_pressure,uVar9);
  DAT_00d14a = lib_mul_sat_u16(uVar8,0x14);
  if (c_ac_can_load_max < DAT_00d14a) {
    DAT_00d14a = c_ac_can_load_max;
  }
  DAT_00c78f = DAT_00d128;
  uVar9 = (ushort)DAT_00d129;
  DAT_00fdb2 = (ushort)DAT_00d12a;
  uVar3 = (DAT_00fdb2 & 4) >> 2;
  uVar1 = uVar3 << 6;
  uVar4 = (DAT_00fdb2 & 2) >> 1;
  uVar2 = uVar4 << 7;
  uVar9 = DAT_00fd32 & 0x437f | ((uVar9 & 0x20) >> 5) << 0xb | ((uVar9 & 8) >> 3) << 10 |
          ((uVar9 & 2) >> 1) << 0xc | (uVar9 & 1) << 7 | (ushort)(DAT_00d12a >> 7) << 0xd |
          DAT_00fdb2 << 0xf;
  if (v_trans_mode == '\0') {
    if (uVar4 != 0) goto joined_r0x0b0e3e;
  }
  else if ((((DAT_00fd30 & 0x20) == 0) && ((DAT_00fd30 & 0x10) == 0)) &&
          ((v_can_tcu_gear == '\b' || (DAT_00c780 == '\b')))) {
    uVar3 = v_flt_active_50 & 0x10;
joined_r0x0b0e3e:
    if ((uVar3 == 0) && ((v_flt_active_50 & 4) == 0)) {
      DAT_00fd34 = DAT_00fd34 & 0xff3f | uVar1 | uVar2 | 0x100;
      goto LAB_0b0e6e;
    }
  }
  DAT_00fd34 = DAT_00fd34 & 0xfe3f | uVar1 | uVar2;
LAB_0b0e6e:
  if ((v_can_flags & 0x2000) != 0) {
    if (((ushort)DAT_00c78b + ((DAT_00fd32 & 0x20) >> 5) + (DAT_00fd32 & 1) +
         ((DAT_00fd32 & 8) >> 3) + ((DAT_00fd32 & 2) >> 1) + ((DAT_00fd32 & 0x40) >> 6) & 1) == 0) {
      DAT_00fd32 = uVar9;
      DAT_00c78a = lib_sub_sat_u8(DAT_00c78a,1);
      DAT_00fd34 = DAT_00fd34 & 0xfdff;
      uVar9 = DAT_00fd32;
    }
    else {
      DAT_00fd32 = uVar9;
      bVar6 = lib_add_sat_u8(DAT_00c78a,2);
      bVar7 = (byte)c_can380_err_max;
      if (bVar6 < (byte)c_can380_err_max) {
        bVar7 = lib_add_sat_u8(DAT_00c78a,2);
      }
      DAT_00fd34 = DAT_00fd34 | 0x200;
      DAT_00c78a = bVar7;
      uVar9 = DAT_00fd32;
    }
  }
  DAT_00fd32 = uVar9;
  if (DAT_00c78a == (byte)c_can380_err_max) {
    DAT_00fd32 = DAT_00fd32 | 0x10;
  }
  if ((((((DAT_00fd34 & 2) == 0) || (c_cru_ignore_can_flt != '\0')) && ((DAT_00fd34 & 4) == 0)) &&
      ((DAT_00fd34 & 0x200) == 0)) &&
     ((((DAT_00fd32 & 0x10) == 0 || (c_cru_ignore_can_flt != '\0')) &&
      (((v_flt_active_50 & 0x400) == 0 && (((DAT_00fd30 & 0x20) == 0 && ((DAT_00fd30 & 0x10) == 0)))
       ))))) {
    DAT_00fd32 = DAT_00fd32 | 4;
    DAT_00fd34 = DAT_00fd34 & 0xfff7;
  }
  else {
    DAT_00fd32 = DAT_00fd32 & 0xfff0;
    DAT_00fd34 = DAT_00fd34 | 8;
  }
  return;
}


/* ---- disassembly ----
0b0c80  mov [-r0],r8
0b0c82  sub r0,#0x2
0b0c84  mov r12,#0x2000
0b0c88  or 0xd152,r12
0b0c8c  jnb 0xfda8.0x5,0x0b0c94
0b0c90  jmpa cc_UC,0x0b0f1e
0b0c94  LAB_0b0c94: movbz r12,0xd124
0b0c98  mov 0xfdb2,r12
0b0c9c  movb RL1,0xd124
0b0ca0  andb RL1,#0xc0
0b0ca4  movbz r1,RL1
0b0ca6  shr r1,#0x6
0b0ca8  movb [r0],RL1
0b0caa  movb RL2,0xc78b
0b0cae  cmpb RL2,#0x3
0b0cb0  jmpr cc_NE,0x0b0cb8
0b0cb2  movb 0xc78b,0xff1c
0b0cb6  jmpr cc_UC,0x0b0cbc
0b0cb8  LAB_0b0cb8: subb 0xc78b,0xff1e
0b0cbc  LAB_0b0cbc: movb RL1,[r0]
0b0cbe  cmpb RL1,0xc78b
0b0cc2  jmpr cc_NE,0x0b0ce8
0b0cc4  movb RL2,0xc789
0b0cc8  jmpr cc_NE,0x0b0cce
0b0cca  jnb 0xfd34.0x1,0x0b0d14
0b0cce  LAB_0b0cce: subb 0xc789,0xff1e
0b0cd2  movb RL1,0xc789
0b0cd6  cmpb RL1,#0xa
0b0cda  jmpr cc_C,0x0b0d14
0b0cdc  movb 0xc789,0xff1c
0b0ce0  movb 0xc788,0xff1c
0b0ce4  bclr 0xfd34.0x1
0b0ce6  jmpr cc_UC,0x0b0d14
0b0ce8  LAB_0b0ce8: jnb 0xfd36.0xd,0x0b0d10
0b0cec  subb 0xc788,0xff1e
0b0cf0  jb 0xfd34.0x1,0x0b0cfa
0b0cf4  subb 0xc789,0xff1e
0b0cf8  jmpr cc_UC,0x0b0cfe
0b0cfa  LAB_0b0cfa: movb 0xc789,0xff1c
0b0cfe  LAB_0b0cfe: movb RL1,0xc788
0b0d02  cmpb RL1,#0x3
0b0d04  jmpr cc_C,0x0b0d10
0b0d06  bset 0xfd34.0x1
0b0d08  movb 0xc788,0xff1c
0b0d0c  movb 0xc789,0xff1c
0b0d10  LAB_0b0d10: movb 0xc78b,[r0]
0b0d14  LAB_0b0d14: bmov 0xfd32.0x5,0xfdb2.0x5
0b0d18  bmov 0xfd32.0x6,0xfdb2.0x4
0b0d1c  bmov 0xfd34.0x2,0xfdb2.0x3
0b0d20  bmov 0xfd32.0x0,0xfdb2.0x2
0b0d24  bmov 0xfd32.0x1,0xfdb2.0x1
0b0d28  bmov 0xfd32.0x3,0xfdb2.0x0
0b0d2c  movbz r8,0xd125
0b0d30  mov 0xfdb2,r8
0b0d34  movb RL1,#0x0
0b0d36  bmov r1.0x0,0xfdb2.0x2
0b0d3a  movb RL2,#0x0
0b0d3c  bmov r2.0x0,0xfdb2.0x3
0b0d40  movbz r2,RL2
0b0d42  shl r2,#0x1
0b0d44  orb RL1,RL2
0b0d46  movb 0xc78c,RL1
0b0d4a  jnb 0xfdb2.0x7,0x0b0d56
0b0d4e  jnb 0xfdb2.0x6,0x0b0d56
0b0d52  bset 0xff10.0x6
0b0d54  jmpr cc_UC,0x0b0d58
0b0d56  LAB_0b0d56: bclr 0xff10.0x6
0b0d58  LAB_0b0d58: bmov 0xfd30.0xe,0xff10.0x6
0b0d5c  bset 0xfd30.0xf
0b0d5e  jnb 0xfd30.0xe,0x0b0d6a
0b0d62  jnb 0xfd8a.0xb,0x0b0d6a
0b0d66  calls 0x0b1344
0b0d6a  LAB_0b0d6a: jnb 0xfd36.0xd,0x0b0d72
0b0d6e  bmov 0xfd32.0x8,0xfdb2.0x0
0b0d72  LAB_0b0d72: jnb 0xfdb2.0x1,0x0b0d7e
0b0d76  jnb 0xfd36.0xd,0x0b0d7e
0b0d7a  caseD_89: bset 0xff10.0x6
0b0d7c  jmpr cc_UC,0x0b0d80
0b0d7e  LAB_0b0d7e: bclr 0xff10.0x6
0b0d80  LAB_0b0d80: bmov 0xfd32.0x9,0xff10.0x6
0b0d84  caseD_81: movbz r12,0xd126
0b0d88  mov r13,#0x7fff
0b0d8c  mov r14,#0xbfff
0b0d90  calls 0x0a461a
0b0d94  add r4,#0xa
0b0d98  movb 0xc786,RL4
0b0d9c  movb RL1,0xd127
0b0da0  movb 0xc78e,RL1
0b0da4  mov r8,0xe15a
0b0da8  cmp r8,#0xbb8
0b0dac  jmpr cc_ULE,0x0b0db4
0b0dae  mov r12,#0xbb8
0b0db2  jmpr cc_UC,0x0b0db8
0b0db4  LAB_0b0db4: mov r12,0xe15a
0b0db8  LAB_0b0db8: mov [-r0],r12
0b0dba  movbz r12,0xc78e
0b0dbe  mov r13,#0x1999
0b0dc2  mov r14,#0x7ff
0b0dc6  calls 0x0a461a
0b0dca  mov r8,r4
0b0dcc  mov r13,[r0+]
0b0dce  mov r12,r8
0b0dd0  mov r14,r13
0b0dd2  movbz r13,0xc74d
0b0dd6  calls 0x0a461a
0b0dda  mov r8,r4
0b0ddc  caseD_1a: mov r12,r8
0b0dde  mov r13,#0x14
0b0de2  calls 0x0a4bfa
0b0de6  mov r8,r4
0b0de8  cmp r8,0x97a
0b0dec  jmpr cc_ULE,0x0b0df8
0b0dee  mov r8,0x97a
0b0df2  mov 0xd14a,r8
0b0df6  jmpr cc_UC,0x0b0dfc
0b0df8  LAB_0b0df8: mov 0xd14a,r8
0b0dfc  LAB_0b0dfc: movb RL1,0xd128
0b0e00  movb 0xc78f,RL1
0b0e04  movbz r8,0xd129
0b0e08  mov 0xfdb2,r8
0b0e0c  bmov 0xfd32.0xb,0xfdb2.0x5
0b0e10  bmov 0xfd32.0xa,0xfdb2.0x3
0b0e14  bmov 0xfd32.0xc,0xfdb2.0x1
0b0e18  bmov 0xfd32.0x7,0xfdb2.0x0
0b0e1c  movbz r8,0xd12a
0b0e20  mov 0xfdb2,r8
0b0e24  bmov 0xfd32.0xd,0xfdb2.0x7
0b0e28  bmov 0xfd34.0x6,0xfdb2.0x2
0b0e2c  bmov 0xfd34.0x7,0xfdb2.0x1
0b0e30  bmov 0xfd32.0xf,0xfdb2.0x0
0b0e34  movb RL2,0xcbba
0b0e38  jmpr cc_NE,0x0b0e44
0b0e3a  jnb 0xfd34.0x7,0x0b0e6c
0b0e3e  jb 0xfd34.0x6,0x0b0e6c
0b0e42  jmpr cc_UC,0x0b0e64
0b0e44  LAB_0b0e44: jb 0xfd30.0x5,0x0b0e6c
0b0e48  jb 0xfd30.0x4,0x0b0e6c
0b0e4c  movb RL1,0xc77f
0b0e50  cmpb RL1,#0x8
0b0e54  jmpr cc_EQ,0x0b0e60
0b0e56  movb RL2,0xc780
0b0e5a  cmpb RL2,#0x8
0b0e5e  jmpr cc_NE,0x0b0e6c
0b0e60  LAB_0b0e60: jb 0xfda8.0x4,0x0b0e6c
0b0e64  LAB_0b0e64: jb 0xfda8.0x2,0x0b0e6c
0b0e68  bset 0xfd34.0x8
0b0e6a  jmpr cc_UC,0x0b0e6e
0b0e6c  LAB_0b0e6c: bclr 0xfd34.0x8
0b0e6e  LAB_0b0e6e: jnb 0xfd36.0xd,0x0b0eda
0b0e72  movbz r8,0xc78b
0b0e76  mov r12,#0x0
0b0e78  bmov r12.0x0,0xfd32.0x5
0b0e7c  add r8,r12
0b0e7e  mov r12,#0x0
0b0e80  bmov r12.0x0,0xfd32.0x0
0b0e84  add r8,r12
0b0e86  mov r12,#0x0
0b0e88  bmov r12.0x0,0xfd32.0x3
0b0e8c  add r8,r12
0b0e8e  mov r12,#0x0
0b0e90  bmov r12.0x0,0xfd32.0x1
0b0e94  add r8,r12
0b0e96  mov r12,#0x0
0b0e98  bmov r12.0x0,0xfd32.0x6
0b0e9c  add r8,r12
0b0e9e  jnb r8.0x0,0x0b0eca
0b0ea2  movbz r12,0xc78a
0b0ea6  mov r13,#0x2
0b0ea8  calls 0x0a42ce
0b0eac  cmpb RL4,0xcd
0b0eb0  jmpr cc_NC,0x0b0ebe
0b0eb2  movbz r12,0xc78a
0b0eb6  mov r13,#0x2
0b0eb8  calls 0x0a42ce
0b0ebc  jmpr cc_UC,0x0b0ec2
0b0ebe  LAB_0b0ebe: movb RL4,0xcd
0b0ec2  LAB_0b0ec2: movb 0xc78a,RL4
0b0ec6  bset 0xfd34.0x9
0b0ec8  jmpr cc_UC,0x0b0eda
0b0eca  LAB_0b0eca: movbz r12,0xc78a
0b0ece  mov r13,#0x1
0b0ed0  calls 0x0a4e94
0b0ed4  movb 0xc78a,RL4
0b0ed8  bclr 0xfd34.0x9
0b0eda  LAB_0b0eda: movb RL1,0xc78a
0b0ede  cmpb RL1,0xcd
0b0ee2  jmpr cc_NE,0x0b0ee6
0b0ee4  bset 0xfd32.0x4
0b0ee6  LAB_0b0ee6: jnb 0xfd34.0x1,0x0b0ef0
0b0eea  movb RL1,0x47a
0b0eee  jmpr cc_EQ,0x0b0f14
0b0ef0  LAB_0b0ef0: jb 0xfd34.0x2,0x0b0f14
0b0ef4  jb 0xfd34.0x9,0x0b0f14
0b0ef8  jnb 0xfd32.0x4,0x0b0f02
0b0efc  movb RL1,0x47a
0b0f00  caseD_a1: jmpr cc_EQ,0x0b0f14
0b0f02  LAB_0b0f02: jb 0xfda8.0xa,0x0b0f14
0b0f06  jb 0xfd30.0x5,0x0b0f14
0b0f0a  jb 0xfd30.0x4,0x0b0f14
0b0f0e  bset 0xfd32.0x2
0b0f10  bclr 0xfd34.0x3
0b0f12  jmpr cc_UC,0x0b0f1e
0b0f14  LAB_0b0f14: bclr 0xfd32.0x0
0b0f16  bclr 0xfd32.0x1
0b0f18  bclr 0xfd32.0x3
0b0f1a  bclr 0xfd32.0x2
0b0f1c  bset 0xfd34.0x3
0b0f1e  LAB_0b0f1e: add r0,#0x2
0b0f20  mov r8,[r0+]
0b0f22  rets
*/
