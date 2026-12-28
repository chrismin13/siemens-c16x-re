// can_rx_381 @ 0b0f24  (116 bytes)

/* Receives CAN message 0x381: Sport button (byte 6 bits 1 and 2 -> 0xC787 -> 0xFD32.14), fuel level
   0xC78D with its valid bit 0xFD34.4, 0xD14D */

void can_rx_381(void)

{
  if ((v_flt_active_50 & 0x20) == 0) {
    DAT_00d14c._1_1_ = DAT_00d126 & 3;
    DAT_00d14c._0_1_ = DAT_00d127;
    DAT_00fdb2 = (ushort)DAT_00d128;
    DAT_00fd34 = DAT_00fd34 & 0xffef | (DAT_00fdb2 & 1) << 4;
    v_can_fuel_level = DAT_00d129;
    DAT_00c787 = DAT_00d12a >> 1 & 3;
    if ((((((((v_pwr_flags & 0x800) != 0) && ((v_can_flags & 0x2000) != 0)) && (DAT_00c787 != 0)) &&
          (((DAT_00fd32 & 0x2000) == 0 && (v_thr_limp_level == '\0')))) &&
         (((v_flt_active_50 & 0x20) == 0 &&
          (((v_flt_active_50 & 4) == 0 && ((DAT_00fd30 & 0x80) == 0)))))) &&
        ((DAT_00fd30 & 0x40) == 0)) || ((c_sport_force_en != '\0' && (DAT_09004c == -0x58)))) {
      DAT_00fd32 = DAT_00fd32 | 0x4000;
      return;
    }
    DAT_00fd32 = DAT_00fd32 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0b0f24  jb 0xfda8.0x5,0x0b0f96
0b0f28  movb RL1,0xd126
0b0f2c  andb RL1,#0x3
0b0f2e  movb 0xd14d,RL1
0b0f32  movb RL2,0xd127
0b0f36  movb 0xd14c,RL2
0b0f3a  movbz r12,0xd128
0b0f3e  mov 0xfdb2,r12
0b0f42  bmov 0xfd34.0x4,0xfdb2.0x0
0b0f46  movb RL3,0xd129
0b0f4a  movb 0xc78d,RL3
0b0f4e  movbz r4,0xd12a
0b0f52  shr r4,#0x1
0b0f54  andb RL4,#0x3
0b0f56  movb 0xc787,RL4
0b0f5a  jnb 0xfd8a.0xb,0x0b0f80
0b0f5e  jnb 0xfd36.0xd,0x0b0f80
0b0f62  cmpb RL4,#0x0
0b0f64  caseD_2e: jmpr cc_EQ,0x0b0f80
0b0f66  jb 0xfd32.0xd,0x0b0f80
0b0f6a  movb RL5,0xc804
0b0f6e  jmpr cc_NE,0x0b0f80
0b0f70  jb 0xfda8.0x5,0x0b0f80
0b0f74  jb 0xfda8.0x2,0x0b0f80
0b0f78  jb 0xfd30.0x7,0x0b0f80
0b0f7c  jnb 0xfd30.0x6,0x0b0f90
0b0f80  LAB_0b0f80: movb RL1,0x4c1
0b0f84  jmpr cc_EQ,0x0b0f94
0b0f86  movb RL2,0x804c
0b0f8a  cmpb RL2,#0xa8
0b0f8e  jmpr cc_NE,0x0b0f94
0b0f90  LAB_0b0f90: bset 0xfd32.0xe
0b0f92  rets
0b0f94  LAB_0b0f94: bclr 0xfd32.0xe
0b0f96  LAB_0b0f96: rets
*/
