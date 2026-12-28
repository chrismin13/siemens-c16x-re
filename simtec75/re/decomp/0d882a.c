// lam_o2_down_signal @ 0d882a  (652 bytes)

/* read rear O2 ADC 0xF9C4&0x3FF -> +0x98, 6-sample gradient/adaptive envelope, calls 0d87f6 */

void lam_o2_down_signal(void)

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
  if ((((DAT_00f4f6 & 1) == 0) && (DAT_00cbf7 != '\0')) &&
     (DAT_00cbf7 = DAT_00cbf7 + -1, DAT_00cbf7 == '\0')) {
    lam_o2_down_plaus_cond();
  }
  if ((v_nvm_flags & 0x2000) == 0) {
    *(ushort *)((uint3)(sVar3 + 0x98U & 0x3fff) + 0x70000) = DAT_00f9c4 & 0x3ff;
  }
  uVar7 = sVar3 + 0x98;
  *(char *)((uint3)(sVar3 + 0x9aU & 0x3fff) + 0x70000) =
       (char)(*(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000) >> 2);
  if (((v_eng_flags & 1) == 0) && ((v_eng_flags2 & 0x2000) != 0)) {
    sVar4 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000);
    uVar5 = sVar3 + 0xb2;
    if (5 < *(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000)) {
      *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) | 8;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = 0;
    }
    if ((*(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) & 8) != 0) {
      *(short *)((uint3)(sVar3 + 0xb0U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(sVar3 + 0xb0U & 0x3fff) + 0x70000) -
           *(short *)((uint3)(sVar3 + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) * 2 +
                              0xb4 & 0x3fff) + 0x70000);
    }
    *(short *)((uint3)(sVar3 + 0xb4 + (ushort)*(byte *)((uint3)(uVar5 & 0x3fff) + 0x70000) * 2 &
                      0x3fff) + 0x70000) = sVar4 * 0x40;
    uVar1 = sVar3 + 0xb0;
    *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + sVar4 * 0x40;
    if ((*(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) & 8) != 0) {
      *(short *)((uint3)(sVar3 + 0xa6U & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) / 6;
    }
    *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(uVar5 & 0x3fff) + 0x70000) + '\x01';
    puVar2 = (ushort *)(sVar3 + 0xaa);
    *(undefined2 *)((uint3)((ushort)puVar2 & 0x3fff) + 0x70000) = 0;
    bVar8 = 0;
    do {
      uVar5 = lib_abs_s16_rt(*(undefined2 *)
                              ((uint3)(sVar3 + 0xb4 + (ushort)bVar8 * 2 & 0x3fff) + 0x70000));
      if (uVar5 != *puVar2 && *puVar2 <= uVar5) {
        *(ushort *)((uint3)((ushort)puVar2 & 0x3fff) + 0x70000) = uVar5;
      }
      bVar8 = bVar8 + 1;
    } while (bVar8 < 6);
    if ((v_eng_flags & 0x20) == 0) {
      uVar5 = sVar3 + 0xac;
      if (*(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) != 0) {
        *(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) =
             *(short *)((uint3)(uVar5 & 0x3fff) + 0x70000) + -1;
        return;
      }
      *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) | 4;
      uVar6 = c_o2_dn_env_pt1_fast;
      if (*(ushort *)((uint3)(sVar3 + 0x9cU & 0x3fff) + 0x70000) <=
          *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000)) {
        uVar6 = c_o2_dn_env_pt1_slow;
      }
      uVar6 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000),
                           *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) << 6,uVar6);
      *(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000) = uVar6;
      if (*(ushort *)((uint3)(sVar3 + 0x9eU & 0x3fff) + 0x70000) <
          *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000)) {
        *(undefined2 *)((uint3)(sVar3 + 0xa8U & 0x3fff) + 0x70000) = 0;
        uVar6 = c_o2_dn_env_pt1_fast;
      }
      else {
        uVar6 = c_o2_dn_env_pt1_slow;
        if (*(short *)((uint3)(sVar3 + 0xa6U & 0x3fff) + 0x70000) < *(short *)(sVar3 + 0xa8)) {
          *(undefined2 *)((uint3)((ushort)(sVar3 + 0xa8) & 0x3fff) + 0x70000) =
               *(undefined2 *)((uint3)(sVar3 + 0xa6U & 0x3fff) + 0x70000);
          uVar6 = c_o2_dn_env_pt1_slow;
        }
      }
      uVar6 = lib_lerp_u16(*(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000),
                           *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) << 6,uVar6);
      *(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000) = uVar6;
      uVar6 = lib_absdiff_u16(*(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000));
      uVar6 = lib_mul_u16_u8_shr8(uVar6,c_o2_dn_hyst_gain);
      uVar7 = sVar3 + 0xa4;
      *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = uVar6;
      uVar6 = lib_clamp_u16(*(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000),c_o2_dn_filt_min,
                            (short)m_inj_angle_run_data + 0x2a);
      *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000) = uVar6;
      uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000));
      if ((ushort)(*(short *)((uint3)(uVar7 & 0x3fff) + 0x70000) * 2) < uVar5) {
        *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) =
             *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) & 0xfffd;
        uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000));
        *(ushort *)((uint3)(sVar3 + 0x9eU & 0x3fff) + 0x70000) = uVar5 >> 6;
        uVar7 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000),
                                *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000));
        *(ushort *)((uint3)(sVar3 + 0x9cU & 0x3fff) + 0x70000) = uVar7 >> 6;
        return;
      }
      *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) | 2;
      uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000),
                              *(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000));
      *(ushort *)((uint3)(sVar3 + 0x9cU & 0x3fff) + 0x70000) = uVar5 >> 7;
      *(ushort *)((uint3)(sVar3 + 0x9eU & 0x3fff) + 0x70000) = uVar5 >> 7;
      uVar6 = lib_add_sat_u16(*(short *)((uint3)(sVar3 + 0x9eU & 0x3fff) + 0x70000) << 6,
                              *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar3 + 0xa0U & 0x3fff) + 0x70000) = uVar6;
      uVar6 = lib_sub_sat_u16(*(short *)((uint3)(sVar3 + 0x9cU & 0x3fff) + 0x70000) << 6,
                              *(undefined2 *)((uint3)(uVar7 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0x70000) = uVar6;
      return;
    }
    *(undefined2 *)((uint3)(sVar3 + 0xacU & 0x3fff) + 0x70000) = c_o2_dn_fc_settle_tmr;
    *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) =
         *(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) & 0xfffb;
  }
  *(undefined2 *)((uint3)(sVar3 + 0xa8U & 0x3fff) + 0x70000) = 0;
  return;
}


