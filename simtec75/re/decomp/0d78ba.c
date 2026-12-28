// lam_adapt_mult_calc @ 0d78ba  (442 bytes)

/* task 0x25 (100 ms, called from 0d761a): rear-O2 error +0x4E = target map 0x72196(rpm, load) -
   rear O2 ADC +0x98; computes proportional (+0x50 from 0x71D5C * 0x73175 * +0x56) and clamped
   integral (+0x54 from 0x71D44 * 0x7314F, clamped to 0x70954..0x70952 = ±5120) switching-delay
   asymmetry shifts */

void lam_adapt_mult_calc(short param_1)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  
  uVar2 = v_air_charge_pred;
  uVar1 = *(ushort *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0x70000);
  if ((((v_cat_purge_flags & 0x40) == 0) && (c_lam_dly_adapt_enter_cnt < uVar1)) ||
     (((v_cat_purge_flags & 0x40) != 0 && (c_lam_dly_adapt_exit_cnt < uVar1)))) {
    v_cat_purge_flags = v_cat_purge_flags | 0x10;
    lib_axis_set_a_u8(0xa72,0x1c,v_rpm32);
    lib_axis_set_b_u8(0xa77,0x1c,v_air_charge_pred._1_1_);
    sVar3 = lib_split2d_u16((short)&m_lam_o2_dn_target,0x1c);
    uVar1 = param_1 + 0x4e;
    *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         sVar3 - *(short *)((uint3)(param_1 + 0x98U & 0x3fff) + 0x70000);
    if ((((c_lam_dly_adapt_p_load_lo < uVar2) && (uVar2 < c_lam_dly_adapt_p_load_hi)) &&
        (c_lam_dly_adapt_p_rpm_lo < v_rpm32)) && (v_rpm32 < c_lam_dly_adapt_p_rpm_hi)) {
      lib_axis_set_a_u16(0xff4,0x1c,*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 0x3ff);
      sVar3 = lib_split1d_u16((short)&m_lam_dly_adapt_p_ofs,0x1c);
      lib_axis_set_a_u16((short)&DAT_07100e,0x1c,v_air_flow_ref);
      uVar4 = lib_split1d_u8((short)&m_lam_dly_adapt_p_air_wt,0x1c);
      uVar6 = lib_mul_s16_u16_shr16
                        (sVar3 + -0x8000,
                         (uVar4 & 0xff) *
                         (ushort)*(byte *)((uint3)(param_1 + 0x56U & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(param_1 + 0x50U & 0x3fff) + 0x70000) = uVar6;
    }
    else {
      *(undefined2 *)((uint3)(param_1 + 0x50U & 0x3fff) + 0x70000) = 0;
    }
    lib_axis_set_a_u8(0xa6b,0x1c,v_rpm32);
    uVar4 = lib_split1d_u16((short)&m_lam_dly_adapt_i_load_lo,0x1c);
    if ((uVar4 < uVar2) &&
       (uVar4 = lib_split1d_u16((short)&m_lam_dly_adapt_i_load_hi,0x1c), uVar2 < uVar4)) {
      lib_axis_set_a_u16(0x101c,0x1c,v_air_flow_ref);
      sVar3 = lib_split1d_u8((short)&m_lam_dly_adapt_i_air_wt,0x1c);
      lib_axis_set_a_u16(0xff4,0x1c,*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 0x3ff);
      sVar5 = lib_split1d_u16((short)&m_lam_dly_adapt_i_step,0x1c);
      uVar7 = lib_mul_s16_u16_s32(sVar5 + -0x8000,sVar3 << 8);
      uVar7 = lib_add_sat_s32(*(undefined2 *)((uint3)(param_1 + 0x52U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0x70000),
                              (short)uVar7,(short)((uint)uVar7 >> 0x10));
      *(short *)((uint3)(param_1 + 0x54U & 0x3fff) + 0x70000) = (short)((uint)uVar7 >> 0x10);
      *(short *)((uint3)(param_1 + 0x52U & 0x3fff) + 0x70000) = (short)uVar7;
      uVar6 = lib_clamp_s16(*(undefined2 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0x70000),
                            c_lam_dly_adapt_i_min,c_lam_dly_adapt_i_max);
      *(undefined2 *)((uint3)(param_1 + 0x54U & 0x3fff) + 0x70000) = uVar6;
    }
  }
  else {
    uVar6 = lib_mul_u16_shr16(v_air_flow_ref,0x7ff);
    uVar6 = lib_add_sat_u16(uVar1,uVar6);
    *(undefined2 *)((uint3)(param_1 + 0x4cU & 0x3fff) + 0x70000) = uVar6;
  }
  return;
}


/* ---- disassembly ----
0d78ba  mov [-r0],r9
0d78bc  mov [-r0],r8
0d78be  mov [-r0],r7
0d78c0  mov [-r0],r6
0d78c2  mov r6,r12
0d78c4  add r12,#0x4c
0d78c8  mov r8,[r12]
0d78ca  jb 0xfdba.0x6,0x0d78d4
0d78ce  cmp r8,0x610
0d78d2  jmpr cc_UGT,0x0d78e4
0d78d4  LAB_0d78d4: jb 0xfdba.0x6,0x0d78dc
0d78d8  jmpa cc_UC,0x0d7a52
0d78dc  LAB_0d78dc: cmp r8,0x612
0d78e0  jmpa cc_ULE,0x0d7a52
0d78e4  LAB_0d78e4: bset 0xfdba.0x4
0d78e6  mov r9,0xd6de
0d78ea  mov r12,#0xa72
0d78ee  mov r13,#0x1c
0d78f2  movbz r14,0xcada
0d78f6  calls 0x0a3002
0d78fa  mov r12,#0xa77
0d78fe  mov r13,#0x1c
0d7902  movbz r14,0xd6df
0d7906  calls 0x0a3058
0d790a  mov r12,#0x2196
0d790e  mov r13,#0x1c
0d7912  calls 0x0a3296
0d7916  mov r8,[r6+#0x98]
0d791a  sub r4,r8
0d791c  mov r7,r6
0d791e  add r7,#0x4e
0d7922  mov [r7],r4
0d7924  cmp r9,0x634
0d7928  jmpr cc_ULE,0x0d799a
0d792a  cmp r9,0x632
0d792e  jmpr cc_NC,0x0d799a
0d7930  movb RL1,0xcada
0d7934  cmpb RL1,0x269
0d7938  jmpr cc_ULE,0x0d799a
0d793a  cmpb RL1,0x268
0d793e  jmpr cc_NC,0x0d799a
0d7940  mov r12,#0xff4
0d7944  mov r13,#0x1c
0d7948  mov r14,[r7]
0d794a  add r14,#0x3ff
0d794e  calls 0x0a30b6
0d7952  mov r12,#0x1d5c
0d7956  mov r13,#0x1c
0d795a  calls 0x0a31a0
0d795e  mov r8,r4
0d7960  sub r8,#0x8000
0d7964  mov r12,#0x100e
0d7968  mov r13,#0x1c
0d796c  mov r14,0xd6e4
0d7970  calls 0x0a30b6
0d7974  mov r12,#0x3175
0d7978  mov r13,#0x1c
0d797c  calls 0x0a3168
0d7980  movbz r12,RL4
0d7982  movb RL1,[r6+#0x56]
0d7986  movbz r13,RL1
0d7988  mul r12,r13
0d798a  mov r13,0xfe0e
0d798e  mov r12,r8
0d7990  calls 0x0a4a42
0d7994  mov [r6+#0x50],r4
0d7998  jmpr cc_UC,0x0d79a0
0d799a  LAB_0d799a: mov r8,#0x0
0d799c  mov [r6+#0x50],r8
0d79a0  LAB_0d79a0: mov r12,#0xa6b
0d79a4  mov r13,#0x1c
0d79a8  movbz r14,0xcada
0d79ac  calls 0x0a3002
0d79b0  mov r12,#0x1b8c
0d79b4  mov r13,#0x1c
0d79b8  calls 0x0a31a0
0d79bc  cmp r4,r9
0d79be  jmpa cc_NC,0x0d7a6a
0d79c2  mov r12,#0x1b80
0d79c6  mov r13,#0x1c
0d79ca  calls 0x0a31a0
0d79ce  cmp r4,r9
0d79d0  jmpa cc_ULE,0x0d7a6a
0d79d4  mov r12,#0x101c
0d79d8  mov r13,#0x1c
0d79dc  mov r14,0xd6e4
0d79e0  calls 0x0a30b6
0d79e4  mov r12,#0x314f
0d79e8  mov r13,#0x1c
0d79ec  calls 0x0a3168
0d79f0  movbz r8,RL4
0d79f2  mov r12,#0xff4
0d79f6  mov r13,#0x1c
0d79fa  mov r14,[r7]
0d79fc  add r14,#0x3ff
0d7a00  calls 0x0a30b6
0d7a04  mov r12,#0x1d44
0d7a08  mov r13,#0x1c
0d7a0c  calls 0x0a31a0
0d7a10  mov r12,r4
0d7a12  sub r12,#0x8000
0d7a16  mov r13,r8
0d7a18  shl r13,#0x8
0d7a1a  calls 0x0a4a96
0d7a1e  mov r14,r4
0d7a20  mov r15,r5
0d7a22  mov r8,r6
0d7a24  add r8,#0x52
0d7a28  mov r12,[r8+]
0d7a2a  mov r13,[r8]
0d7a2c  calls 0x0a4290
0d7a30  mov r8,r6
0d7a32  add r8,#0x52
0d7a36  mov [r8+#0x2],r5
0d7a3a  mov [r8],r4
0d7a3c  mov r12,[r6+#0x54]
0d7a40  mov r13,0x954
0d7a44  mov r14,0x952
0d7a48  calls 0x0a4756
0d7a4c  mov [r6+#0x54],r4
0d7a50  jmpr cc_UC,0x0d7a6a
0d7a52  LAB_0d7a52: mov r9,r12
0d7a54  mov r12,0xd6e4
0d7a58  mov r13,#0x7ff
0d7a5c  calls 0x0a4b74
0d7a60  mov r13,r4
0d7a62  mov r12,r8
0d7a64  calls 0x0a42e6
0d7a68  mov [r9],r4
0d7a6a  LAB_0d7a6a: mov r6,[r0+]
0d7a6c  mov r7,[r0+]
0d7a6e  mov r8,[r0+]
0d7a70  mov r9,[r0+]
0d7a72  ret
*/
