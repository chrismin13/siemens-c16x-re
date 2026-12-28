// lam_o2_up_signal @ 0d8b66  (610 bytes)

/* read front O2 ADC 0xF9C8&0x3FF -> +0x6A, 6-sample gradient/adaptive envelope */

void lam_o2_up_signal(void)

{
  ushort uVar1;
  ushort *puVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  
  sVar3 = v_lam_obj_ptr;
  if ((v_nvm_flags & 0x4000) == 0) {
    *(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000) = DAT_00f9c8 & 0x3ff;
  }
  if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
    sVar4 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(sVar3 + 0x84U & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar3 + 0x84U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000);
    uVar5 = sVar3 + 0x94;
    if (5 < *(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000)) {
      *(ushort *)((uint3)(sVar3 + 0x68U & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(sVar3 + 0x68U & 0x3fff) + 0x70000) | 0x80;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
    }
    uVar1 = sVar3 + 0x68;
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x80) != 0) {
      *(short *)((uint3)(sVar3 + 0x92U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(sVar3 + 0x92U & 0x3fff) + 0x70000) -
           *(short *)((uint3)(sVar3 + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) * 2 +
                              0x86 & 0x3fff) + 0x70000);
    }
    *(short *)((uint3)(sVar3 + 0x86 + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) * 2 &
                      0x3fff) + 0x70000) = sVar4 * 0x40;
    uVar7 = sVar3 + 0x92;
    *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) + sVar4 * 0x40;
    if ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x80) != 0) {
      *(short *)((uint3)(sVar3 + 0x7cU & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) / 6;
    }
    *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) + '\x01';
    puVar2 = (ushort *)(sVar3 + 0x80);
    *(undefined2 *)((uint3)((ushort)puVar2 & 0x3fff) + 0x70000) = 0;
    bVar8 = 0;
    do {
      uVar5 = lib_abs_s16_rt(*(undefined2 *)
                              ((uint3)(sVar3 + 0x86 + (ushort)bVar8 * 2 & 0x3fff) + 0x70000));
      if (uVar5 != *puVar2 && *puVar2 <= uVar5) {
        *(ushort *)((uint3)((ushort)puVar2 & 0x3fff) + 0x70000) = uVar5;
      }
      bVar8 = bVar8 + 1;
    } while (bVar8 < 6);
    if ((v_eng_flags & 0x20) == 0) {
      uVar6 = c_o2_up_filt_fast_k;
      if (*(ushort *)((uint3)(sVar3 + 0x76U & 0x3fff) + 0x70000) <=
          *(ushort *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000)) {
        uVar6 = c_o2_up_filt_slow_k;
      }
      uVar6 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000),
                           *(short *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000) << 6,uVar6);
      *(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000) = uVar6;
      if (*(ushort *)((uint3)(sVar3 + 0x78U & 0x3fff) + 0x70000) <
          *(ushort *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000)) {
        *(undefined2 *)((uint3)(sVar3 + 0x7eU & 0x3fff) + 0x70000) = 0;
        uVar6 = c_o2_up_filt_fast_k;
      }
      else {
        uVar6 = c_o2_up_filt_slow_k;
        if (*(short *)((uint3)(sVar3 + 0x7cU & 0x3fff) + 0x70000) < *(short *)(sVar3 + 0x7e)) {
          *(undefined2 *)((uint3)((ushort)(sVar3 + 0x7e) & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar3 + 0x7cU & 0x3fff) + 0x70000);
          uVar6 = c_o2_up_filt_slow_k;
        }
      }
      uVar6 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000),
                           *(short *)((uint3)(sVar3 + 0x6aU & 0x3fff) + 0x70000) << 6,uVar6);
      *(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000) = uVar6;
      uVar6 = lib_absdiff_u16(*(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000));
      uVar6 = lib_mul_u16_u8_shr8(uVar6,c_o2_up_hyst_gain);
      uVar5 = sVar3 + 0x7a;
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = uVar6;
      uVar6 = lib_clamp_u16(*(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000),c_o2_up_filt_min,
                            (short)m_inj_angle_run_data + 0x2a);
      *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = uVar6;
      uVar7 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000));
      if ((ushort)(*(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) * 2) < uVar7) {
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffdf;
        uVar7 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
        *(ushort *)((uint3)(sVar3 + 0x78U & 0x3fff) + 0x70000) = uVar7 >> 6;
        uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
        *(ushort *)((uint3)(sVar3 + 0x76U & 0x3fff) + 0x70000) = uVar5 >> 6;
      }
      else {
        *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x20;
        uVar7 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000));
        *(ushort *)((uint3)(sVar3 + 0x76U & 0x3fff) + 0x70000) = uVar7 >> 7;
        *(ushort *)((uint3)(sVar3 + 0x78U & 0x3fff) + 0x70000) = uVar7 >> 7;
        uVar6 = lib_add_sat_u16(*(short *)((uint3)(sVar3 + 0x78U & 0x3fff) + 0x70000) << 6,
                                *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
        *(undefined2 *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000) = uVar6;
        uVar6 = lib_sub_sat_u16(*(short *)((uint3)(sVar3 + 0x76U & 0x3fff) + 0x70000) << 6,
                                *(undefined2 *)((uint3)(uVar5 & 0x3fff) + 0x70000));
        *(undefined2 *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000) = uVar6;
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar3 + 0x7eU & 0x3fff) + 0x70000) = 0;
    }
    if ((((v_lam_cl_flags & 1) == 0) ||
        (*(ushort *)((uint3)(sVar3 + 0x72U & 0x3fff) + 0x70000) <=
         *(ushort *)((uint3)(sVar3 + 0x74U & 0x3fff) + 0x70000))) ||
       (*(ushort *)((uint3)(sVar3 + 0x70U & 0x3fff) + 0x70000) < c_o2_up_rich_cnt_min)) {
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0xffbf;
    }
    else {
      *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) | 0x40;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar3 + 0x7eU & 0x3fff) + 0x70000) = 0;
  }
  return;
}


