// fuel_start_prime_calc @ 0d5dac  (380 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* one-off prime pulse 0xF6B6 during cranking before sync (map vs coolant, restart/baro factors),
   dead time 0xF6C0, prime injection angle */

void fuel_start_prime_calc(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  
  if ((v_drv_misc_flags & 0x200) == 0) {
    lib_axis_set_a_u8(0xc27,0x1c,v_ubatt);
    uVar2 = lib_split1d_u8((short)&m_inj_deadtime,0x1c);
    DAT_00f6c0 = (uVar2 & 0xff) << 3;
    lib_axis_set_a_u8(0xc79,0x1c,v_ect);
    uVar3 = lib_split1d_u16((short)&m_start_prime_qty,0x1c);
    uVar4 = lib_mul_s16_u16_sat(v_start_enrich_fac - 0x80,c_start_adapt_k_prime);
    uVar5 = lib_mul_s16_u16_s32(uVar4,uVar3);
    uVar5 = lib_shr_s32((short)uVar5,(short)((uint)uVar5 >> 0x10),0xd);
    uVar5 = lib_add_sat_s32(uVar3,0,(short)uVar5,(short)((uint)uVar5 >> 0x10));
    uVar3 = lib_s32_to_u16_sat((short)uVar5,(short)((uint)uVar5 >> 0x10));
    if ((v_eng_flags2 & 0x40) == 0) {
      DAT_00cbe2 = 0xff;
    }
    else {
      lib_axis_set_a_u8(0xc79,0x1c,v_ect);
      lib_axis_set_b_u16(0x1226,0x1c,v_stop_time_s);
      DAT_00cbe2 = lib_split2d_u8((short)&m_start_restart_factor_data,0x1c);
    }
    uVar3 = lib_mul_u16_u8_shr8(uVar3,DAT_00cbe2);
    if (((v_start_gear_flags & 2) == 0) || (v_ect <= c_hot_restart_ect)) {
      v_start_gear_flags = v_start_gear_flags & 0xfffd;
    }
    else {
      uVar3 = lib_add_sat_u16(uVar3,c_hot_restart_prime_add);
    }
    lib_axis_set_a_u16(0xade,0x1d,v_air_p_amb);
    lib_axis_set_b_u8(0x58e,0x1d,v_ect);
    uVar1 = lib_split2d_u8((short)&m_start_baro_corr_data,0x1c);
    uVar3 = lib_mul_u16_u8_shr7_sat(uVar3,uVar1);
    v_start_prime_qty = lib_mul_u16_shrn_sat(uVar3,DAT_00f6b8,0xc);
    lib_axis_set_a_u8(0xc56,0x1c,0);
    lib_axis_set_b_u16(0x1206,0x1c,v_start_prime_qty);
    uVar1 = lib_split2d_u8((short)&m_inj_angle_start_data,0x1c);
    uVar1 = lib_add_u8_s8_sat_u8(uVar1,-0x8000 - ram0x0700a6 >> 4);
    DAT_00cd24 = lib_clamp_u16(uVar1,1,100);
  }
  return;
}


