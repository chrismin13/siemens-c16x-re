// drv_clutch_soft_detect @ 0b2c5e  (156 bytes)

/* software clutch detector FD3A.11: armed (FD3A.13, timer 0xF5F6) only if speed byte > cal 0x7042F
   = 255, so never on stock or v2. Also writes 0xC7B9 = rpm-gradient change */

void drv_clutch_soft_detect(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  
  if ((v_trans_mode == '\0') && ((v_pwr_flags & 0x800) != 0)) {
    v_rpm_grad_change = lib_add_sat_s8((short)v_rpm_grad,(short)-v_rpm_grad_prev);
    if (((v_eng_flags & 0x10) != 0) &&
       (((v_drv_misc_flags & 0x1000) == 0 && (c_clutch_soft_vmin < v_vehicle_speed)))) {
      v_drv_misc_flags = v_drv_misc_flags | 0x2000;
      v_swtmr_clutch_soft = (ushort)c_clutch_soft_hold;
    }
    uVar2 = ((v_eng_flags & 0x10) >> 4) << 0xc;
    uVar1 = v_drv_misc_flags & 0xefff | uVar2;
    if ((v_drv_misc_flags & 0x2000) == 0) {
      v_drv_misc_flags = v_drv_misc_flags & 0xe7ff | uVar2;
      v_clutch_soft_acc = 0;
      return;
    }
    v_drv_misc_flags = uVar1;
    if (-1 < v_rpm_grad_change) {
      v_clutch_soft_acc = lib_add_sat_s8((short)v_clutch_soft_acc,(short)v_rpm_grad);
      return;
    }
    lib_axis_set_a_u8(0xa01,0x1c,v_rpm32);
    if ((c_clutch_soft_acc_min < v_clutch_soft_acc) &&
       (cVar3 = lib_split1d_u8((short)&m_clutch_soft_grad,0x1c), (char)(cVar3 + -0x80) < v_rpm_grad)
       ) {
      v_drv_misc_flags = v_drv_misc_flags | 0x800;
    }
  }
  return;
}


/* ---- disassembly ----
0b2c5e  movb RL1,0xcbba
0b2c62  jmpa cc_NE,0x0b2cf8
0b2c66  jnb 0xfd8a.0xb,0x0b2cf8
0b2c6a  movbs r12,0xcadb
0b2c6e  movb RL2,0xcadc
0b2c72  negb RL2
0b2c74  movbs r13,RL2
0b2c76  calls 0x0a4232
0b2c7a  movb 0xc7b9,RL4
0b2c7e  jnb 0xfdbe.0x4,0x0b2c9a
0b2c82  jb 0xfd3a.0xc,0x0b2c9a
0b2c86  movb RL1,0xcbc6
0b2c8a  cmpb RL1,0x42f
0b2c8e  jmpr cc_ULE,0x0b2c9a
0b2c90  bset 0xfd3a.0xd
0b2c92  movbz r12,0x2df
0b2c96  mov 0xf5f6,r12
0b2c9a  LAB_0b2c9a: bmov 0xfd3a.0xc,0xfdbe.0x4
0b2c9e  jnb 0xfd3a.0xd,0x0b2cee
0b2ca2  movb RL1,0xc7b9
0b2ca6  LAB_0b2ca6: cmpb RL1,#0x0
0b2ca8  jmpr cc_SGE,0x0b2cdc
0b2caa  mov r12,#0xa01
0b2cae  mov r13,#0x1c
0b2cb2  movbz r14,0xcada
0b2cb6  calls 0x0a3002
0b2cba  movb RL1,0xc7b8
0b2cbe  cmpb RL1,0x9eb
0b2cc2  jmpr cc_SLE,0x0b2cf8
0b2cc4  mov r12,#0x32e1
0b2cc8  mov r13,#0x1c
0b2ccc  calls 0x0a3168
0b2cd0  subb RL4,#0x80
0b2cd4  cmpb RL4,0xcadb
0b2cd8  jmpr cc_SGE,0x0b2cf8
0b2cda  jmpr cc_UC,0x0b2cf6
0b2cdc  LAB_0b2cdc: movbs r12,0xc7b8
0b2ce0  movbs r13,0xcadb
0b2ce4  calls 0x0a4232
0b2ce8  movb 0xc7b8,RL4
0b2cec  rets
0b2cee  LAB_0b2cee: bclr 0xfd3a.0xb
0b2cf0  movb 0xc7b8,0xff1c
0b2cf4  rets
0b2cf6  LAB_0b2cf6: bset 0xfd3a.0xb
0b2cf8  LAB_0b2cf8: rets
*/