/* ---- disassembly ----
0d8b66  mov [-r0],r9
0d8b68  mov [-r0],r8
0d8b6a  mov [-r0],r7
0d8b6c  mov [-r0],r6
0d8b6e  mov r8,0xf5ec
0d8b72  jb 0xfd84.0xe,0x0d8b82
0d8b76  mov r12,0xf9c8
0d8b7a  and r12,#0x3ff
0d8b7e  mov [r8+#0x6a],r12
0d8b82  LAB_0d8b82: jnb 0xfdbe.0x0,0x0d8b8a
0d8b86  jmpa cc_UC,0x0d8db8
0d8b8a  LAB_0d8b8a: jb 0xfdc2.0xd,0x0d8b92
0d8b8e  jmpa cc_UC,0x0d8db8
0d8b92  LAB_0d8b92: mov r12,[r8+#0x6a]
0d8b96  mov r13,[r8+#0x84]
0d8b9a  calls 0x0a4e66
0d8b9e  shl r4,#0x6
0d8ba0  mov r12,r4
0d8ba2  mov r9,[r8+#0x6a]
0d8ba6  mov [r8+#0x84],r9
0d8baa  mov r13,r8
0d8bac  add r13,#0x94
0d8bb0  movb RL6,[r13]
0d8bb2  cmpb RL6,#0x5
0d8bb4  jmpr cc_ULE,0x0d8bc8
0d8bb6  mov r9,r8
0d8bb8  add r9,#0x68
0d8bbc  mov r6,[r9]
0d8bbe  or r6,#0x80
0d8bc2  mov [r9],r6
0d8bc4  movb RL6,#0x0
0d8bc6  movb [r13],RL6
0d8bc8  LAB_0d8bc8: mov r7,r8
0d8bca  add r7,#0x68
0d8bce  mov r9,[r7]
0d8bd0  jnb r9.0x7,0x0d8bee
0d8bd4  movb RL6,[r13]
0d8bd6  movbz r9,RL6
0d8bd8  shl r9,#0x1
0d8bda  mov r6,r8
0d8bdc  add r6,r9
0d8bde  mov r9,[r6+#0x86]
0d8be2  mov r6,r8
0d8be4  add r6,#0x92
0d8be8  mov r14,[r6]
0d8bea  sub r14,r9
0d8bec  mov [r6],r14
0d8bee  LAB_0d8bee: movb RL6,[r13]
0d8bf0  movbz r9,RL6
0d8bf2  shl r9,#0x1
0d8bf4  mov r15,r8
0d8bf6  add r15,#0x86
0d8bfa  mov r6,r15
0d8bfc  add r6,r9
0d8bfe  mov [r6],r12
0d8c00  mov r14,r8
0d8c02  add r14,#0x92
0d8c06  mov r9,[r14]
0d8c08  add r9,r12
0d8c0a  mov [r14],r9
0d8c0c  mov r9,[r7]
0d8c0e  jnb r9.0x7,0x0d8c24
0d8c12  mov r9,[r14]
0d8c14  mov r6,#0x6
0d8c16  mov 0xfe0e,r9
0d8c1a  div r6
0d8c1c  mov r9,0xfe0e
0d8c20  mov [r8+#0x7c],r9
0d8c24  LAB_0d8c24: movb RL6,[r13]
0d8c26  addb RL6,#0x1
0d8c28  movb [r13],RL6
0d8c2a  mov r9,#0x0
0d8c2c  mov r12,r8
0d8c2e  add r12,#0x80
0d8c32  mov [r12],r9
0d8c34  movb RL6,#0x0
0d8c36  LAB_0d8c36: mov [-r0],r15
0d8c38  mov [-r0],r12
0d8c3a  movbz r13,RL6
0d8c3c  shl r13,#0x1
0d8c3e  add r15,r13
0d8c40  mov r12,[r15]
0d8c42  calls 0x0dfe46
0d8c46  mov r9,r4
0d8c48  mov r12,[r0+]
0d8c4a  mov r15,[r0+]
0d8c4c  mov r1,r12
0d8c4e  cmp r9,[r1]
0d8c50  jmpr cc_ULE,0x0d8c54
0d8c52  mov [r12],r9
0d8c54  LAB_0d8c54: addb RL6,#0x1
0d8c56  cmpb RL6,#0x5
0d8c58  jmpr cc_ULE,0x0d8c36
0d8c5a  jnb 0xfdbe.0x5,0x0d8c62
0d8c5e  jmpa cc_UC,0x0d8d84
0d8c62  LAB_0d8c62: mov r9,[r8+#0x6a]
0d8c66  mov r6,[r8+#0x76]
0d8c6a  cmp r9,r6
0d8c6c  jmpr cc_NC,0x0d8c74
0d8c6e  mov r9,0x84e
0d8c72  jmpr cc_UC,0x0d8c78
0d8c74  LAB_0d8c74: mov r9,0x850
0d8c78  LAB_0d8c78: mov r12,[r8+#0x74]
0d8c7c  mov r13,[r8+#0x6a]
0d8c80  shl r13,#0x6
0d8c82  mov r14,r9
0d8c84  calls 0x0a438a
0d8c88  mov [r8+#0x74],r4
0d8c8c  mov r9,[r8+#0x6a]
0d8c90  mov r6,[r8+#0x78]
0d8c94  cmp r9,r6
0d8c96  jmpr cc_ULE,0x0d8ca4
0d8c98  mov r9,#0x0
0d8c9a  mov [r8+#0x7e],r9
0d8c9e  mov r9,0x84e
0d8ca2  jmpr cc_UC,0x0d8cbe
0d8ca4  LAB_0d8ca4: mov r13,r8
0d8ca6  add r13,#0x7c
0d8caa  mov r9,[r13]
0d8cac  mov r12,r8
0d8cae  add r12,#0x7e
0d8cb2  mov r1,r12
0d8cb4  cmp r9,[r1]
0d8cb6  jmpr cc_SGE,0x0d8cba
0d8cb8  mov [r12],[r13]
0d8cba  LAB_0d8cba: mov r9,0x850
0d8cbe  LAB_0d8cbe: mov r12,[r8+#0x72]
0d8cc2  mov r13,[r8+#0x6a]
0d8cc6  shl r13,#0x6
0d8cc8  mov r14,r9
0d8cca  calls 0x0a438a
0d8cce  mov [r8+#0x72],r4
0d8cd2  mov r12,[r8+#0x72]
0d8cd6  mov r13,[r8+#0x74]
0d8cda  calls 0x0a4ea8
0d8cde  mov r12,r4
0d8ce0  movbz r13,0x1b3
0d8ce4  calls 0x0a4b1a
0d8ce8  mov r6,r8
0d8cea  add r6,#0x7a
0d8cee  mov [r6],r4
0d8cf0  mov r12,[r6]
0d8cf2  mov r13,0x888
0d8cf6  mov r14,#0x3333
0d8cfa  calls 0x0a478a
0d8cfe  mov [r6],r4
0d8d00  mov r12,[r8+#0x72]
0d8d04  mov r13,[r8+#0x74]
0d8d08  calls 0x0a4eb2
0d8d0c  mov r9,r4
0d8d0e  mov r12,[r6]
0d8d10  shl r12,#0x1
0d8d12  cmp r12,r9
0d8d14  jmpr cc_C,0x0d8d5a
0d8d16  mov r9,[r7]
0d8d18  or r9,#0x20
0d8d1c  mov [r7],r9
0d8d1e  mov r12,[r8+#0x72]
0d8d22  mov r13,[r8+#0x74]
0d8d26  calls 0x0a42e6
0d8d2a  mov r9,r4
0d8d2c  shr r9,#0x1
0d8d2e  shr r9,#0x6
0d8d30  mov [r8+#0x76],r9
0d8d34  mov [r8+#0x78],r9
0d8d38  mov r12,[r8+#0x78]
0d8d3c  shl r12,#0x6
0d8d3e  mov r13,[r6]
0d8d40  calls 0x0a42e6
0d8d44  mov [r8+#0x72],r4
0d8d48  mov r12,[r8+#0x76]
0d8d4c  shl r12,#0x6
0d8d4e  mov r13,[r6]
0d8d50  calls 0x0a4eb2
0d8d54  mov [r8+#0x74],r4
0d8d58  jmpr cc_UC,0x0d8d8a
0d8d5a  LAB_0d8d5a: mov r9,[r7]
0d8d5c  and r9,#0xffdf
0d8d60  mov [r7],r9
0d8d62  mov r12,[r8+#0x72]
0d8d66  mov r13,[r6]
0d8d68  calls 0x0a4eb2
0d8d6c  shr r4,#0x6
0d8d6e  mov [r8+#0x78],r4
0d8d72  mov r12,[r8+#0x74]
0d8d76  mov r13,[r6]
0d8d78  calls 0x0a42e6
0d8d7c  shr r4,#0x6
0d8d7e  mov [r8+#0x76],r4
0d8d82  jmpr cc_UC,0x0d8d8a
0d8d84  LAB_0d8d84: mov r9,#0x0
0d8d86  mov [r8+#0x7e],r9
0d8d8a  LAB_0d8d8a: jnb 0xfdb6.0x0,0x0d8dae
0d8d8e  mov r9,[r8+#0x74]
0d8d92  mov r6,[r8+#0x72]
0d8d96  cmp r9,r6
0d8d98  jmpr cc_NC,0x0d8dae
0d8d9a  mov r9,[r8+#0x70]
0d8d9e  cmp r9,0x554
0d8da2  jmpr cc_C,0x0d8dae
0d8da4  mov r8,[r7]
0d8da6  or r8,#0x40
0d8daa  mov [r7],r8
0d8dac  jmpr cc_UC,0x0d8dbe
0d8dae  LAB_0d8dae: mov r8,[r7]
0d8db0  and r8,#0xffbf
0d8db4  mov [r7],r8
0d8db6  jmpr cc_UC,0x0d8dbe
0d8db8  LAB_0d8db8: mov r9,#0x0
0d8dba  mov [r8+#0x7e],r9
0d8dbe  LAB_0d8dbe: mov r6,[r0+]
0d8dc0  mov r7,[r0+]
0d8dc2  mov r8,[r0+]
0d8dc4  mov r9,[r0+]
0d8dc6  rets
*/