/* ---- disassembly ----
0d5dac  mov [-r0],r8
0d5dae  jnb 0xfd3a.0x9,0x0d5db6
0d5db2  jmpa cc_UC,0x0d5f24
0d5db6  LAB_0d5db6: mov r12,#0xc27
0d5dba  mov r13,#0x1c
0d5dbe  movbz r14,0xcd3a
0d5dc2  calls 0x0a3002
0d5dc6  mov r12,#0x33ed
0d5dca  mov r13,#0x1c
0d5dce  calls 0x0a3168
0d5dd2  movbz r8,RL4
0d5dd4  shl r8,#0x3
0d5dd6  mov 0xf6c0,r8
0d5dda  mov r12,#0xc79
0d5dde  mov r13,#0x1c
0d5de2  movbz r14,0xcb55
0d5de6  calls 0x0a3002
0d5dea  mov r12,#0x1efe
0d5dee  mov r13,#0x1c
0d5df2  calls 0x0a31a0
0d5df6  mov r8,r4
0d5df8  movbz r12,0xc1cc
0d5dfc  sub r12,#0x80
0d5e00  movbz r13,0x1a6
0d5e04  calls 0x0a49da
0d5e08  mov r12,r4
0d5e0a  mov r13,r8
0d5e0c  calls 0x0a4a96
0d5e10  mov r12,r4
0d5e12  mov r13,r5
0d5e14  mov r14,#0xd
0d5e16  calls 0x0a4cbc
0d5e1a  mov r14,r4
0d5e1c  mov r15,r5
0d5e1e  mov r12,r8
0d5e20  mov r13,#0x0
0d5e22  calls 0x0a4290
0d5e26  mov r12,r4
0d5e28  mov r13,r5
0d5e2a  calls 0x0a4dc6
0d5e2e  mov r8,r4
0d5e30  jnb 0xfdc2.0x6,0x0d5e66
0d5e34  mov r12,#0xc79
0d5e38  mov r13,#0x1c
0d5e3c  movbz r14,0xcb55
0d5e40  calls 0x0a3002
0d5e44  mov r12,#0x1226
0d5e48  mov r13,#0x1c
0d5e4c  mov r14,0xe736
0d5e50  calls 0x0a310a
0d5e54  mov r12,#0x370f
0d5e58  mov r13,#0x1c
0d5e5c  calls 0x0a31d8
0d5e60  movb 0xcbe2,RL4
0d5e64  jmpr cc_UC,0x0d5e6a
0d5e66  LAB_0d5e66: movb 0xcbe2,0xff1e
0d5e6a  LAB_0d5e6a: mov r12,r8
0d5e6c  movbz r13,0xcbe2
0d5e70  calls 0x0a4b1a
0d5e74  mov r8,r4
0d5e76  jnb 0xfdc4.0x1,0x0d5e92
0d5e7a  movb RL1,0xcb55
0d5e7e  cmpb RL1,0x380
0d5e82  jmpr cc_ULE,0x0d5e92
0d5e84  mov r12,r8
0d5e86  mov r13,0x7d0
0d5e8a  calls 0x0a42e6
0d5e8e  mov r8,r4
0d5e90  jmpr cc_UC,0x0d5e94
0d5e92  LAB_0d5e92: bclr 0xfdc4.0x1
0d5e94  LAB_0d5e94: mov r12,#0xade
0d5e98  mov r13,#0x1d
0d5e9c  mov r14,0xd706
0d5ea0  calls 0x0a30b6
0d5ea4  mov r12,#0x58e
0d5ea8  mov r13,#0x1d
0d5eac  movbz r14,0xcb55
0d5eb0  calls 0x0a3058
0d5eb4  mov r12,#0x34d9
0d5eb8  mov r13,#0x1c
0d5ebc  calls 0x0a31d8
0d5ec0  movbz r13,RL4
0d5ec2  mov r12,r8
0d5ec4  calls 0x0a4b2a
0d5ec8  mov r8,r4
0d5eca  mov r12,r8
0d5ecc  mov r13,0xf6b8
0d5ed0  mov r14,#0xc
0d5ed2  calls 0x0a4b52
0d5ed6  mov 0xf6b6,r4
0d5eda  mov r12,#0xc56
0d5ede  mov r13,#0x1c
0d5ee2  mov r14,#0x0
0d5ee4  calls 0x0a3002
0d5ee8  mov r12,#0x1206
0d5eec  mov r13,#0x1c
0d5ef0  mov r14,0xf6b6
0d5ef4  calls 0x0a310a
0d5ef8  mov r12,#0x335d
0d5efc  mov r13,#0x1c
0d5f00  calls 0x0a31d8
0d5f04  movbz r12,RL4
0d5f06  mov r13,#0x8000
0d5f0a  sub r13,0xa6
0d5f0e  ashr r13,#0x4
0d5f10  calls 0x0a42b0
0d5f14  movbz r12,RL4
0d5f16  mov r13,#0x1
0d5f18  mov r14,#0x64
0d5f1c  calls 0x0a478a
0d5f20  movb 0xcd24,RL4
0d5f24  LAB_0d5f24: mov r8,[r0+]
0d5f26  rets
*/
