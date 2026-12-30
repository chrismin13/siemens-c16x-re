// lam_o2_dn_diag_task @ 0c5d5c  (1324 bytes)

/* 10 ms (0c49ce, 1324B): downstream O2 sensor response / aging diagnostic state machine
   ([0xCE28+0x104]), evaluates downstream slope & envelope ([+0xB8..0xCC]) vs curves 0xFA46E/0xFA476
    */

void lam_o2_dn_diag_task(void)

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
  if ((((((uVar6 & 0x100) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x8000) != 0)) &&
       (uVar6 = v_lam_flags_a, (uVar6 & 0x200) == 0)) &&
      (((uVar6 = v_lam_o2_flags, (uVar6 & 4) != 0 && (uVar6 = v_air_maf_pi_ref, uVar6 < DAT_0f1b96))
       && ((*(ushort *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000) < *(ushort *)(sVar1 + 0xc2) &&
           (*(short *)((uint3)(sVar1 + 0x12aU & 0x3fff) + 0xf0000) == 4)))))) &&
     ((uVar6 = DAT_00d262, DAT_0f1fca < uVar6 ||
      ((uVar6 = v_lam_flags_a, (uVar6 & 8) == 0 &&
       (uVar6 = v_ign_coil_fault_flags, (uVar6 & 0x200) == 0)))))) {
    if (*(short *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) != 0) {
      *(short *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) + -1;
    }
    if (*(short *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000) != -1) {
      *(short *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000) + 1;
    }
    sVar5 = *(short *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000);
    if (sVar5 == 0) {
      uVar6 = v_lam_o2_flags;
      if ((uVar6 & 2) == 0) {
        if (*(ushort *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) <
            *(ushort *)((uint3)(sVar1 + 0xbeU & 0x3fff) + 0xf0000)) {
          *(undefined1 *)((uint3)(sVar1 + 0x108U & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(sVar1 + 0x88U & 0x3fff) + 0xf0000);
          uVar6 = v_lam_o2_flags;
          if ((uVar6 & 0x1000) == 0) {
            if (*(ushort *)((uint3)(sVar1 + 0x8aU & 0x3fff) + 0xf0000) < DAT_0f1920) {
              *(undefined1 *)((uint3)(sVar1 + 0x107U & 0x3fff) + 0xf0000) = 4;
              *(undefined1 *)((uint3)(sVar1 + 0x106U & 0x3fff) + 0xf0000) = 0x10;
            }
            else {
              lib_axis_set_a_u8(0x1536,0x3d,
                                *(undefined1 *)((uint3)(sVar1 + 0x108U & 0x3fff) + 0xf0000));
              uVar2 = lib_split1d_u8(0x476,0x3e);
              *(undefined1 *)((uint3)(sVar1 + 0x107U & 0x3fff) + 0xf0000) = uVar2;
              uVar2 = lib_split1d_u8(0x46e,0x3e);
              *(undefined1 *)((uint3)(sVar1 + 0x106U & 0x3fff) + 0xf0000) = uVar2;
            }
            uVar3 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc2U & 0x3fff) + 0xf0000),
                                    *(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000));
            uVar3 = lib_mul_u16_u8_shr7_sat(uVar3,DAT_0f19e5);
            uVar4 = lib_muldiv_u16_s16_u16_rnd_sat(uVar3,DAT_0f197a,0x3333);
            *(undefined2 *)((uint3)(sVar1 + 0x114U & 0x3fff) + 0xf0000) = uVar4;
            uVar3 = lib_mul_u16_shr8_sat
                              (uVar3,(ushort)*(byte *)((uint3)(sVar1 + 0x107U & 0x3fff) + 0xf0000)
                                     << 6);
            uVar3 = lib_muldiv_u16_s16_u16_rnd_sat(uVar3,DAT_0f197c,0x3333);
            *(undefined2 *)((uint3)(sVar1 + 0x116U & 0x3fff) + 0xf0000) = uVar3;
            sVar5 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0xcaU & 0x3fff) + 0xf0000),
                                        DAT_0f19ce);
            if (*(short *)((uint3)(sVar1 + 0x116U & 0x3fff) + 0xf0000) < sVar5) {
              *(short *)((uint3)(sVar1 + 0x116U & 0x3fff) + 0xf0000) = sVar5;
            }
            uVar6 = v_lam_o2_flags;
            if (((uVar6 & 0x4000) == 0) &&
               (*(short *)((uint3)(sVar1 + 0x116U & 0x3fff) + 0xf0000) <=
                *(short *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000))) {
              uVar6 = v_lam_o2_flags;
              v_lam_o2_flags = uVar6 | 0x4000;
              uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000),
                                      DAT_0f21ba);
              if ((uVar6 < (ushort)(*(short *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) * 0x40))
                 || (uVar6 = lib_sub_sat_u16(*(undefined2 *)
                                              ((uint3)(sVar1 + 0xc4U & 0x3fff) + 0xf0000),DAT_0f21b6
                                            ),
                    (ushort)(*(short *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000) * 0x40) < uVar6))
              {
                uVar6 = v_lam_o2_flags;
                v_lam_o2_flags = uVar6 & 0xdfff;
              }
              else {
                uVar6 = v_lam_o2_flags;
                v_lam_o2_flags = uVar6 | 0x2000;
              }
            }
            uVar6 = v_lam_o2_flags;
            if (((((uVar6 & 0x2000) != 0) &&
                 (*(short *)((uint3)(sVar1 + 0x116U & 0x3fff) + 0xf0000) <=
                  *(short *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000))) &&
                (*(short *)((uint3)(sVar1 + 200U & 0x3fff) + 0xf0000) <=
                 *(short *)((uint3)(sVar1 + 0x114U & 0x3fff) + 0xf0000))) &&
               (uVar6 = lib_mul_u16_shr8_sat
                                  (DAT_0f1978,
                                   (ushort)*(byte *)((uint3)(sVar1 + 0x106U & 0x3fff) + 0xf0000) <<
                                   4),
               *(ushort *)((uint3)(sVar1 + 0xccU & 0x3fff) + 0xf0000) <= uVar6)) {
              uVar6 = v_lam_o2_flags;
              v_lam_o2_flags = uVar6 | 0x800;
              *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 1;
            }
          }
        }
        else if (*(ushort *)((uint3)(sVar1 + 0xc0U & 0x3fff) + 0xf0000) <
                 *(ushort *)((uint3)(sVar1 + 0xb8U & 0x3fff) + 0xf0000)) {
          uVar6 = v_lam_o2_flags;
          v_lam_o2_flags = uVar6 & 0xbfff;
          uVar6 = v_lam_o2_flags;
          v_lam_o2_flags = uVar6 & 0xdfff;
          if (*(short *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) == 0) {
            uVar6 = v_lam_o2_flags;
            v_lam_o2_flags = uVar6 & 0xefff;
          }
        }
      }
      else if (*(short *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) == 0) {
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 | 0x800;
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 & 0xefff;
        *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 1;
      }
    }
    else if (sVar5 == 1) {
      *(undefined2 *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) = DAT_0f1e14;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xf7ff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 | 0x1000;
      uVar6 = v_lam_flags_a;
      if ((uVar6 & 8) == 0) {
        DAT_00f561 = DAT_0f1e18;
        DAT_00f562 = DAT_0f1e12;
      }
      if (DAT_0f1e18 == '\0') {
        *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 0;
      }
      else {
        uVar6 = DAT_00fda4;
        DAT_00fda4 = uVar6 | 0x20;
        DAT_00f55f = 0;
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 | 0x8000;
        *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 2;
      }
    }
    else if (sVar5 == 2) {
      uVar6 = DAT_00fda4;
      if ((uVar6 & 0x20) == 0) {
        uVar6 = v_lam_o2_flags;
        v_lam_o2_flags = uVar6 & 0x7fff;
        uVar6 = v_lam_flags_a;
        if ((uVar6 & 8) == 0) {
          unaff_r8 = DAT_00f912;
          unaff_r9 = DAT_00f910;
        }
        if (unaff_r8 < unaff_r9) {
          *(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar3 = lib_mul_u16_shrn_sat(unaff_r8 - unaff_r9,0x7b9,0xe);
          uVar3 = lib_add_sat_u16(unaff_r8,uVar3);
          uVar3 = lib_sub_sat_u16(0x3db,uVar3);
          uVar3 = lib_muldiv_u16_rnd_sat(0x15e0,unaff_r8 - unaff_r9,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000) = uVar3;
        }
        if (DAT_0f2275 == '\0') {
          uVar3 = lib_map1d_u16_x16(0x7398,*(undefined2 *)
                                            ((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar1 + 0x118U & 0x3fff) + 0xf0000) = uVar3;
          uVar3 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000),
                                      -1 - DAT_0f19d0);
          uVar3 = lib_map1d_u16_x16(0x7398,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0x11aU & 0x3fff) + 0xf0000) = uVar3;
          uVar3 = lib_mul_u16_u8_shr7_sat
                            (*(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000),
                             (DAT_0f19d2 + 0xff) / 2);
          uVar3 = lib_map1d_u16_x16(0x7398,uVar3);
          *(undefined2 *)((uint3)(sVar1 + 0x11cU & 0x3fff) + 0xf0000) = uVar3;
          if (*(ushort *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000) < *(ushort *)(sVar1 + 0x110))
          {
            local_a = DAT_0f18ef;
          }
          else {
            local_a = DAT_0f18ed;
          }
          uVar6 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000),
                                      local_a);
          *(undefined2 *)((uint3)(sVar1 + 0x120U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000);
          *(undefined2 *)((uint3)(sVar1 + 0x124U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000);
          if (uVar6 < 100) {
            uVar6 = (uVar6 << 8) / 100;
            uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000),
                                 *(undefined2 *)((uint3)(sVar1 + 0x11aU & 0x3fff) + 0xf0000),
                                 uVar6 << 8);
            *(undefined2 *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000) = uVar3;
            uVar3 = lib_lerp_s16(*(undefined2 *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000),
                                 *(undefined2 *)((uint3)(sVar1 + 0x11cU & 0x3fff) + 0xf0000),
                                 uVar6 << 8);
            *(undefined2 *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000) = uVar3;
          }
          else {
            *(undefined2 *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x11aU & 0x3fff) + 0xf0000);
            *(undefined2 *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x11cU & 0x3fff) + 0xf0000);
          }
          if ((*(short *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000) <
               *(short *)((uint3)(sVar1 + 0x118U & 0x3fff) + 0xf0000)) ||
             (*(short *)((uint3)(sVar1 + 0x118U & 0x3fff) + 0xf0000) <
              *(short *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000))) {
            *(undefined2 *)((uint3)(sVar1 + 0x11eU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x120U & 0x3fff) + 0xf0000);
            *(undefined2 *)((uint3)(sVar1 + 0x122U & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x124U & 0x3fff) + 0xf0000);
          }
          else {
            *(undefined2 *)((uint3)(sVar1 + 0x10cU & 0x3fff) + 0xf0000) =
                 *(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000);
            *(short *)((uint3)(sVar1 + 0x10aU & 0x3fff) + 0xf0000) =
                 *(short *)((uint3)(sVar1 + 0x10aU & 0x3fff) + 0xf0000) + 1;
            *(undefined2 *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000) = 0;
          }
          *(undefined2 *)((uint3)(sVar1 + 0x110U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000);
        }
        else {
          *(undefined2 *)((uint3)(sVar1 + 0x10cU & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(sVar1 + 0x10eU & 0x3fff) + 0xf0000);
          *(short *)((uint3)(sVar1 + 0x10aU & 0x3fff) + 0xf0000) =
               *(short *)((uint3)(sVar1 + 0x10aU & 0x3fff) + 0xf0000) + 1;
        }
        *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 0;
      }
    }
    else {
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 | 0x1000;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xbfff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xdfff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0x7fff;
      uVar6 = v_lam_o2_flags;
      v_lam_o2_flags = uVar6 & 0xf7ff;
      *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 0;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar1 + 0x128U & 0x3fff) + 0xf0000) = DAT_0f1e14;
    *(undefined2 *)((uint3)(sVar1 + 0x112U & 0x3fff) + 0xf0000) = 0xffff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xefff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xbfff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xdfff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0x7fff;
    uVar6 = v_lam_o2_flags;
    v_lam_o2_flags = uVar6 & 0xf7ff;
    uVar6 = v_lam_flags_a;
    if ((uVar6 & 8) == 0) {
      DAT_00f561 = '\0';
      DAT_00f562 = 0;
    }
    *(undefined2 *)((uint3)(sVar1 + 0x104U & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c5d5c  mov [-r0],r9
0c5d5e  mov [-r0],r8
0c5d60  mov [-r0],r7
0c5d62  mov [-r0],r6
0c5d64  sub r0,#0x4
0c5d66  mov r4,0xd008
0c5d6a  mov [r0],r4
0c5d6c  jnb 0xfd30.0x8,0x0c5d74
0c5d70  jmpa cc_UC,0x0c624a
0c5d74  LAB_0c5d74: jb 0xfd30.0xf,0x0c5d7c
0c5d78  jmpa cc_UC,0x0c624a
0c5d7c  LAB_0c5d7c: jnb 0xfd4a.0x9,0x0c5d84
0c5d80  jmpa cc_UC,0x0c624a
0c5d84  LAB_0c5d84: jb 0xfdb0.0x2,0x0c5d8c
0c5d88  jmpa cc_UC,0x0c624a
0c5d8c  LAB_0c5d8c: mov r5,0xd0da
0c5d90  cmp r5,0x1b96
0c5d94  jmpa cc_NC,0x0c624a
0c5d98  add r4,#0xc4
0c5d9c  mov r2,[r4]
0c5d9e  mov r3,[r0]
0c5da0  add r3,#0xc2
0c5da4  cmp r2,[r3]
0c5da6  jmpa cc_NC,0x0c624a
0c5daa  mov r4,[r0]
0c5dac  mov r2,[r4+#0x12a]
0c5db0  cmp r2,#0x4
0c5db2  jmpa cc_NE,0x0c624a
0c5db6  mov r2,0xd262
0c5dba  cmp r2,0x1fca
0c5dbe  jmpr cc_UGT,0x0c5dd0
0c5dc0  jnb 0xfd4a.0x3,0x0c5dc8
0c5dc4  jmpa cc_UC,0x0c624a
0c5dc8  LAB_0c5dc8: jnb 0xfdf6.0x9,0x0c5dd0
0c5dcc  jmpa cc_UC,0x0c624a
0c5dd0  LAB_0c5dd0: mov r4,[r0]
0c5dd2  add r4,#0x128
0c5dd6  mov r5,[r4]
0c5dd8  cmp r5,#0x0
0c5dda  jmpr cc_EQ,0x0c5de8
0c5ddc  mov r4,[r0]
0c5dde  add r4,#0x128
0c5de2  mov r5,[r4]
0c5de4  sub r5,#0x1
0c5de6  mov [r4],r5
0c5de8  LAB_0c5de8: mov r4,[r0]
0c5dea  add r4,#0x112
0c5dee  mov r5,[r4]
0c5df0  cmp r5,#0xffff
0c5df4  jmpr cc_NC,0x0c5e02
0c5df6  mov r4,[r0]
0c5df8  add r4,#0x112
0c5dfc  mov r5,[r4]
0c5dfe  add r5,#0x1
0c5e00  mov [r4],r5
0c5e02  LAB_0c5e02: mov r4,[r0]
0c5e04  add r4,#0x104
0c5e08  mov r5,[r4]
0c5e0a  cmp r5,#0x0
0c5e0c  jmpr cc_EQ,0x0c5e1e
0c5e0e  cmp r5,#0x1
0c5e10  jmpa cc_EQ,0x0c5fee
0c5e14  cmp r5,#0x2
0c5e16  jmpa cc_EQ,0x0c6038
0c5e1a  jmpa cc_UC,0x0c6236
0c5e1e  LAB_0c5e1e: jnb 0xfdb0.0x1,0x0c5e26
0c5e22  jmpa cc_UC,0x0c5fd4
0c5e26  LAB_0c5e26: mov r4,[r0]
0c5e28  add r4,#0xb8
0c5e2c  mov r5,[r4]
0c5e2e  mov r4,[r0]
0c5e30  mov r2,[r4+#0xbe]
0c5e34  cmp r5,r2
0c5e36  jmpa cc_NC,0x0c5fb0
0c5e3a  movb RL5,[r4+#0x88]
0c5e3e  add r4,#0x108
0c5e42  movb [r4],RL5
0c5e44  jnb 0xfdb0.0xc,0x0c5e4c
0c5e48  jmpa cc_UC,0x0c627c
0c5e4c  LAB_0c5e4c: mov r4,[r0]
0c5e4e  mov r5,[r4+#0x8a]
0c5e52  cmp r5,0x1920
0c5e56  jmpr cc_C,0x0c5e90
0c5e58  mov r12,#0x1536
0c5e5c  mov r13,#0x3d
0c5e60  movb RL5,[r4+#0x108]
0c5e64  movbz r14,RL5
0c5e66  calls 0x0973ea
0c5e6a  mov r12,#0x476
0c5e6e  mov r13,#0x3e
0c5e72  calls 0x0975ec
0c5e76  mov r5,[r0]
0c5e78  movb [r5+#0x107],RL4
0c5e7c  mov r12,#0x46e
0c5e80  mov r13,#0x3e
0c5e84  calls 0x0975ec
0c5e88  mov r5,[r0]
0c5e8a  movb [r5+#0x106],RL4
0c5e8e  jmpr cc_UC,0x0c5ea2
0c5e90  LAB_0c5e90: movb RL4,#0x4
0c5e92  mov r5,[r0]
0c5e94  movb [r5+#0x107],RL4
0c5e98  movb RL4,#0x10
0c5e9c  mov r5,[r0]
0c5e9e  movb [r5+#0x106],RL4
0c5ea2  LAB_0c5ea2: mov r4,[r0]
0c5ea4  mov r12,[r4+#0xc2]
0c5ea8  mov r13,[r4+#0xc4]
0c5eac  calls 0x09909e
0c5eb0  mov r12,r4
0c5eb2  movbz r13,0x19e5
0c5eb6  calls 0x098e08
0c5eba  mov r6,r4
0c5ebc  mov r12,r6
0c5ebe  mov r13,0x197a
0c5ec2  mov r14,#0x3333
0c5ec6  calls 0x098924
0c5eca  mov r5,[r0]
0c5ecc  add r5,#0x114
0c5ed0  mov [r5],r4
0c5ed2  mov r12,r6
0c5ed4  mov r4,[r0]
0c5ed6  movb RL5,[r4+#0x107]
0c5eda  movbz r13,RL5
0c5edc  shl r13,#0x6
0c5ede  calls 0x098df0
0c5ee2  mov r12,r4
0c5ee4  mov r13,0x197c
0c5ee8  mov r14,#0x3333
0c5eec  calls 0x098924
0c5ef0  mov r5,[r0]
0c5ef2  add r5,#0x116
0c5ef6  mov [r5],r4
0c5ef8  mov r4,[r0]
0c5efa  mov r12,[r4+#0xca]
0c5efe  movbz r13,0x19ce
0c5f02  calls 0x098e22
0c5f06  mov r7,r4
0c5f08  mov r4,[r0]
0c5f0a  mov r5,[r4+#0x116]
0c5f0e  cmp r7,r5
0c5f10  jmpr cc_SLE,0x0c5f16
0c5f12  mov [r4+#0x116],r7
0c5f16  LAB_0c5f16: jb 0xfdb0.0xe,0x0c5f60
0c5f1a  mov r4,[r0]
0c5f1c  mov r5,[r4+#0xc8]
0c5f20  mov r2,[r4+#0x116]
0c5f24  cmp r5,r2
0c5f26  jmpr cc_SLT,0x0c5f60
0c5f28  bset 0xfdb0.0xe
0c5f2a  mov r12,[r4+#0xc4]
0c5f2e  mov r13,0x21ba
0c5f32  calls 0x09854e
0c5f36  mov r5,[r0]
0c5f38  mov r2,[r5+#0xb8]
0c5f3c  shl r2,#0x6
0c5f3e  cmp r2,r4
0c5f40  jmpr cc_UGT,0x0c5f5e
0c5f42  mov r12,[r5+#0xc4]
0c5f46  mov r13,0x21b6
0c5f4a  calls 0x09909e
0c5f4e  mov r5,[r0]
0c5f50  mov r2,[r5+#0xb8]
0c5f54  shl r2,#0x6
0c5f56  cmp r2,r4
0c5f58  jmpr cc_C,0x0c5f5e
0c5f5a  bset 0xfdb0.0xd
0c5f5c  jmpr cc_UC,0x0c5f60
0c5f5e  LAB_0c5f5e: bclr 0xfdb0.0xd
0c5f60  LAB_0c5f60: jb 0xfdb0.0xd,0x0c5f68
0c5f64  jmpa cc_UC,0x0c627c
0c5f68  LAB_0c5f68: mov r1,[r0]
0c5f6a  add r1,#0xc8
0c5f6e  mov r4,[r1]
0c5f70  mov r5,[r0]
0c5f72  mov r2,[r5+#0x116]
0c5f76  cmp r4,r2
0c5f78  jmpa cc_SLT,0x0c627c
0c5f7c  mov r4,[r1]
0c5f7e  mov r2,[r5+#0x114]
0c5f82  cmp r4,r2
0c5f84  jmpa cc_SGT,0x0c627c
0c5f88  mov r12,0x1978
0c5f8c  movb RL4,[r5+#0x106]
0c5f90  movbz r13,RL4
0c5f92  shl r13,#0x4
0c5f94  calls 0x098df0
0c5f98  mov r5,[r0]
0c5f9a  mov r2,[r5+#0xcc]
0c5f9e  cmp r2,r4
0c5fa0  jmpa cc_UGT,0x0c627c
0c5fa4  bset 0xfdb0.0xb
0c5fa6  mov r4,#0x1
0c5fa8  mov [r5+#0x104],r4
0c5fac  jmpa cc_UC,0x0c627c
0c5fb0  LAB_0c5fb0: mov r4,[r0]
0c5fb2  mov r5,[r4+#0xb8]
0c5fb6  mov r2,[r4+#0xc0]
0c5fba  cmp r5,r2
0c5fbc  jmpa cc_ULE,0x0c627c
0c5fc0  bclr 0xfdb0.0xe
0c5fc2  bclr 0xfdb0.0xd
0c5fc4  mov r5,[r4+#0x128]
0c5fc8  cmp r5,#0x0
0c5fca  jmpa cc_NE,0x0c627c
0c5fce  bclr 0xfdb0.0xc
0c5fd0  jmpa cc_UC,0x0c627c
0c5fd4  LAB_0c5fd4: mov r4,[r0]
0c5fd6  mov r5,[r4+#0x128]
0c5fda  cmp r5,#0x0
0c5fdc  jmpa cc_NE,0x0c627c
0c5fe0  bset 0xfdb0.0xb
0c5fe2  bclr 0xfdb0.0xc
0c5fe4  mov r5,#0x1
0c5fe6  mov [r4+#0x104],r5
0c5fea  jmpa cc_UC,0x0c627c
0c5fee  LAB_0c5fee: mov r4,0x1e14
0c5ff2  mov r5,[r0]
0c5ff4  mov [r5+#0x128],r4
0c5ff8  bclr 0xfdb0.0xb
0c5ffa  bset 0xfdb0.0xc
0c5ffc  jb 0xfd4a.0x3,0x0c6010
0c6000  movb RL4,0x1e18
0c6004  movb 0xf561,RL4
0c6008  movb RL5,0x1e12
0c600c  movb 0xf562,RL5
0c6010  LAB_0c6010: movb RL4,0x1e18
0c6014  cmpb RL4,#0x0
0c6016  jmpr cc_ULE,0x0c602c
0c6018  bset 0xfda4.0x5
0c601a  movb 0xf55f,0xff1c
0c601e  bset 0xfdb0.0xf
0c6020  mov r4,#0x2
0c6022  mov r5,[r0]
0c6024  mov [r5+#0x104],r4
0c6028  jmpa cc_UC,0x0c627c
0c602c  LAB_0c602c: mov r4,#0x0
0c602e  mov r5,[r0]
0c6030  mov [r5+#0x104],r4
0c6034  jmpa cc_UC,0x0c627c
0c6038  LAB_0c6038: jnb 0xfda4.0x5,0x0c6040
0c603c  jmpa cc_UC,0x0c627c
0c6040  LAB_0c6040: bclr 0xfdb0.0xf
0c6042  jb 0xfd4a.0x3,0x0c604e
0c6046  mov r8,0xf912
0c604a  mov r9,0xf910
0c604e  LAB_0c604e: cmp r8,r9
0c6050  jmpr cc_C,0x0c6088
0c6052  mov r6,r8
0c6054  sub r6,r9
0c6056  mov r12,r6
0c6058  mov r13,#0x7b9
0c605c  mov r14,#0xe
0c605e  calls 0x098cda
0c6062  mov r13,r4
0c6064  mov r12,r8
0c6066  calls 0x09854e
0c606a  mov r13,r4
0c606c  mov r12,#0x3db
0c6070  calls 0x09909e
0c6074  mov r14,r4
0c6076  mov r12,#0x15e0
0c607a  mov r13,r6
0c607c  calls 0x098794
0c6080  mov r5,[r0]
0c6082  mov [r5+#0x10e],r4
0c6086  jmpr cc_UC,0x0c6090
0c6088  LAB_0c6088: mov r4,#0x0
0c608a  mov r5,[r0]
0c608c  mov [r5+#0x10e],r4
0c6090  LAB_0c6090: movb RL4,0x2275
0c6094  cmpb RL4,#0x0
0c6096  jmpa cc_NE,0x0c6216
0c609a  mov r12,#0x7398
0c609e  mov r4,[r0]
0c60a0  add r4,#0x10e
0c60a4  mov r13,[r4]
0c60a6  calls 0x097dbc
0c60aa  mov r5,[r0]
0c60ac  add r5,#0x118
0c60b0  mov [r5],r4
0c60b2  mov r4,[r0]
0c60b4  mov r12,[r4+#0x10e]
0c60b8  movb RL4,#0xff
0c60bc  subb RL4,0x19d0
0c60c0  movbz r13,RL4
0c60c2  calls 0x098bee
0c60c6  mov r6,r4
0c60c8  mov r12,#0x7398
0c60cc  mov r13,r6
0c60ce  calls 0x097dbc
0c60d2  mov r5,[r0]
0c60d4  add r5,#0x11a
0c60d8  mov [r5],r4
0c60da  mov r4,[r0]
0c60dc  mov r12,[r4+#0x10e]
0c60e0  movbz r5,0x19d2
0c60e4  add r5,#0xff
0c60e8  mov r2,#0x2
0c60ea  mov 0xfe0e,r5
0c60ee  div r2
0c60f0  mov r5,0xfe0e
0c60f4  movbz r13,RL5
0c60f6  calls 0x098e08
0c60fa  mov r6,r4
0c60fc  mov r12,#0x7398
0c6100  mov r13,r6
0c6102  calls 0x097dbc
0c6106  mov r5,[r0]
0c6108  add r5,#0x11c
0c610c  mov [r5],r4
0c610e  mov r4,[r0]
0c6110  mov r5,[r4+#0x10e]
0c6114  mov r2,r4
0c6116  add r2,#0x110
0c611a  cmp r5,[r2]
0c611c  jmpr cc_C,0x0c6128
0c611e  movb RL4,0x18ed
0c6122  movb [r0+#0x2],RL4
0c6126  jmpr cc_UC,0x0c6130
0c6128  LAB_0c6128: movb RL4,0x18ef
0c612c  movb [r0+#0x2],RL4
0c6130  LAB_0c6130: mov r4,[r0]
0c6132  mov r12,[r4+#0x112]
0c6136  movb RL4,[r0+#0x2]
0c613a  movbz r13,RL4
0c613c  calls 0x098bee
0c6140  mov r6,r4
0c6142  mov r4,[r0]
0c6144  add r4,#0x11e
0c6148  mov r5,[r0]
0c614a  add r5,#0x120
0c614e  mov [r5],[r4]
0c6150  mov r4,[r0]
0c6152  add r4,#0x122
0c6156  mov r5,[r0]
0c6158  add r5,#0x124
0c615c  mov [r5],[r4]
0c615e  cmp r6,#0x63
0c6162  jmpr cc_ULE,0x0c617a
0c6164  mov r4,[r0]
0c6166  mov r5,[r4+#0x11a]
0c616a  mov [r4+#0x11e],r5
0c616e  mov r4,[r0]
0c6170  mov r5,[r4+#0x11c]
0c6174  mov [r4+#0x122],r5
0c6178  jmpr cc_UC,0x0c61be
0c617a  LAB_0c617a: mov r4,r6
0c617c  shl r4,#0x8
0c617e  mov r5,#0x64
0c6182  mov 0xfe0e,r4
0c6186  divu r5
0c6188  mov r4,0xfe0e
0c618c  mov r6,r4
0c618e  mov r2,[r0]
0c6190  mov r12,[r2+#0x11e]
0c6194  mov r13,[r2+#0x11a]
0c6198  mov r14,r6
0c619a  shl r14,#0x8
0c619c  calls 0x0985e2
0c61a0  mov r5,[r0]
0c61a2  mov [r5+#0x11e],r4
0c61a6  mov r4,[r0]
0c61a8  mov r12,[r4+#0x122]
0c61ac  mov r13,[r4+#0x11c]
0c61b0  mov r14,r6
0c61b2  shl r14,#0x8
0c61b4  calls 0x0985e2
0c61b8  mov r5,[r0]
0c61ba  mov [r5+#0x122],r4
0c61be  LAB_0c61be: mov r4,[r0]
0c61c0  mov r5,[r4+#0x118]
0c61c4  mov r2,[r4+#0x11e]
0c61c8  cmp r5,r2
0c61ca  jmpr cc_SGT,0x0c61f6
0c61cc  mov r5,[r4+#0x118]
0c61d0  mov r2,[r4+#0x122]
0c61d4  cmp r5,r2
0c61d6  jmpr cc_SLT,0x0c61f6
0c61d8  mov r5,[r4+#0x10e]
0c61dc  mov [r4+#0x10c],r5
0c61e0  mov r4,[r0]
0c61e2  add r4,#0x10a
0c61e6  mov r5,[r4]
0c61e8  add r5,#0x1
0c61ea  mov [r4],r5
0c61ec  mov r4,#0x0
0c61ee  mov r5,[r0]
0c61f0  mov [r5+#0x112],r4
0c61f4  jmpr cc_UC,0x0c620a
0c61f6  LAB_0c61f6: mov r4,[r0]
0c61f8  mov r5,[r4+#0x120]
0c61fc  mov [r4+#0x11e],r5
0c6200  mov r4,[r0]
0c6202  mov r5,[r4+#0x124]
0c6206  mov [r4+#0x122],r5
0c620a  LAB_0c620a: mov r4,[r0]
0c620c  mov r5,[r4+#0x10e]
0c6210  mov [r4+#0x110],r5
0c6214  jmpr cc_UC,0x0c622c
0c6216  LAB_0c6216: mov r4,[r0]
0c6218  mov r5,[r4+#0x10e]
0c621c  mov [r4+#0x10c],r5
0c6220  mov r4,[r0]
0c6222  add r4,#0x10a
0c6226  mov r5,[r4]
0c6228  add r5,#0x1
0c622a  mov [r4],r5
0c622c  LAB_0c622c: mov r4,#0x0
0c622e  mov r5,[r0]
0c6230  mov [r5+#0x104],r4
0c6234  jmpr cc_UC,0x0c627c
0c6236  LAB_0c6236: bset 0xfdb0.0xc
0c6238  bclr 0xfdb0.0xe
0c623a  bclr 0xfdb0.0xd
0c623c  bclr 0xfdb0.0xf
0c623e  bclr 0xfdb0.0xb
0c6240  mov r4,#0x0
0c6242  mov r5,[r0]
0c6244  mov [r5+#0x104],r4
0c6248  jmpr cc_UC,0x0c627c
0c624a  LAB_0c624a: mov r4,0x1e14
0c624e  mov r5,[r0]
0c6250  mov [r5+#0x128],r4
0c6254  mov r4,#0xffff
0c6258  mov r5,[r0]
0c625a  mov [r5+#0x112],r4
0c625e  bclr 0xfdb0.0xc
0c6260  bclr 0xfdb0.0xe
0c6262  bclr 0xfdb0.0xd
0c6264  bclr 0xfdb0.0xf
0c6266  bclr 0xfdb0.0xb
0c6268  jb 0xfd4a.0x3,0x0c6274
0c626c  movb 0xf561,0xff1c
0c6270  movb 0xf562,0xff1c
0c6274  LAB_0c6274: mov r4,#0x0
0c6276  mov r5,[r0]
0c6278  mov [r5+#0x104],r4
0c627c  LAB_0c627c: add r0,#0x4
0c627e  mov r6,[r0+]
0c6280  mov r7,[r0+]
0c6282  mov r8,[r0+]
0c6284  mov r9,[r0+]
0c6286  rets
*/
