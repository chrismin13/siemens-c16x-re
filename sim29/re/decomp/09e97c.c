// alt_batt_temp_volt_100ms @ 09e97c  (1000 bytes)

/* 100 ms Q3 (task 0x51 0d2a86) ambient air & battery temperature thermal model (0xC294/0xC296, 257
   LSB/C -50 C; soak decay 0xF4916/0xF6326; VSS airflow 0xF4EC2/0xFD638) -> Smart Charge target
   voltage 0xE02E via 0xF49E2/0xFEDAE */

void alt_batt_temp_volt_100ms(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  short sVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined4 uVar9;
  ushort local_e;
  
  bVar3 = v_ect;
  DAT_00e442 = (ushort)bVar3 * 0xc1 + 0x1f2;
  bVar3 = v_iat;
  DAT_00e446 = (ushort)bVar3 * 0xc1 + 0x1f2;
  DAT_00e448 = 0x3232;
  if (c_amb_temp_fixed_en == '\0') {
    uVar8 = v_alt_ctrl_flags;
    if ((uVar8 & 0x4000) == 0) {
      bVar3 = v_ect_at_start;
      uVar8 = (ushort)bVar3 * 0xc1 + 0x1f2;
      DAT_00e444 = uVar8;
      if (uVar8 < DAT_0f1f28) {
        uVar8 = DAT_00fd78;
        if ((uVar8 & 2) == 0) {
          uVar7 = DAT_00e446;
          v_nvm_amb_temp_u16 = uVar7;
        }
        else {
          uVar8 = DAT_00fd72;
          if ((uVar8 & 0x100) == 0) {
            uVar1 = DAT_00e442;
            uVar8 = v_nvm_amb_temp_u16;
            if (uVar1 < uVar8) {
              v_nvm_amb_temp_u16 = uVar1;
            }
          }
        }
      }
      uVar8 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar8 | 0x4000;
    }
    else {
      uVar8 = DAT_00fd76;
      if (((uVar8 & 0x8000) == 0) && (bVar3 = v_vss_kmh, DAT_0f1f2a < bVar3)) {
        uVar8 = DAT_00fd78;
        if (((uVar8 & 2) == 0) && (uVar8 = DAT_00fd72, (uVar8 & 0x100) == 0)) {
          uVar7 = DAT_00e442;
          uVar7 = DAT_00e446;
          lib_rt_mul_32x32();
          uVar9 = lib_rt_div_s32();
          uVar8 = DAT_00e446;
          uVar7 = lib_s32_to_u16_sat(uVar8 - (ushort)uVar9,
                                     -(ushort)(uVar8 < (ushort)uVar9) - (short)((uint)uVar9 >> 0x10)
                                    );
          DAT_00e43e = uVar7;
        }
        uVar8 = v_tq_revlim_ac_flags;
        if ((uVar8 & 0x8000) == 0) {
          local_e = 0x3232;
        }
        else {
          local_e = DAT_0f1f24;
        }
        uVar8 = DAT_00e43e;
        uVar5 = lib_sub_u32_sat_u16(uVar8 + 0x6464,0x9b9b < uVar8,local_e + DAT_0f1f22,
                                    CARRY2(local_e,DAT_0f1f22),uVar8 + 0x6464,0x9b9b < uVar8);
        DAT_00e440 = uVar5;
        uVar7 = v_nvm_amb_temp_u16;
        uVar7 = lib_lerp_u16(uVar7,uVar5,DAT_0f1f26);
        v_nvm_amb_temp_u16 = uVar7;
      }
    }
  }
  else {
    v_nvm_amb_temp_u16 = c_amb_temp_dflt;
  }
  uVar8 = v_mon_flags_fd18;
  if ((uVar8 & 0x8000) != 0) {
    uVar8 = v_alt_ctrl_flags;
    if ((uVar8 & 0x1000) == 0) {
      uVar8 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar8 | 0x1000;
    }
    bVar3 = DAT_00e034;
    if (bVar3 < 10) {
      DAT_00e034 = bVar3 + 1;
    }
    else {
      cVar2 = DAT_00e032;
      if (cVar2 != -1) {
        DAT_00e032 = cVar2 + '\x01';
      }
      DAT_00e034 = 0;
    }
    bVar3 = DAT_00e035;
    if (bVar3 < 10) {
      DAT_00e035 = bVar3 + 1;
    }
    else {
      cVar2 = DAT_00e033;
      if (cVar2 != -1) {
        DAT_00e033 = cVar2 + '\x01';
      }
      DAT_00e035 = 0;
    }
    uVar8 = DAT_00fd90;
    if ((uVar8 & 8) == 0) {
      DAT_00e030 = 3;
    }
    else {
      bVar3 = DAT_00e033;
      if (DAT_0f1ef5 <= bVar3) {
        uVar8 = v_alt_ctrl_flags;
        if ((uVar8 & 0x800) == 0) {
          uVar7 = DAT_00c962;
          DAT_00e434 = uVar7;
          lib_axis_set_a_u16(0x916,0x3d,uVar7);
          uVar4 = lib_split1d_u8((short)&DAT_0f2326,0x3d);
          uVar1 = v_nvm_batt_temp_u16;
          uVar8 = v_nvm_amb_temp_u16;
          uVar7 = lib_sub_sat_s16((uVar1 >> 1) + 0xe6e7,(uVar8 >> 1) + 0xe6e7);
          uVar9 = lib_mul_s16_u16_s32(uVar7,uVar4);
          uVar7 = lib_div_s32_s16_rnd_sat((short)uVar9,(short)((uint)uVar9 >> 0x10),100);
          uVar8 = v_nvm_amb_temp_u16;
          sVar6 = lib_add_sat_s16((uVar8 >> 1) + 0xe6e7,uVar7);
          if (sVar6 < 0x66e7) {
            if (sVar6 < -0x1919) {
              sVar6 = -0x1919;
            }
          }
          else {
            sVar6 = 0x66e6;
          }
          sVar6 = (sVar6 + 0x1919) * 2;
          DAT_00e436 = sVar6;
          DAT_00e438 = sVar6;
          uVar7 = DAT_00e436;
          DAT_00e43a = uVar7;
          uVar7 = DAT_00e436;
          DAT_00e43c = uVar7;
          uVar7 = DAT_00e436;
          v_nvm_batt_temp_u16 = uVar7;
          uVar8 = v_alt_ctrl_flags;
          v_alt_ctrl_flags = uVar8 | 0x800;
          DAT_00e030 = 2;
          DAT_00e031 = 1;
        }
        else {
          bVar3 = DAT_00e032;
          if (DAT_0f1ef4 < bVar3) {
            uVar8 = DAT_00fd78;
            if ((((uVar8 & 2) == 0) && (uVar8 = DAT_00fd72, (uVar8 & 0x100) == 0)) &&
               (uVar8 = v_vss_tc_flags, (uVar8 & 0x10) == 0)) {
              uVar8 = DAT_00e442;
              if (uVar8 < DAT_0f1f68) {
                uVar8 = v_alt_ctrl_flags;
                v_alt_ctrl_flags = uVar8 | 0x2000;
              }
              else {
                uVar8 = v_alt_ctrl_flags;
                v_alt_ctrl_flags = uVar8 & 0xdfff;
              }
              uVar8 = v_alt_ctrl_flags;
              if ((uVar8 & 0x2000) == 0) {
                uVar4 = v_vss_kmh;
                lib_axis_set_a_u8(0xec2,0x3d,uVar4);
                uVar4 = lib_split1d_u8(0x1638,0x3f);
                uVar8 = DAT_00e442;
                lib_mul_s32_u16_sat(uVar8 + 0xcdce,-(ushort)(uVar8 < 0x3232),DAT_0f19ea);
                uVar9 = lib_rt_div_s32();
                uVar7 = v_nvm_amb_temp_u16;
                uVar9 = lib_sub_sat_s32((short)uVar9,(short)((uint)uVar9 >> 0x10),uVar7,0);
                uVar9 = lib_add_sat_s32((short)uVar9,(short)((uint)uVar9 >> 0x10),0x3232,0);
                lib_mul_s32_u16_sat((short)uVar9,(short)((uint)uVar9 >> 0x10),uVar4);
                uVar9 = lib_rt_div_s32();
                uVar7 = v_nvm_amb_temp_u16;
                uVar9 = lib_add_sat_s32((short)uVar9,(short)((uint)uVar9 >> 0x10),uVar7,0);
                uVar7 = lib_s32_to_u16_sat((short)uVar9,(short)((uint)uVar9 >> 0x10));
                DAT_00e438 = uVar7;
              }
              else {
                uVar8 = DAT_00e446;
                uVar7 = lib_sub_u32_sat_u16(uVar8 + DAT_0f17f2,CARRY2(uVar8,DAT_0f17f2),0x3232,0);
                DAT_00e438 = uVar7;
              }
              uVar5 = DAT_00e43a;
              uVar7 = DAT_00e438;
              uVar8 = lib_lerp_u16(uVar5,uVar7,DAT_0f1dfc);
              DAT_00e43a = uVar8;
              uVar7 = lib_sub_u32_sat_u16(uVar8 + DAT_0f17f0,CARRY2(uVar8,DAT_0f17f0),0x3232,0);
              DAT_00e43c = uVar7;
              DAT_00e030 = 1;
              DAT_00e031 = 2;
            }
            else {
              DAT_00e030 = 3;
            }
            DAT_00e032 = 0;
          }
        }
      }
    }
    uVar8 = v_alt_ctrl_flags;
    if ((uVar8 & 0x200) == 0) {
      uVar7 = DAT_00e43c;
      v_nvm_batt_temp_u16 = uVar7;
    }
    else {
      v_nvm_batt_temp_u16 = c_batt_temp_dflt;
    }
    uVar7 = v_nvm_batt_temp_u16;
    lib_axis_set_a_u16(0x9e2,0x3d,uVar7);
    uVar4 = lib_split1d_u8(0x2dae,0x3f);
    v_alt_volt_tgt_u8 = uVar4;
  }
  return;
}