/* ---- disassembly ----
0d882a  mov [-r0],r9
0d882c  mov [-r0],r8
0d882e  mov [-r0],r7
0d8830  mov [-r0],r6
0d8832  mov r8,0xf5ec
0d8836  mov r12,0xf4f6
0d883a  jb r12.0x0,0x0d8852
0d883e  movb RL1,0xcbf7
0d8842  jmpr cc_EQ,0x0d8852
0d8844  addb 0xcbf7,0xff1e
0d8848  movb RL1,0xcbf7
0d884c  jmpr cc_NE,0x0d8852
0d884e  calls 0x0d87f6
0d8852  LAB_0d8852: jb 0xfd84.0xd,0x0d8862
0d8856  mov r9,0xf9c4
0d885a  and r9,#0x3ff
0d885e  mov [r8+#0x98],r9
0d8862  LAB_0d8862: mov r7,r8
0d8864  add r7,#0x98
0d8868  mov r9,[r7]
0d886a  shr r9,#0x2
0d886c  mov r6,r9
0d886e  movb [r8+#0x9a],RL6
0d8872  jnb 0xfdbe.0x0,0x0d887a
0d8876  jmpa cc_UC,0x0d8aa6
0d887a  LAB_0d887a: jb 0xfdc2.0xd,0x0d8882
0d887e  jmpa cc_UC,0x0d8aa6
0d8882  LAB_0d8882: mov r12,[r7]
0d8884  mov r13,[r8+#0xae]
0d8888  calls 0x0a4e66
0d888c  shl r4,#0x6
0d888e  mov r12,r4
0d8890  mov r9,[r7]
0d8892  mov [r8+#0xae],r9
0d8896  mov r13,r8
0d8898  add r13,#0xb2
0d889c  movb RL6,[r13]
0d889e  cmpb RL6,#0x5
0d88a0  jmpr cc_ULE,0x0d88b4
0d88a2  mov r9,r8
0d88a4  add r9,#0x96
0d88a8  mov r6,[r9]
0d88aa  or r6,#0x8
0d88ae  mov [r9],r6
0d88b0  movb RL6,#0x0
0d88b2  movb [r13],RL6
0d88b4  LAB_0d88b4: mov r9,[r8+#0x96]
0d88b8  jnb r9.0x3,0x0d88d6
0d88bc  movb RL6,[r13]
0d88be  movbz r9,RL6
0d88c0  shl r9,#0x1
0d88c2  mov r6,r8
0d88c4  add r6,r9
0d88c6  mov r9,[r6+#0xb4]
0d88ca  mov r6,r8
0d88cc  add r6,#0xb0
0d88d0  mov r14,[r6]
0d88d2  sub r14,r9
0d88d4  mov [r6],r14
0d88d6  LAB_0d88d6: movb RL6,[r13]
0d88d8  movbz r9,RL6
0d88da  shl r9,#0x1
0d88dc  mov r15,r8
0d88de  add r15,#0xb4
0d88e2  mov r6,r15
0d88e4  add r6,r9
0d88e6  mov [r6],r12
0d88e8  mov r14,r8
0d88ea  add r14,#0xb0
0d88ee  mov r9,[r14]
0d88f0  add r9,r12
0d88f2  mov [r14],r9
0d88f4  mov r9,[r8+#0x96]
0d88f8  jnb r9.0x3,0x0d890e
0d88fc  mov r9,[r14]
0d88fe  mov r6,#0x6
0d8900  mov 0xfe0e,r9
0d8904  div r6
0d8906  mov r9,0xfe0e
0d890a  mov [r8+#0xa6],r9
0d890e  LAB_0d890e: movb RL6,[r13]
0d8910  addb RL6,#0x1
0d8912  movb [r13],RL6
0d8914  mov r9,#0x0
0d8916  mov r12,r8
0d8918  add r12,#0xaa
0d891c  mov [r12],r9
0d891e  movb RL6,#0x0
0d8920  LAB_0d8920: mov [-r0],r15
0d8922  mov [-r0],r12
0d8924  movbz r13,RL6
0d8926  shl r13,#0x1
0d8928  add r15,r13
0d892a  mov r12,[r15]
0d892c  calls 0x0dfe46
0d8930  mov r9,r4
0d8932  mov r12,[r0+]
0d8934  mov r15,[r0+]
0d8936  mov r1,r12
0d8938  cmp r9,[r1]
0d893a  jmpr cc_ULE,0x0d893e
0d893c  mov [r12],r9
0d893e  LAB_0d893e: addb RL6,#0x1
0d8940  cmpb RL6,#0x5
0d8942  jmpr cc_ULE,0x0d8920
0d8944  jnb 0xfdbe.0x5,0x0d894c
0d8948  jmpa cc_UC,0x0d8a90
0d894c  LAB_0d894c: mov r12,r8
0d894e  add r12,#0xac
0d8952  mov r9,[r12]
0d8954  jmpa cc_NE,0x0d8a88
0d8958  mov r9,r8
0d895a  add r9,#0x96
0d895e  mov r6,[r9]
0d8960  or r6,#0x4
0d8962  mov [r9],r6
0d8964  mov r9,[r7]
0d8966  mov r6,[r8+#0x9c]
0d896a  cmp r9,r6
0d896c  jmpr cc_NC,0x0d8974
0d896e  mov r9,0x85c
0d8972  jmpr cc_UC,0x0d8978
0d8974  LAB_0d8974: mov r9,0x85e
0d8978  LAB_0d8978: mov r12,[r8+#0xa2]
0d897c  mov r13,[r7]
0d897e  shl r13,#0x6
0d8980  mov r14,r9
0d8982  calls 0x0a438a
0d8986  mov [r8+#0xa2],r4
0d898a  mov r9,[r7]
0d898c  mov r6,[r8+#0x9e]
0d8990  cmp r9,r6
0d8992  jmpr cc_ULE,0x0d89a0
0d8994  mov r9,#0x0
0d8996  mov [r8+#0xa8],r9
0d899a  mov r9,0x85c
0d899e  jmpr cc_UC,0x0d89ba
0d89a0  LAB_0d89a0: mov r12,r8
0d89a2  add r12,#0xa6
0d89a6  mov r9,[r12]
0d89a8  mov r13,r8
0d89aa  add r13,#0xa8
0d89ae  mov r1,r13
0d89b0  cmp r9,[r1]
0d89b2  jmpr cc_SGE,0x0d89b6
0d89b4  mov [r13],[r12]
0d89b6  LAB_0d89b6: mov r9,0x85e
0d89ba  LAB_0d89ba: mov r12,[r8+#0xa0]
0d89be  mov r13,[r7]
0d89c0  shl r13,#0x6
0d89c2  mov r14,r9
0d89c4  calls 0x0a438a
0d89c8  mov [r8+#0xa0],r4
0d89cc  mov r12,[r8+#0xa0]
0d89d0  mov r13,[r8+#0xa2]
0d89d4  calls 0x0a4ea8
0d89d8  mov r12,r4
0d89da  movbz r13,0x1b2
0d89de  calls 0x0a4b1a
0d89e2  mov r6,r8
0d89e4  add r6,#0xa4
0d89e8  mov [r6],r4
0d89ea  mov r12,[r6]
0d89ec  mov r13,0x86c
0d89f0  mov r14,#0x3333
0d89f4  calls 0x0a478a
0d89f8  mov [r6],r4
0d89fa  mov r12,[r8+#0xa0]
0d89fe  mov r13,[r8+#0xa2]
0d8a02  calls 0x0a4eb2
0d8a06  mov r9,r4
0d8a08  mov r7,[r6]
0d8a0a  shl r7,#0x1
0d8a0c  cmp r7,r9
0d8a0e  jmpr cc_C,0x0d8a58
0d8a10  mov r9,r8
0d8a12  add r9,#0x96
0d8a16  mov r7,[r9]
0d8a18  or r7,#0x2
0d8a1a  mov [r9],r7
0d8a1c  mov r12,[r8+#0xa0]
0d8a20  mov r13,[r8+#0xa2]
0d8a24  calls 0x0a42e6
0d8a28  mov r9,r4
0d8a2a  shr r9,#0x1
0d8a2c  shr r9,#0x6
0d8a2e  mov [r8+#0x9c],r9
0d8a32  mov [r8+#0x9e],r9
0d8a36  mov r12,[r8+#0x9e]
0d8a3a  shl r12,#0x6
0d8a3c  mov r13,[r6]
0d8a3e  calls 0x0a42e6
0d8a42  mov [r8+#0xa0],r4
0d8a46  mov r12,[r8+#0x9c]
0d8a4a  shl r12,#0x6
0d8a4c  mov r13,[r6]
0d8a4e  calls 0x0a4eb2
0d8a52  mov [r8+#0xa2],r4
0d8a56  jmpr cc_UC,0x0d8aac
0d8a58  LAB_0d8a58: mov r9,r8
0d8a5a  add r9,#0x96
0d8a5e  mov r7,[r9]
0d8a60  and r7,#0xfffd
0d8a64  mov [r9],r7
0d8a66  mov r12,[r8+#0xa0]
0d8a6a  mov r13,[r6]
0d8a6c  calls 0x0a4eb2
0d8a70  shr r4,#0x6
0d8a72  mov [r8+#0x9e],r4
0d8a76  mov r12,[r8+#0xa2]
0d8a7a  mov r13,[r6]
0d8a7c  calls 0x0a42e6
0d8a80  shr r4,#0x6
0d8a82  mov [r8+#0x9c],r4
0d8a86  jmpr cc_UC,0x0d8aac
0d8a88  LAB_0d8a88: mov r8,[r12]
0d8a8a  sub r8,#0x1
0d8a8c  mov [r12],r8
0d8a8e  jmpr cc_UC,0x0d8aac
0d8a90  LAB_0d8a90: mov r9,0x71c
0d8a94  mov [r8+#0xac],r9
0d8a98  mov r9,r8
0d8a9a  add r9,#0x96
0d8a9e  mov r6,[r9]
0d8aa0  and r6,#0xfffb
0d8aa4  mov [r9],r6
0d8aa6  LAB_0d8aa6: mov r9,#0x0
0d8aa8  mov [r8+#0xa8],r9
0d8aac  LAB_0d8aac: mov r6,[r0+]
0d8aae  mov r7,[r0+]
0d8ab0  mov r8,[r0+]
0d8ab2  mov r9,[r0+]
0d8ab4  rets
*/
