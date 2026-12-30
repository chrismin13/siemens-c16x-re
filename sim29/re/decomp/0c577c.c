// lam_o2_up_diag_task @ 0c577c  (1308 bytes)

/* 10 ms (0c4a30, 1308B): upstream O2 sensor response / aging diagnostic state machine
   ([0xCE28+0xE4]), evaluates slope & voltage envelope ([+0x84..0x9A]) vs curves 0xFA47E/0xFA486 */

void lam_o2_up_diag_task(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  ushort unaff_r8;
  ushort unaff_r9;
  undefined1 local_a;
  
  sVar1 = v_lam_bank_ptr;
  uVar6 = v_eng_state_flags;
  if (((((((uVar6 & 0x100) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x8000) != 0)) &&
        (uVar6 = v_lam_flags_a, (uVar6 & 0x100) == 0)) &&
       (((uVar6 = v_eng_state_flags, (uVar6 & 0x2000) == 0 &&
         (*(ushort *)((uint3)(sVar1 + 0x92U & 0x3fff) + 0xf0000) < *(ushort *)(sVar1 + 0x90))) &&
        ((uVar6 = v_air_maf_pi_ref, uVar6 < DAT_0f1b98 && (uVar6 = v_lam_flags_a, (uVar6 & 8) == 0))
        )))) && ((uVar6 = v_ign_coil_fault_flags, (uVar6 & 0x400) == 0 ||
                 (uVar6 = DAT_00d25c, DAT_0f1fcc < uVar6)))) &&
     (sVar5 = v_lam_htr1_state, sVar5 == 4)) {
    if (*(short *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) != 0) {
      *(short *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) + -1;
    }
    if (*(short *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000) != -1) {
      *(short *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000) + 1;
    }
    sVar5 = *(short *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000);
    if (sVar5 == 0) {
      uVar6 = v_lam_sw_flags;
      if ((uVar6 & 0x1000) == 0) {
        if (*(ushort *)((uint3)(sVar1 + 0x84U & 0x3fff) + 0xf0000) <
            *(ushort *)((uint3)(sVar1 + 0x8cU & 0x3fff) + 0xf0000)) {
          uVar6 = v_lam_o2_flags;
          if ((uVar6 & 0x80) == 0) {
            if (*(ushort *)((uint3)(sVar1 + 0x8aU & 0x3fff) + 0xf0000) < DAT_0f1922) {
              *(undefined1 *)((uint3)(sVar1 + 0xe7U & 0x3fff) + 0xf0000) = 4;
              *(undefined1 *)((uint3)(sVar1 + 0xe6U & 0x3fff) + 0xf0000) = 0x10;
            }
            else {
              lib_axis_set_a_u8(0x1536,0x3d,
                                *(undefined1 *)((uint3)(sVar1 + 0x88U & 0x3fff) + 0xf0000));
              uVar2 = lib_split1d_u8(0x486,0x3e);
              *(undefined1 *)((uint3)(sVar1 + 0xe7U & 0x3fff) + 0xf0000) = uVar2;
              uVar2 = lib_split1d_u8(0x47e,0x3e);
              *(undefined1 *)((uint3)(sVar1 + 0xe6U & 0x3fff) + 0xf0000) = uVar2;
            }
            uVar3 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0x90U & 0x3fff) + 0xf0000),
                                    *(undefined2 *)((uint3)(sVar1 + 0x92U & 0x3fff) + 0xf0000));
            uVar3 = lib_mul_u16_u8_shr7_sat(uVar3,DAT_0f19e6);
            uVar4 = lib_muldiv_u16_s16_u16_rnd_sat(uVar3,DAT_0f1980,0x3333);
            *(undefined2 *)((uint3)(sVar1 + 0xf2U & 0x3fff) + 0xf0000) = uVar4;
            uVar3 = lib_mul_u16_shr8_sat
                              (uVar3,(ushort)*(byte *)((uint3)(sVar1 + 0xe7U & 0x3fff) + 0xf0000) <<
                                     6);
            uVar3 = lib_muldiv_u16_s16_u16_rnd_sat(uVar3,DAT_0f1982,0x3333);
            *(undefined2 *)((uint3)(sVar1 + 0xf4U & 0x3fff) + 0xf0000) = uVar3;
            sVar5 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0x98U & 0x3fff) + 0xf0000),
                                        DAT_0f19cf);
            if (*(short *)((uint3)(sVar1 + 0xf4U & 0x3fff) + 0xf0000) < sVar5) {
              *(short *)((uint3)(sVar1 + 0xf4U & 0x3fff) + 0xf0000) = sVar5;
            }
            uVar6 = v_lam_o2_flags;
            if (((uVar6 & 0x200) == 0) &&
               (*(short *)((uint3)(sVar1 + 0xf4U & 0x3fff) + 0xf0000) <=
                *(short *)((uint3)(sVar1 + 0x96U & 0x3fff) + 0xf0000))) {
              uVar6 = v_lam_o2_flags;
              v_lam_o2_flags = uVar6 | 0x200;
              uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0x92U & 0x3fff) + 0xf0000),
                                      DAT_0f21bc);
              if ((uVar6 < (ushort)(*(short *)((uint3)(sVar1 + 0x84U & 0x3fff) + 0xf0000) * 0x40))
                 || (uVar6 = lib_sub_sat_u16(*(undefined2 *)
                                              ((uint3)(sVar1 + 0x92U & 0x3fff) + 0xf0000),DAT_0f21b8
                                            ),
                    (ushort)(*(short *)((uint3)(sVar1 + 0x84U & 0x3fff) + 0xf0000) * 0x40) < uVar6))
              {
                uVar6 = v_lam_o2_flags;
                v_lam_o2_flags = uVar6 & 0xfeff;
              }
              else {
                uVar6 = v_lam_o2_flags;
                v_lam_o2_flags = uVar6 | 0x100;
              }
            }
            uVar6 = v_lam_o2_flags;
            if (((((uVar6 & 0x100) != 0) &&
                 (*(short *)((uint3)(sVar1 + 0xf4U & 0x3fff) + 0xf0000) <=
                  *(short *)((uint3)(sVar1 + 0x96U & 0x3fff) + 0xf0000))) &&
                (*(short *)((uint3)(sVar1 + 0x96U & 0x3fff) + 0xf0000) <=
                 *(short *)((uint3)(sVar1 + 0xf2U & 0x3fff) + 0xf0000))) &&
               (uVar6 = lib_mul_u16_shr8_sat
                                  (DAT_0f197e,
                                   (ushort)*(byte *)((uint3)(sVar1 + 0xe6U & 0x3fff) + 0xf0000) << 4
                                  ), *(ushort *)((uint3)(sVar1 + 0x9aU & 0x3fff) + 0xf0000) <= uVar6
               )) {
              uVar6 = v_lam_o2_flags;
              v_lam_o2_flags = uVar6 | 0x40;
              *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 1;
            }
          }
        }
        else if (*(ushort *)((uint3)(sVar1 + 0x8eU & 0x3fff) + 0xf0000) <
                 *(ushort *)((uint3)(sVar1 + 0x84U & 0x3fff) + 0xf0000)) {
          uVar6 = v_lam_o2_flags;
          v_lam_o2_flags = uVar6 & 0xfdff;
          uVar6 = v_lam_o2_flags;
          v_lam_o2_flags = uVar6 & 0xfeff;
          if (*(short *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) == 0) {
            uVar6 = v_lam_o2_flags;
            v_lam_o2_flags = uVar6 & 0xff7f;
          }
        }
      }
      else if (*(short *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) == 0) {
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 | 0x40;
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 & 0xff7f;
        *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 1;
      }
    }
    else if (sVar5 == 1) {
      *(undefined2 *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) = DAT_0f1e16;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xffbf;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 | 0x80;
      uVar6 = v_lam_flags_a;
      if ((uVar6 & 8) == 0) {
        DAT_00f55d = DAT_0f1e19;
        DAT_00f55e = DAT_0f1e13;
      }
      if (DAT_0f1e19 == '\0') {
        *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        uVar6 = DAT_00fda4;
        DAT_00fda4 = uVar6 | 0x10;
        DAT_00f55b = 0;
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 | 0x400;
        *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 2;
      }
    }
    else if (sVar5 == 2) {
      uVar6 = DAT_00fda4;
      if ((uVar6 & 0x10) == 0) {
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 & 0xfbff;
        uVar6 = v_lam_flags_a;
        if ((uVar6 & 8) == 0) {
          unaff_r8 = DAT_00f90e;
          unaff_r9 = DAT_00f90c;
        }
        if (unaff_r9 < unaff_r8) {
          uVar3 = lib_mul_u16_shrn_sat(unaff_r8 - unaff_r9,0x7b9,0xe);
          uVar3 = lib_add_sat_u16(unaff_r8,uVar3);
          uVar3 = lib_sub_sat_u16(0x3db,uVar3);
          uVar3 = lib_muldiv_u16_rnd_sat(0x15e0,unaff_r8 - unaff_r9,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000) = uVar3;
        }
        else {
          *(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000) = 0;
        }
        if (DAT_0f2276 == '\0') {
          uVar3 = lib_map1d_u16_x16(0x7390,*(undefined2 *)
                                            ((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar1 + 0xf6U & 0x3fff) + 0xf0000) = uVar3;
          uVar3 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000),
                                      -1 - DAT_0f19d1);
          uVar3 = lib_map1d_u16_x16(0x7390,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0xf8U & 0x3fff) + 0xf0000) = uVar3;
          uVar3 = lib_mul_u16_u8_shr7_sat
                            (*(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000),
                             (DAT_0f19d3 + 0xff) / 2);
          uVar3 = lib_map1d_u16_x16(0x7390,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0xfaU & 0x3fff) + 0xf0000) = uVar3;
          if (*(ushort *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000) < *(ushort *)(sVar1 + 0xee)) {
            local_a = DAT_0f18f0;
          }
          else {
            local_a = DAT_0f18ee;
          }
          uVar6 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000),
                                      local_a);
          *(undefined2 *)((uint3)(sVar1 + 0xfeU & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000);
          *(undefined2 *)((uint3)(sVar1 + 0x102U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000);
          if (uVar6 < 100) {
            uVar6 = (uVar6 << 8) / 100;
            uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000),
                                 *(undefined2 *)((uint3)(sVar1 + 0xf8U & 0x3fff) + 0xf0000),
                                 uVar6 << 8);
            *(undefined2 *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000) = uVar3;
            uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000),
                                 *(undefined2 *)((uint3)(sVar1 + 0xfaU & 0x3fff) + 0xf0000),
                                 uVar6 << 8);
            *(undefined2 *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000) = uVar3;
          }
          else {
            *(undefined2 *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0xf8U & 0x3fff) + 0xf0000);
            *(undefined2 *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0xfaU & 0x3fff) + 0xf0000);
          }
          if ((*(short *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000) <
               *(short *)((uint3)(sVar1 + 0xf6U & 0x3fff) + 0xf0000)) ||
             (*(short *)((uint3)(sVar1 + 0xf6U & 0x3fff) + 0xf0000) <
              *(short *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000))) {
            *(undefined2 *)((uint3)(sVar1 + 0xfcU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0xfeU & 0x3fff) + 0xf0000);
            *(undefined2 *)((uint3)(sVar1 + 0x100U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x102U & 0x3fff) + 0xf0000);
          }
          else {
            *(undefined2 *)((uint3)(sVar1 + 0xeaU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000);
            *(short *)((uint3)(sVar1 + 0xe8U & 0x3fff) + 0xf0000) =
                 *(short *)((uint3)(sVar1 + 0xe8U & 0x3fff) + 0xf0000) + 1;
            *(undefined2 *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000) = 0;
          }
          *(undefined2 *)((uint3)(sVar1 + 0xeeU & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000);
        }
        else {
          *(undefined2 *)((uint3)(sVar1 + 0xeaU & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0xecU & 0x3fff) + 0xf0000);
          *(short *)((uint3)(sVar1 + 0xe8U & 0x3fff) + 0xf0000) =
               *(short *)((uint3)(sVar1 + 0xe8U & 0x3fff) + 0xf0000) + 1;
        }
        *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 | 0x80;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xfdff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xfeff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xfbff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xffbf;
      *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 0;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar1 + 0x126U & 0x3fff) + 0xf0000) = DAT_0f1e16;
    *(undefined2 *)((uint3)(sVar1 + 0xf0U & 0x3fff) + 0xf0000) = 0xffff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xff7f;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xfdff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xfeff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xfbff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xffbf;
    uVar6 = v_lam_flags_a;
    if ((uVar6 & 8) == 0) {
      DAT_00f55d = '\0';
      DAT_00f55e = 0;
    }
    *(undefined2 *)((uint3)(sVar1 + 0xe4U & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c577c  mov [-r0],r9
0c577e  mov [-r0],r8
0c5780  mov [-r0],r7
0c5782  mov [-r0],r6
0c5784  sub r0,#0x4
0c5786  mov r4,0xd008
0c578a  mov [r0],r4
0c578c  jnb 0xfd30.0x8,0x0c5794
0c5790  jmpa cc_UC,0x0c5c5a
0c5794  LAB_0c5794: jb 0xfd30.0xf,0x0c579c
0c5798  jmpa cc_UC,0x0c5c5a
0c579c  LAB_0c579c: jnb 0xfd4a.0x8,0x0c57a4
0c57a0  jmpa cc_UC,0x0c5c5a
0c57a4  LAB_0c57a4: jnb 0xfd30.0xd,0x0c57ac
0c57a8  jmpa cc_UC,0x0c5c5a
0c57ac  LAB_0c57ac: add r4,#0x92
0c57b0  mov r5,[r4]
0c57b2  mov r2,[r0]
0c57b4  add r2,#0x90
0c57b8  cmp r5,[r2]
0c57ba  jmpa cc_NC,0x0c5c5a
0c57be  mov r4,0xd0da
0c57c2  cmp r4,0x1b98
0c57c6  jmpa cc_NC,0x0c5c5a
0c57ca  jnb 0xfd4a.0x3,0x0c57d2
0c57ce  jmpa cc_UC,0x0c5c5a
0c57d2  LAB_0c57d2: jnb 0xfdf6.0xa,0x0c57e2
0c57d6  mov r5,0xd25c
0c57da  cmp r5,0x1fcc
0c57de  jmpa cc_ULE,0x0c5c5a
0c57e2  LAB_0c57e2: mov r4,0xd03a
0c57e6  cmp r4,#0x4
0c57e8  jmpa cc_NE,0x0c5c5a
0c57ec  mov r5,[r0]
0c57ee  add r5,#0x126
0c57f2  mov r2,[r5]
0c57f4  cmp r2,#0x0
0c57f6  jmpr cc_EQ,0x0c5804
0c57f8  mov r5,[r0]
0c57fa  add r5,#0x126
0c57fe  mov r2,[r5]
0c5800  sub r2,#0x1
0c5802  mov [r5],r2
0c5804  LAB_0c5804: mov r4,[r0]
0c5806  add r4,#0xf0
0c580a  mov r5,[r4]
0c580c  cmp r5,#0xffff
0c5810  jmpr cc_NC,0x0c581e
0c5812  mov r4,[r0]
0c5814  add r4,#0xf0
0c5818  mov r5,[r4]
0c581a  add r5,#0x1
0c581c  mov [r4],r5
0c581e  LAB_0c581e: mov r4,[r0]
0c5820  add r4,#0xe4
0c5824  mov r5,[r4]
0c5826  cmp r5,#0x0
0c5828  jmpr cc_EQ,0x0c583a
0c582a  cmp r5,#0x1
0c582c  jmpa cc_EQ,0x0c59fe
0c5830  cmp r5,#0x2
0c5832  jmpa cc_EQ,0x0c5a48
0c5836  jmpa cc_UC,0x0c5c46
0c583a  LAB_0c583a: jnb 0xfdb2.0xc,0x0c5842
0c583e  jmpa cc_UC,0x0c59e4
0c5842  LAB_0c5842: mov r4,[r0]
0c5844  add r4,#0x84
0c5848  mov r5,[r4]
0c584a  mov r4,[r0]
0c584c  mov r2,[r4+#0x8c]
0c5850  cmp r5,r2
0c5852  jmpa cc_NC,0x0c59c0
0c5856  jnb 0xfdb0.0x7,0x0c585e
0c585a  jmpa cc_UC,0x0c5c8c
0c585e  LAB_0c585e: mov r5,[r4+#0x8a]
0c5862  cmp r5,0x1922
0c5866  jmpr cc_C,0x0c58a0
0c5868  mov r12,#0x1536
0c586c  mov r13,#0x3d
0c5870  movb RL5,[r4+#0x88]
0c5874  movbz r14,RL5
0c5876  calls 0x0973ea
0c587a  mov r12,#0x486
0c587e  mov r13,#0x3e
0c5882  calls 0x0975ec
0c5886  mov r5,[r0]
0c5888  movb [r5+#0xe7],RL4
0c588c  mov r12,#0x47e
0c5890  mov r13,#0x3e
0c5894  calls 0x0975ec
0c5898  mov r5,[r0]
0c589a  movb [r5+#0xe6],RL4
0c589e  jmpr cc_UC,0x0c58b2
0c58a0  LAB_0c58a0: movb RL4,#0x4
0c58a2  mov r5,[r0]
0c58a4  movb [r5+#0xe7],RL4
0c58a8  movb RL4,#0x10
0c58ac  mov r5,[r0]
0c58ae  movb [r5+#0xe6],RL4
0c58b2  LAB_0c58b2: mov r4,[r0]
0c58b4  mov r12,[r4+#0x90]
0c58b8  mov r13,[r4+#0x92]
0c58bc  calls 0x09909e
0c58c0  mov r12,r4
0c58c2  movbz r13,0x19e6
0c58c6  calls 0x098e08
0c58ca  mov r6,r4
0c58cc  mov r12,r6
0c58ce  mov r13,0x1980
0c58d2  mov r14,#0x3333
0c58d6  calls 0x098924
0c58da  mov r5,[r0]
0c58dc  add r5,#0xf2
0c58e0  mov [r5],r4
0c58e2  mov r12,r6
0c58e4  mov r4,[r0]
0c58e6  movb RL5,[r4+#0xe7]
0c58ea  movbz r13,RL5
0c58ec  shl r13,#0x6
0c58ee  calls 0x098df0
0c58f2  mov r12,r4
0c58f4  mov r13,0x1982
0c58f8  mov r14,#0x3333
0c58fc  calls 0x098924
0c5900  mov r5,[r0]
0c5902  add r5,#0xf4
0c5906  mov [r5],r4
0c5908  mov r4,[r0]
0c590a  mov r12,[r4+#0x98]
0c590e  movbz r13,0x19cf
0c5912  calls 0x098e22
0c5916  mov r7,r4
0c5918  mov r4,[r0]
0c591a  mov r5,[r4+#0xf4]
0c591e  cmp r7,r5
0c5920  jmpr cc_SLE,0x0c5926
0c5922  mov [r4+#0xf4],r7
0c5926  LAB_0c5926: jb 0xfdb0.0x9,0x0c5970
0c592a  mov r4,[r0]
0c592c  mov r5,[r4+#0x96]
0c5930  mov r2,[r4+#0xf4]
0c5934  cmp r5,r2
0c5936  jmpr cc_SLT,0x0c5970
0c5938  bset 0xfdb0.0x9
0c593a  mov r12,[r4+#0x92]
0c593e  mov r13,0x21bc
0c5942  calls 0x09854e
0c5946  mov r5,[r0]
0c5948  mov r2,[r5+#0x84]
0c594c  shl r2,#0x6
0c594e  cmp r2,r4
0c5950  jmpr cc_UGT,0x0c596e
0c5952  mov r12,[r5+#0x92]
0c5956  mov r13,0x21b8
0c595a  calls 0x09909e
0c595e  mov r5,[r0]
0c5960  mov r2,[r5+#0x84]
0c5964  shl r2,#0x6
0c5966  cmp r2,r4
0c5968  jmpr cc_C,0x0c596e
0c596a  bset 0xfdb0.0x8
0c596c  jmpr cc_UC,0x0c5970
0c596e  LAB_0c596e: bclr 0xfdb0.0x8
0c5970  LAB_0c5970: jb 0xfdb0.0x8,0x0c5978
0c5974  jmpa cc_UC,0x0c5c8c
0c5978  LAB_0c5978: mov r1,[r0]
0c597a  add r1,#0x96
0c597e  mov r4,[r1]
0c5980  mov r5,[r0]
0c5982  mov r2,[r5+#0xf4]
0c5986  cmp r4,r2
0c5988  jmpa cc_SLT,0x0c5c8c
0c598c  mov r4,[r1]
0c598e  mov r2,[r5+#0xf2]
0c5992  cmp r4,r2
0c5994  jmpa cc_SGT,0x0c5c8c
0c5998  mov r12,0x197e
0c599c  movb RL4,[r5+#0xe6]
0c59a0  movbz r13,RL4
0c59a2  shl r13,#0x4
0c59a4  calls 0x098df0
0c59a8  mov r5,[r0]
0c59aa  mov r2,[r5+#0x9a]
0c59ae  cmp r2,r4
0c59b0  jmpa cc_UGT,0x0c5c8c
0c59b4  bset 0xfdb0.0x6
0c59b6  mov r4,#0x1
0c59b8  mov [r5+#0xe4],r4
0c59bc  jmpa cc_UC,0x0c5c8c
0c59c0  LAB_0c59c0: mov r4,[r0]
0c59c2  mov r5,[r4+#0x84]
0c59c6  mov r2,[r4+#0x8e]
0c59ca  cmp r5,r2
0c59cc  jmpa cc_ULE,0x0c5c8c
0c59d0  bclr 0xfdb0.0x9
0c59d2  bclr 0xfdb0.0x8
0c59d4  mov r5,[r4+#0x126]
0c59d8  cmp r5,#0x0
0c59da  jmpa cc_NE,0x0c5c8c
0c59de  bclr 0xfdb0.0x7
0c59e0  jmpa cc_UC,0x0c5c8c
0c59e4  LAB_0c59e4: mov r4,[r0]
0c59e6  mov r5,[r4+#0x126]
0c59ea  cmp r5,#0x0
0c59ec  jmpa cc_NE,0x0c5c8c
0c59f0  bset 0xfdb0.0x6
0c59f2  bclr 0xfdb0.0x7
0c59f4  mov r5,#0x1
0c59f6  mov [r4+#0xe4],r5
0c59fa  jmpa cc_UC,0x0c5c8c
0c59fe  LAB_0c59fe: mov r4,0x1e16
0c5a02  mov r5,[r0]
0c5a04  mov [r5+#0x126],r4
0c5a08  bclr 0xfdb0.0x6
0c5a0a  bset 0xfdb0.0x7
0c5a0c  jb 0xfd4a.0x3,0x0c5a20
0c5a10  movb RL4,0x1e19
0c5a14  movb 0xf55d,RL4
0c5a18  movb RL5,0x1e13
0c5a1c  movb 0xf55e,RL5
0c5a20  LAB_0c5a20: movb RL4,0x1e19
0c5a24  cmpb RL4,#0x0
0c5a26  jmpr cc_ULE,0x0c5a3c
0c5a28  bset 0xfda4.0x4
0c5a2a  movb 0xf55b,0xff1c
0c5a2e  bset 0xfdb0.0xa
0c5a30  mov r4,#0x2
0c5a32  mov r5,[r0]
0c5a34  mov [r5+#0xe4],r4
0c5a38  jmpa cc_UC,0x0c5c8c
0c5a3c  LAB_0c5a3c: mov r4,#0x0
0c5a3e  mov r5,[r0]
0c5a40  mov [r5+#0xe4],r4
0c5a44  jmpa cc_UC,0x0c5c8c
0c5a48  LAB_0c5a48: jnb 0xfda4.0x4,0x0c5a50
0c5a4c  jmpa cc_UC,0x0c5c8c
0c5a50  LAB_0c5a50: bclr 0xfdb0.0xa
0c5a52  jb 0xfd4a.0x3,0x0c5a5e
0c5a56  mov r8,0xf90e
0c5a5a  mov r9,0xf90c
0c5a5e  LAB_0c5a5e: cmp r8,r9
0c5a60  jmpr cc_ULE,0x0c5a98
0c5a62  mov r6,r8
0c5a64  sub r6,r9
0c5a66  mov r12,r6
0c5a68  mov r13,#0x7b9
0c5a6c  mov r14,#0xe
0c5a6e  calls 0x098cda
0c5a72  mov r13,r4
0c5a74  mov r12,r8
0c5a76  calls 0x09854e
0c5a7a  mov r13,r4
0c5a7c  mov r12,#0x3db
0c5a80  calls 0x09909e
0c5a84  mov r14,r4
0c5a86  mov r12,#0x15e0
0c5a8a  mov r13,r6
0c5a8c  calls 0x098794
0c5a90  mov r5,[r0]
0c5a92  mov [r5+#0xec],r4
0c5a96  jmpr cc_UC,0x0c5aa0
0c5a98  LAB_0c5a98: mov r4,#0x0
0c5a9a  mov r5,[r0]
0c5a9c  mov [r5+#0xec],r4
0c5aa0  LAB_0c5aa0: movb RL4,0x2276
0c5aa4  cmpb RL4,#0x0
0c5aa6  jmpa cc_NE,0x0c5c26
0c5aaa  mov r12,#0x7390
0c5aae  mov r4,[r0]
0c5ab0  add r4,#0xec
0c5ab4  mov r13,[r4]
0c5ab6  calls 0x097dbc
0c5aba  mov r5,[r0]
0c5abc  add r5,#0xf6
0c5ac0  mov [r5],r4
0c5ac2  mov r4,[r0]
0c5ac4  mov r12,[r4+#0xec]
0c5ac8  movb RL4,#0xff
0c5acc  subb RL4,0x19d1
0c5ad0  movbz r13,RL4
0c5ad2  calls 0x098bee
0c5ad6  mov r6,r4
0c5ad8  mov r12,#0x7390
0c5adc  mov r13,r6
0c5ade  calls 0x097dbc
0c5ae2  mov r5,[r0]
0c5ae4  add r5,#0xf8
0c5ae8  mov [r5],r4
0c5aea  mov r4,[r0]
0c5aec  mov r12,[r4+#0xec]
0c5af0  movbz r5,0x19d3
0c5af4  add r5,#0xff
0c5af8  mov r2,#0x2
0c5afa  mov 0xfe0e,r5
0c5afe  div r2
0c5b00  mov r5,0xfe0e
0c5b04  movbz r13,RL5
0c5b06  calls 0x098e08
0c5b0a  mov r6,r4
0c5b0c  mov r12,#0x7390
0c5b10  mov r13,r6
0c5b12  calls 0x097dbc
0c5b16  mov r5,[r0]
0c5b18  add r5,#0xfa
0c5b1c  mov [r5],r4
0c5b1e  mov r4,[r0]
0c5b20  mov r5,[r4+#0xec]
0c5b24  mov r2,r4
0c5b26  add r2,#0xee
0c5b2a  cmp r5,[r2]
0c5b2c  jmpr cc_C,0x0c5b38
0c5b2e  movb RL4,0x18ee
0c5b32  movb [r0+#0x2],RL4
0c5b36  jmpr cc_UC,0x0c5b40
0c5b38  LAB_0c5b38: movb RL4,0x18f0
0c5b3c  movb [r0+#0x2],RL4
0c5b40  LAB_0c5b40: mov r4,[r0]
0c5b42  mov r12,[r4+#0xf0]
0c5b46  movb RL4,[r0+#0x2]
0c5b4a  movbz r13,RL4
0c5b4c  calls 0x098bee
0c5b50  mov r6,r4
0c5b52  mov r4,[r0]
0c5b54  add r4,#0xfc
0c5b58  mov r5,[r0]
0c5b5a  add r5,#0xfe
0c5b5e  mov [r5],[r4]
0c5b60  mov r4,[r0]
0c5b62  add r4,#0x100
0c5b66  mov r5,[r0]
0c5b68  add r5,#0x102
0c5b6c  mov [r5],[r4]
0c5b6e  cmp r6,#0x63
0c5b72  jmpr cc_ULE,0x0c5b8a
0c5b74  mov r4,[r0]
0c5b76  mov r5,[r4+#0xf8]
0c5b7a  mov [r4+#0xfc],r5
0c5b7e  mov r4,[r0]
0c5b80  mov r5,[r4+#0xfa]
0c5b84  mov [r4+#0x100],r5
0c5b88  jmpr cc_UC,0x0c5bce
0c5b8a  LAB_0c5b8a: mov r4,r6
0c5b8c  shl r4,#0x8
0c5b8e  mov r5,#0x64
0c5b92  mov 0xfe0e,r4
0c5b96  divu r5
0c5b98  mov r4,0xfe0e
0c5b9c  mov r6,r4
0c5b9e  mov r2,[r0]
0c5ba0  mov r12,[r2+#0xfc]
0c5ba4  mov r13,[r2+#0xf8]
0c5ba8  mov r14,r6
0c5baa  shl r14,#0x8
0c5bac  calls 0x0985e2
0c5bb0  mov r5,[r0]
0c5bb2  mov [r5+#0xfc],r4
0c5bb6  mov r4,[r0]
0c5bb8  mov r12,[r4+#0x100]
0c5bbc  mov r13,[r4+#0xfa]
0c5bc0  mov r14,r6
0c5bc2  shl r14,#0x8
0c5bc4  calls 0x0985e2
0c5bc8  mov r5,[r0]
0c5bca  mov [r5+#0x100],r4
0c5bce  LAB_0c5bce: mov r4,[r0]
0c5bd0  mov r5,[r4+#0xf6]
0c5bd4  mov r2,[r4+#0xfc]
0c5bd8  cmp r5,r2
0c5bda  jmpr cc_SGT,0x0c5c06
0c5bdc  mov r5,[r4+#0xf6]
0c5be0  mov r2,[r4+#0x100]
0c5be4  cmp r5,r2
0c5be6  jmpr cc_SLT,0x0c5c06
0c5be8  mov r5,[r4+#0xec]
0c5bec  mov [r4+#0xea],r5
0c5bf0  mov r4,[r0]
0c5bf2  add r4,#0xe8
0c5bf6  mov r5,[r4]
0c5bf8  add r5,#0x1
0c5bfa  mov [r4],r5
0c5bfc  mov r4,#0x0
0c5bfe  mov r5,[r0]
0c5c00  mov [r5+#0xf0],r4
0c5c04  jmpr cc_UC,0x0c5c1a
0c5c06  LAB_0c5c06: mov r4,[r0]
0c5c08  mov r5,[r4+#0xfe]
0c5c0c  mov [r4+#0xfc],r5
0c5c10  mov r4,[r0]
0c5c12  mov r5,[r4+#0x102]
0c5c16  mov [r4+#0x100],r5
0c5c1a  LAB_0c5c1a: mov r4,[r0]
0c5c1c  mov r5,[r4+#0xec]
0c5c20  mov [r4+#0xee],r5
0c5c24  jmpr cc_UC,0x0c5c3c
0c5c26  LAB_0c5c26: mov r4,[r0]
0c5c28  mov r5,[r4+#0xec]
0c5c2c  mov [r4+#0xea],r5
0c5c30  mov r4,[r0]
0c5c32  add r4,#0xe8
0c5c36  mov r5,[r4]
0c5c38  add r5,#0x1
0c5c3a  mov [r4],r5
0c5c3c  LAB_0c5c3c: mov r4,#0x0
0c5c3e  mov r5,[r0]
0c5c40  mov [r5+#0xe4],r4
0c5c44  jmpr cc_UC,0x0c5c8c
0c5c46  LAB_0c5c46: bset 0xfdb0.0x7
0c5c48  bclr 0xfdb0.0x9
0c5c4a  bclr 0xfdb0.0x8
0c5c4c  bclr 0xfdb0.0xa
0c5c4e  bclr 0xfdb0.0x6
0c5c50  mov r4,#0x0
0c5c52  mov r5,[r0]
0c5c54  mov [r5+#0xe4],r4
0c5c58  jmpr cc_UC,0x0c5c8c
0c5c5a  LAB_0c5c5a: mov r4,0x1e16
0c5c5e  mov r5,[r0]
0c5c60  mov [r5+#0x126],r4
0c5c64  mov r4,#0xffff
0c5c68  mov r5,[r0]
0c5c6a  mov [r5+#0xf0],r4
0c5c6e  bclr 0xfdb0.0x7
0c5c70  bclr 0xfdb0.0x9
0c5c72  bclr 0xfdb0.0x8
0c5c74  bclr 0xfdb0.0xa
0c5c76  bclr 0xfdb0.0x6
0c5c78  jb 0xfd4a.0x3,0x0c5c84
0c5c7c  movb 0xf55d,0xff1c
0c5c80  movb 0xf55e,0xff1c
0c5c84  LAB_0c5c84: mov r4,#0x0
0c5c86  mov r5,[r0]
0c5c88  mov [r5+#0xe4],r4
0c5c8c  LAB_0c5c8c: add r0,#0x4
0c5c8e  mov r6,[r0+]
0c5c90  mov r7,[r0+]
0c5c92  mov r8,[r0+]
0c5c94  mov r9,[r0+]
0c5c96  rets
*/