/* ---- disassembly ----
09e97c  mov [-r0],r9
09e97e  mov [-r0],r8
09e980  mov [-r0],r7
09e982  mov [-r0],r6
09e984  sub r0,#0x6
09e986  movbz r4,0xe30e
09e98a  mov r5,#0xc1
09e98e  mul r4,r5
09e990  mov r4,0xfe0e
09e994  add r4,#0x1f2
09e998  mov 0xe442,r4
09e99c  movbz r2,0xe311
09e9a0  mul r2,r5
09e9a2  mov r2,0xfe0e
09e9a6  add r2,#0x1f2
09e9aa  mov 0xe446,r2
09e9ae  mov r3,#0x3232
09e9b2  mov 0xe448,r3
09e9b6  movb RL4,0x22a3
09e9ba  cmpb RL4,#0x0
09e9bc  jmpr cc_EQ,0x09e9ca
09e9be  mov r4,0x1f1e
09e9c2  mov 0xc294,r4
09e9c6  jmpa cc_UC,0x09eab8
09e9ca  LAB_09e9ca: jb 0xfd1a.0xe,0x09ea0e
09e9ce  movbz r4,0xe310
09e9d2  mov r5,#0xc1
09e9d6  mul r4,r5
09e9d8  mov r4,0xfe0e
09e9dc  add r4,#0x1f2
09e9e0  mov 0xe444,r4
09e9e4  cmp r4,0x1f28
09e9e8  jmpr cc_NC,0x09ea0a
09e9ea  jnb 0xfd78.0x1,0x09ea02
09e9ee  jb 0xfd72.0x8,0x09ea0a
09e9f2  mov r2,0xe442
09e9f6  cmp r2,0xc294
09e9fa  jmpr cc_NC,0x09ea0a
09e9fc  mov 0xc294,r2
09ea00  jmpr cc_UC,0x09ea0a
09ea02  LAB_09ea02: mov r4,0xe446
09ea06  mov 0xc294,r4
09ea0a  LAB_09ea0a: bset 0xfd1a.0xe
09ea0c  jmpr cc_UC,0x09eab8
09ea0e  LAB_09ea0e: jb 0xfd76.0xf,0x09eab8
09ea12  movb RL4,0xe39e
09ea16  cmpb RL4,0x1f2a
09ea1a  jmpr cc_ULE,0x09eab8
09ea1c  jb 0xfd78.0x1,0x09ea68
09ea20  jb 0xfd72.0x8,0x09ea68
09ea24  mov r8,0xe442
09ea28  mov r9,#0x0
09ea2a  mov r4,0xe446
09ea2e  mov r5,#0x0
09ea30  sub r8,r4
09ea32  subc r9,r5
09ea34  movbz r4,0x1f20
09ea38  mov r10,r8
09ea3a  mov r11,r9
09ea3c  calls 0x0df5ea
09ea40  mov r10,#0x14
09ea44  mov r11,#0x0
09ea46  calls 0x0df60a
09ea4a  mov r8,r4
09ea4c  mov r9,r5
09ea4e  mov r4,0xe446
09ea52  mov r5,#0x0
09ea54  sub r4,r8
09ea56  subc r5,r9
09ea58  mov r8,r4
09ea5a  mov r9,r5
09ea5c  mov r12,r8
09ea5e  mov r13,r9
09ea60  calls 0x098f36
09ea64  mov 0xe43e,r4
09ea68  LAB_09ea68: jnb 0xfd14.0xf,0x09ea72
09ea6c  mov [r0],0x1f24
09ea70  jmpr cc_UC,0x09ea78
09ea72  LAB_09ea72: mov r4,#0x3232
09ea76  mov [r0],r4
09ea78  LAB_09ea78: mov r4,0xe43e
09ea7c  mov r5,#0x0
09ea7e  add r4,#0x6464
09ea82  addc r5,#0x0
09ea84  mov [r0+#0x2],r4
09ea88  mov [r0+#0x4],r5
09ea8c  mov r12,r4
09ea8e  mov r13,r5
09ea90  mov r14,[r0]
09ea92  mov r15,#0x0
09ea94  mov r4,0x1f22
09ea98  mov r5,#0x0
09ea9a  add r14,r4
09ea9c  addc r15,r5
09ea9e  calls 0x099032
09eaa2  mov 0xe440,r4
09eaa6  mov r12,0xc294
09eaaa  mov r13,r4
09eaac  mov r14,0x1f26
09eab0  calls 0x098580
09eab4  mov 0xc294,r4
09eab8  LAB_09eab8: jb 0xfd18.0xf,0x09eac0
09eabc  jmpa cc_UC,0x09ed58
09eac0  LAB_09eac0: jb 0xfd1a.0xc,0x09eac6
09eac4  bset 0xfd1a.0xc
09eac6  LAB_09eac6: movb RL4,0xe034
09eaca  cmpb RL4,#0xa
09eace  jmpr cc_NC,0x09ead8
09ead0  addb RL4,#0x1
09ead2  movb 0xe034,RL4
09ead6  jmpr cc_UC,0x09eaec
09ead8  LAB_09ead8: movb RL4,0xe032
09eadc  cmpb RL4,#0xff
09eae0  jmpr cc_NC,0x09eae8
09eae2  addb RL4,#0x1
09eae4  movb 0xe032,RL4
09eae8  LAB_09eae8: movb 0xe034,0xff1c
09eaec  LAB_09eaec: movb RL4,0xe035
09eaf0  cmpb RL4,#0xa
09eaf4  jmpr cc_NC,0x09eafe
09eaf6  addb RL4,#0x1
09eaf8  movb 0xe035,RL4
09eafc  jmpr cc_UC,0x09eb12
09eafe  LAB_09eafe: movb RL4,0xe033
09eb02  cmpb RL4,#0xff
09eb06  jmpr cc_NC,0x09eb0e
09eb08  addb RL4,#0x1
09eb0a  movb 0xe033,RL4
09eb0e  LAB_09eb0e: movb 0xe035,0xff1c
09eb12  LAB_09eb12: jb 0xfd90.0x3,0x09eb20
09eb16  movb RL4,#0x3
09eb18  movb 0xe030,RL4
09eb1c  jmpa cc_UC,0x09ed22
09eb20  LAB_09eb20: movb RL4,0xe033
09eb24  cmpb RL4,0x1ef5
09eb28  jmpa cc_C,0x09ed22
09eb2c  jb 0xfd1a.0xb,0x09ebe6
09eb30  mov r4,0xc962
09eb34  mov 0xe434,r4
09eb38  mov r12,#0x916
09eb3c  mov r13,#0x3d
09eb40  mov r14,r4
09eb42  calls 0x09749e
09eb46  mov r12,#0x2326
09eb4a  mov r13,#0x3d
09eb4e  calls 0x0975ec
09eb52  movb RL6,RL4
09eb54  mov r12,0xc296
09eb58  shr r12,#0x1
09eb5a  sub r12,#0x1919
09eb5e  mov r13,0xc294
09eb62  shr r13,#0x1
09eb64  sub r13,#0x1919
09eb68  calls 0x09904a
09eb6c  mov r7,r4
09eb6e  mov r12,r7
09eb70  movbz r13,RL6
09eb72  calls 0x098bfa
09eb76  mov r12,r4
09eb78  mov r13,r5
09eb7a  mov r14,#0x64
09eb7e  calls 0x098726
09eb82  mov r7,r4
09eb84  mov r12,0xc294
09eb88  shr r12,#0x1
09eb8a  sub r12,#0x1919
09eb8e  mov r13,r7
09eb90  calls 0x0984b2
09eb94  mov r7,r4
09eb96  cmp r7,#0x66e6
09eb9a  jmpr cc_SLE,0x09eba2
09eb9c  mov r7,#0x66e6
09eba0  jmpr cc_UC,0x09ebac
09eba2  LAB_09eba2: cmp r7,#0xe6e7
09eba6  jmpr cc_SGE,0x09ebac
09eba8  mov r7,#0xe6e7
09ebac  LAB_09ebac: mov r4,#0x1919
09ebb0  add r4,r7
09ebb2  shl r4,#0x1
09ebb4  mov 0xe436,r4
09ebb8  mov 0xe438,r4
09ebbc  mov r5,0xe436
09ebc0  mov 0xe43a,r5
09ebc4  mov r2,0xe436
09ebc8  mov 0xe43c,r2
09ebcc  mov r3,0xe436
09ebd0  mov 0xc296,r3
09ebd4  bset 0xfd1a.0xb
09ebd6  movb RL4,#0x2
09ebd8  movb 0xe030,RL4
09ebdc  movb RL5,#0x1
09ebde  movb 0xe031,RL5
09ebe2  jmpa cc_UC,0x09ed22
09ebe6  LAB_09ebe6: movb RL4,0xe032
09ebea  cmpb RL4,0x1ef4
09ebee  jmpa cc_ULE,0x09ed22
09ebf2  jnb 0xfd78.0x1,0x09ebfa
09ebf6  jmpa cc_UC,0x09ed18
09ebfa  LAB_09ebfa: jnb 0xfd72.0x8,0x09ec02
09ebfe  jmpa cc_UC,0x09ed18
09ec02  LAB_09ec02: jnb 0xfd8c.0x4,0x09ec0a
09ec06  jmpa cc_UC,0x09ed18
09ec0a  LAB_09ec0a: mov r4,0xe442
09ec0e  cmp r4,0x1f68
09ec12  jmpr cc_NC,0x09ec18
09ec14  bset 0xfd1a.0xd
09ec16  jmpr cc_UC,0x09ec1a
09ec18  LAB_09ec18: bclr 0xfd1a.0xd
09ec1a  LAB_09ec1a: jnb 0xfd1a.0xd,0x09ec3e
09ec1e  mov r12,0xe446
09ec22  mov r13,#0x0
09ec24  mov r4,0x17f2
09ec28  mov r5,#0x0
09ec2a  add r12,r4
09ec2c  addc r13,r5
09ec2e  mov r14,#0x3232
09ec32  mov r15,#0x0
09ec34  calls 0x099032
09ec38  mov 0xe438,r4
09ec3c  jmpr cc_UC,0x09ecda
09ec3e  LAB_09ec3e: mov r12,#0xec2
09ec42  mov r13,#0x3d
09ec46  movbz r14,0xe39e
09ec4a  calls 0x0973ea
09ec4e  mov r12,#0x1638
09ec52  mov r13,#0x3f
09ec56  calls 0x0975ec
09ec5a  movb RL6,RL4
09ec5c  mov r8,0xe442
09ec60  mov r9,#0x0
09ec62  sub r8,#0x3232
09ec66  subc r9,#0x0
09ec68  mov r12,r8
09ec6a  mov r13,r9
09ec6c  movbz r14,0x19ea
09ec70  calls 0x098d44
09ec74  mov r10,#0xa
09ec76  mov r11,#0x0
09ec78  calls 0x0df60a
09ec7c  mov r8,r4
09ec7e  mov r9,r5
09ec80  mov r12,r8
09ec82  mov r13,r9
09ec84  mov r14,0xc294
09ec88  mov r15,#0x0
09ec8a  calls 0x0990ec
09ec8e  mov r12,r4
09ec90  mov r13,r5
09ec92  mov r14,#0x3232
09ec96  mov r15,#0x0
09ec98  calls 0x098480
09ec9c  mov r8,r4
09ec9e  mov r9,r5
09eca0  mov r12,r8
09eca2  mov r13,r9
09eca4  movbz r14,RL6
09eca6  calls 0x098d44
09ecaa  mov r8,r4
09ecac  mov r9,r5
09ecae  mov r10,#0xc8
09ecb2  mov r11,#0x0
09ecb4  mov r4,r8
09ecb6  mov r5,r9
09ecb8  calls 0x0df60a
09ecbc  mov r8,r4
09ecbe  mov r9,r5
09ecc0  mov r12,r8
09ecc2  mov r13,r9
09ecc4  mov r14,0xc294
09ecc8  mov r15,#0x0
09ecca  calls 0x098480
09ecce  mov r12,r4
09ecd0  mov r13,r5
09ecd2  calls 0x098f36
09ecd6  mov 0xe438,r4
09ecda  LAB_09ecda: mov r12,0xe43a
09ecde  mov r13,0xe438
09ece2  mov r14,0x1dfc
09ece6  calls 0x098580
09ecea  mov 0xe43a,r4
09ecee  mov r5,#0x0
09ecf0  mov r12,r4
09ecf2  mov r13,r5
09ecf4  mov r4,0x17f0
09ecf8  add r12,r4
09ecfa  addc r13,r5
09ecfc  mov r14,#0x3232
09ed00  mov r15,#0x0
09ed02  calls 0x099032
09ed06  mov 0xe43c,r4
09ed0a  movb RL4,#0x1
09ed0c  movb 0xe030,RL4
09ed10  movb RL5,#0x2
09ed12  movb 0xe031,RL5
09ed16  jmpr cc_UC,0x09ed1e
09ed18  LAB_09ed18: movb RL4,#0x3
09ed1a  movb 0xe030,RL4
09ed1e  LAB_09ed1e: movb 0xe032,0xff1c
09ed22  LAB_09ed22: jb 0xfd1a.0x9,0x09ed30
09ed26  mov r4,0xe43c
09ed2a  mov 0xc296,r4
09ed2e  jmpr cc_UC,0x09ed38
09ed30  LAB_09ed30: mov r4,0x1f2c
09ed34  mov 0xc296,r4
09ed38  LAB_09ed38: mov r12,#0x9e2
09ed3c  mov r13,#0x3d
09ed40  mov r14,0xc296
09ed44  calls 0x09749e
09ed48  mov r12,#0x2dae
09ed4c  mov r13,#0x3f
09ed50  calls 0x0975ec
09ed54  movb 0xe02e,RL4
09ed58  LAB_09ed58: add r0,#0x6
09ed5a  mov r6,[r0+]
09ed5c  mov r7,[r0+]
09ed5e  mov r8,[r0+]
09ed60  mov r9,[r0+]
09ed62  rets
*/
