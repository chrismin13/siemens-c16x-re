// io_switch_inputs_debounce @ 0b4d7e  (528 bytes)

/* 10 ms. 3 equal samples (20-30 ms): clutch -> FD40.7, brake light (ADC/ubatt, on > 128 off < 38)
   -> FD40.8, brake test -> FD40.9, FD86.2 -> FD40.10, P2.11 -> FD52.13, P8.3 -> FD40.11; FDC4.5 =
   FD40.7 OR FD3A.11; FDC4.4 from FD40.10 */

void io_switch_inputs_debounce(void)

{
  ushort uVar1;
  
  v_deb_clutch_shift = v_deb_clutch_shift << 1;
  uVar1 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if (uVar1 != 0) {
    v_deb_clutch_shift = v_deb_clutch_shift | 1;
  }
  if ((v_deb_clutch_shift & 7) == 7) {
    uVar1 = v_drv_flags & 0xffcf | 0x80;
  }
  else {
    uVar1 = v_drv_flags & 0xffcf;
    if ((v_deb_clutch_shift & 7) == 0) {
      uVar1 = v_drv_flags & 0xff4f;
    }
  }
  v_drv_flags = uVar1;
  DAT_00c7e3 = lib_mul_u16_shrn_sat(DAT_00f99c & 0x3ff,0x30,8);
  if ((v_pwr_flags & 0x800) == 0) {
    uVar1 = (ushort)DAT_00c7e3 << 1;
  }
  else {
    uVar1 = ((ushort)DAT_00c7e3 << 8) / (ushort)v_ubatt;
  }
  if (uVar1 < 0x100) {
    v_brake_analog_ratio = (byte)uVar1;
  }
  else {
    v_brake_analog_ratio = 0xff;
  }
  if (c_brake_analog_on < v_brake_analog_ratio) {
    v_drv_flags = v_drv_flags | 0x1000;
  }
  else if (v_brake_analog_ratio < c_brake_analog_off) {
    v_drv_flags = v_drv_flags & 0xefff;
  }
  DAT_00c7e9 = DAT_00c7e9 << 1;
  if ((v_drv_flags & 0x1000) != 0) {
    DAT_00c7e9 = DAT_00c7e9 | 1;
  }
  if ((DAT_00c7e9 & 7) == 7) {
    v_drv_flags = v_drv_flags | 0x100;
  }
  else if ((DAT_00c7e9 & 7) == 0) {
    v_drv_flags = v_drv_flags & 0xfeff;
  }
  DAT_00c7ea = DAT_00c7ea << 1;
  if ((PSW & 8) != 8) {
    DAT_00c7ea = DAT_00c7ea | 1;
  }
  if ((DAT_00c7ea & 7) == 7) {
    v_drv_flags = v_drv_flags | 0x200;
  }
  else if ((DAT_00c7ea & 7) == 0) {
    v_drv_flags = v_drv_flags & 0xfdff;
  }
  DAT_00c7eb = DAT_00c7eb << 1;
  if ((DAT_00fd86 & 4) != 0) {
    DAT_00c7eb = DAT_00c7eb | 1;
  }
  if ((DAT_00c7eb & 7) == 7) {
    v_drv_flags = v_drv_flags | 0x400;
  }
  else if ((DAT_00c7eb & 7) == 0) {
    v_drv_flags = v_drv_flags & 0xfbff;
  }
  DAT_00c7ee = DAT_00c7ee << 1;
  if ((P2 & 0x800) != 0) {
    DAT_00c7ee = DAT_00c7ee | 1;
  }
  if ((DAT_00c7ee & 7) == 7) {
    v_lam_oil_flags = v_lam_oil_flags | 0x2000;
  }
  else if ((DAT_00c7ee & 7) == 0) {
    v_lam_oil_flags = v_lam_oil_flags & 0xdfff;
  }
  DAT_00c7ef = DAT_00c7ef << 1;
  if ((P8 & 8) != 0) {
    DAT_00c7ef = DAT_00c7ef | 1;
  }
  if ((DAT_00c7ef & 7) == 7) {
    v_drv_flags = v_drv_flags | 0x800;
  }
  else if ((DAT_00c7ef & 7) == 0) {
    v_drv_flags = v_drv_flags & 0xf7ff;
  }
  if ((v_trans_mode == '\0') && (c_clutch_or_softdetect != '\0')) {
    v_start_gear_flags =
         v_start_gear_flags & 0xbfdf | ((v_drv_flags & 0x80) >> 7) << 0xe | ((PSW & 4) >> 2) << 5;
  }
  else {
    v_start_gear_flags = v_start_gear_flags & 0xbfdf | ((v_drv_misc_flags & 0x800) >> 0xb) << 5;
  }
  if (((v_pwr_flags & 0x800) == 0) || (c_sw_fdc4_4_en != '\0')) {
    v_start_gear_flags = v_start_gear_flags & 0xffef;
    DAT_00c7ed = 0;
    DAT_00c7ec = 0;
  }
  else if (((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) {
    if (((v_drv_flags & 0x400) == 0) && (c_sw_fdc4_4_rpm < v_rpm32)) {
      if (DAT_00c7ed < c_sw_fdc4_4_clr_cnt) {
        DAT_00c7ed = DAT_00c7ed + 1;
      }
      else {
        v_start_gear_flags = v_start_gear_flags & 0xffef;
      }
      DAT_00c7ec = 0;
    }
    else {
      if (DAT_00c7ec < c_sw_fdc4_4_set_cnt) {
        DAT_00c7ec = DAT_00c7ec + 1;
      }
      else {
        v_start_gear_flags = v_start_gear_flags | 0x10;
      }
      DAT_00c7ed = 0;
    }
  }
  else {
    v_start_gear_flags = v_start_gear_flags & 0xffef | ((v_drv_flags & 0x400) >> 10) << 4;
  }
  uVar1 = (v_drv_flags & 0x400) >> 10 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  DAT_00c7e2 = (char)uVar1;
  return;
}


/* ---- disassembly ----
0b4d7e  bclr 0xfd40.0x4
0b4d80  bclr 0xfd40.0x5
0b4d82  movbz r12,0xc7e8
0b4d86  shl r12,#0x1
0b4d88  mov r1,r12
0b4d8a  movb 0xc7e8,RL1
0b4d8e  mov r12,#0x0
0b4d90  bmov r12.0x0,0xffc4.0x3
0b4d94  xor r12,#0x1
0b4d96  bmovn 0xff10.0x6,0xff10.0x3
0b4d9a  jnb 0xff10.0x6,0x0b4da4
0b4d9e  movb RL2,#0x1
0b4da0  orb 0xc7e8,RL2
0b4da4  LAB_0b4da4: movb RL1,0xc7e8
0b4da8  andb RL1,#0x7
0b4daa  movbz r12,RL1
0b4dac  cmp r12,#0x7
0b4dae  jmpr cc_NE,0x0b4db4
0b4db0  bset 0xfd40.0x7
0b4db2  jmpr cc_UC,0x0b4dba
0b4db4  LAB_0b4db4: cmpb RL1,#0x0
0b4db6  jmpr cc_NE,0x0b4dba
0b4db8  bclr 0xfd40.0x7
0b4dba  LAB_0b4dba: mov r12,0xf99c
0b4dbe  and r12,#0x3ff
0b4dc2  mov r13,#0x30
0b4dc6  mov r14,#0x8
0b4dc8  calls 0x0a4b52
0b4dcc  movb 0xc7e3,RL4
0b4dd0  movbz r12,RL4
0b4dd2  shl r12,#0x8
0b4dd4  jnb 0xfd8a.0xb,0x0b4de8
0b4dd8  movbz r13,0xcd3a
0b4ddc  mov 0xfe0e,r12
0b4de0  divu r13
0b4de2  mov r12,0xfe0e
0b4de6  jmpr cc_UC,0x0b4dea
0b4de8  LAB_0b4de8: shr r12,#0x7
0b4dea  LAB_0b4dea: cmp r12,#0xff
0b4dee  jmpr cc_ULE,0x0b4df6
0b4df0  movb 0xc7e4,0xff1e
0b4df4  jmpr cc_UC,0x0b4dfc
0b4df6  LAB_0b4df6: mov r1,r12
0b4df8  movb 0xc7e4,RL1
0b4dfc  LAB_0b4dfc: movb RL1,0xc7e4
0b4e00  cmpb RL1,0x424
0b4e04  jmpr cc_ULE,0x0b4e0a
0b4e06  bset 0xfd40.0xc
0b4e08  jmpr cc_UC,0x0b4e16
0b4e0a  LAB_0b4e0a: movb RL1,0xc7e4
0b4e0e  cmpb RL1,0x425
0b4e12  jmpr cc_NC,0x0b4e16
0b4e14  bclr 0xfd40.0xc
0b4e16  LAB_0b4e16: movbz r12,0xc7e9
0b4e1a  shl r12,#0x1
0b4e1c  mov r1,r12
0b4e1e  movb 0xc7e9,RL1
0b4e22  jnb 0xfd40.0xc,0x0b4e2c
0b4e26  movb RL2,#0x1
0b4e28  orb 0xc7e9,RL2
0b4e2c  LAB_0b4e2c: movb RL1,0xc7e9
0b4e30  andb RL1,#0x7
0b4e32  movbz r12,RL1
0b4e34  cmp r12,#0x7
0b4e36  jmpr cc_NE,0x0b4e3c
0b4e38  bset 0xfd40.0x8
0b4e3a  jmpr cc_UC,0x0b4e42
0b4e3c  LAB_0b4e3c: cmpb RL1,#0x0
0b4e3e  jmpr cc_NE,0x0b4e42
0b4e40  bclr 0xfd40.0x8
0b4e42  LAB_0b4e42: movbz r12,0xc7ea
0b4e46  shl r12,#0x1
0b4e48  mov r1,r12
0b4e4a  movb 0xc7ea,RL1
0b4e4e  mov r12,#0x0
0b4e50  bmov r12.0x0,0xffcc.0x6
0b4e54  xor r12,#0x1
0b4e56  bmovn 0xff10.0x6,0xff10.0x3
0b4e5a  jnb 0xff10.0x6,0x0b4e64
0b4e5e  movb RL2,#0x1
0b4e60  orb 0xc7ea,RL2
0b4e64  LAB_0b4e64: movb RL1,0xc7ea
0b4e68  andb RL1,#0x7
0b4e6a  movbz r12,RL1
0b4e6c  cmp r12,#0x7
0b4e6e  jmpr cc_NE,0x0b4e74
0b4e70  bset 0xfd40.0x9
0b4e72  jmpr cc_UC,0x0b4e7a
0b4e74  LAB_0b4e74: cmpb RL1,#0x0
0b4e76  jmpr cc_NE,0x0b4e7a
0b4e78  bclr 0xfd40.0x9
0b4e7a  LAB_0b4e7a: movbz r12,0xc7eb
0b4e7e  shl r12,#0x1
0b4e80  mov r1,r12
0b4e82  movb 0xc7eb,RL1
0b4e86  jnb 0xfd86.0x2,0x0b4e90
0b4e8a  movb RL2,#0x1
0b4e8c  orb 0xc7eb,RL2
0b4e90  LAB_0b4e90: movb RL1,0xc7eb
0b4e94  andb RL1,#0x7
0b4e96  movbz r12,RL1
0b4e98  cmp r12,#0x7
0b4e9a  jmpr cc_NE,0x0b4ea0
0b4e9c  bset 0xfd40.0xa
0b4e9e  jmpr cc_UC,0x0b4ea6
0b4ea0  LAB_0b4ea0: cmpb RL1,#0x0
0b4ea2  jmpr cc_NE,0x0b4ea6
0b4ea4  bclr 0xfd40.0xa
0b4ea6  LAB_0b4ea6: movbz r12,0xc7ee
0b4eaa  shl r12,#0x1
0b4eac  mov r1,r12
0b4eae  movb 0xc7ee,RL1
0b4eb2  jnb 0xffc0.0xb,0x0b4ebc
0b4eb6  movb RL2,#0x1
0b4eb8  orb 0xc7ee,RL2
0b4ebc  LAB_0b4ebc: movb RL1,0xc7ee
0b4ec0  andb RL1,#0x7
0b4ec2  movbz r12,RL1
0b4ec4  cmp r12,#0x7
0b4ec6  jmpr cc_NE,0x0b4ecc
0b4ec8  bset 0xfd52.0xd
0b4eca  jmpr cc_UC,0x0b4ed2
0b4ecc  LAB_0b4ecc: cmpb RL1,#0x0
0b4ece  jmpr cc_NE,0x0b4ed2
0b4ed0  bclr 0xfd52.0xd
0b4ed2  LAB_0b4ed2: movbz r12,0xc7ef
0b4ed6  shl r12,#0x1
0b4ed8  mov r1,r12
0b4eda  movb 0xc7ef,RL1
0b4ede  jnb 0xffd4.0x3,0x0b4ee8
0b4ee2  movb RL2,#0x1
0b4ee4  orb 0xc7ef,RL2
0b4ee8  LAB_0b4ee8: movb RL1,0xc7ef
0b4eec  andb RL1,#0x7
0b4eee  movbz r12,RL1
0b4ef0  cmp r12,#0x7
0b4ef2  jmpr cc_NE,0x0b4ef8
0b4ef4  bset 0xfd40.0xb
0b4ef6  jmpr cc_UC,0x0b4efe
0b4ef8  LAB_0b4ef8: cmpb RL1,#0x0
0b4efa  jmpr cc_NE,0x0b4efe
0b4efc  bclr 0xfd40.0xb
0b4efe  LAB_0b4efe: movb RL1,0xcbba
0b4f02  jmpr cc_NE,0x0b4f18
0b4f04  movb RL2,0x47f
0b4f08  jmpr cc_EQ,0x0b4f18
0b4f0a  bmov 0xfdc4.0xe,0xfd40.0x7
0b4f0e  bcmp 0xfdc4.0xe,0xfd3a.0xb
0b4f12  bmov 0xfdc4.0x5,0xff10.0x2
0b4f16  jmpr cc_UC,0x0b4f1e
0b4f18  LAB_0b4f18: bclr 0xfdc4.0xe
0b4f1a  bmov 0xfdc4.0x5,0xfd3a.0xb
0b4f1e  LAB_0b4f1e: jnb 0xfd8a.0xb,0x0b4f28
0b4f22  movb RL1,0x4bb
0b4f26  jmpr cc_EQ,0x0b4f34
0b4f28  LAB_0b4f28: bclr 0xfdc4.0x4
0b4f2a  movb 0xc7ed,0xff1c
0b4f2e  movb 0xc7ec,0xff1c
0b4f32  jmpr cc_UC,0x0b4f7e
0b4f34  LAB_0b4f34: jb 0xfdbe.0x1,0x0b4f3c
0b4f38  jnb 0xfdbe.0x0,0x0b4f42
0b4f3c  LAB_0b4f3c: bmov 0xfdc4.0x4,0xfd40.0xa
0b4f40  jmpr cc_UC,0x0b4f7e
0b4f42  LAB_0b4f42: jb 0xfd40.0xa,0x0b4f68
0b4f46  movb RL1,0xcada
0b4f4a  cmpb RL1,0x297
0b4f4e  jmpr cc_ULE,0x0b4f68
0b4f50  movb RL2,0xc7ed
0b4f54  cmpb RL2,0x330
0b4f58  jmpr cc_C,0x0b4f5e
0b4f5a  bclr 0xfdc4.0x4
0b4f5c  jmpr cc_UC,0x0b4f62
0b4f5e  LAB_0b4f5e: subb 0xc7ed,0xff1e
0b4f62  LAB_0b4f62: movb 0xc7ec,0xff1c
0b4f66  jmpr cc_UC,0x0b4f7e
0b4f68  LAB_0b4f68: movb RL1,0xc7ec
0b4f6c  cmpb RL1,0x338
0b4f70  jmpr cc_C,0x0b4f76
0b4f72  bset 0xfdc4.0x4
0b4f74  jmpr cc_UC,0x0b4f7a
0b4f76  LAB_0b4f76: subb 0xc7ec,0xff1e
0b4f7a  LAB_0b4f7a: movb 0xc7ed,0xff1c
0b4f7e  LAB_0b4f7e: bmovn 0xff10.0x6,0xfd40.0xa
0b4f82  movb RL1,#0x0
0b4f84  bmov r1.0x0,0xff10.0x6
0b4f88  movb 0xc7e2,RL1
0b4f8c  rets
*/
