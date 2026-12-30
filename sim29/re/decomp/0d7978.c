// tq_esp_gearbox_10ms @ 0d7978  (2032 bytes)

/* WARNING: Removing unreachable block (ram,0x0d7fca) */
/* WARNING: Removing unreachable block (ram,0x0d7f40) */
/* WARNING: Removing unreachable block (ram,0x0d80c4) */
/* 10 ms (task 0x30 0d2940) manual gearbox ratio detector (IB5 windows 0xF1DB6..0xF1DC8 ->
   0xE341/0xD33A; VSS fac 0xF1A18 differs Focus/Morgan/Caterham), 1 s trans oil temp model 0xF70C,
   gearbox drag 0xD340, & ABS/ESP wheel->engine torque ceiling 0xD33E */

void tq_esp_gearbox_10ms(void)

{
  uint uVar1;
  short sVar2;
  undefined1 uVar3;
  char cVar4;
  byte bVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  ushort uVar10;
  ushort uVar11;
  short sVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  int iVar15;
  
  uVar10 = v_can_rx_flags_a;
  if ((uVar10 & 0x200) != 0) {
    uVar10 = v_sys_cfg_flags;
    if ((uVar10 & 8) == 0) {
      uVar10 = v_tq_flywheel;
      uVar11 = DAT_00d354;
      sVar6 = lib_s32_to_s16_sat(uVar10 - uVar11,
                                 (((short)uVar10 >> 0xf) - ((short)uVar11 >> 0xf)) -
                                 (ushort)(uVar10 < uVar11));
      DAT_00d350 = sVar6;
      uVar7 = lib_map1d_u16_x16(0x7aa4,sVar6 + -0x8000);
      uVar8 = DAT_00d354;
      uVar9 = v_tq_flywheel;
      uVar8 = lib_lerp_s16(uVar8,uVar9,uVar7,uVar7);
      DAT_00d354 = uVar8;
      uVar9 = DAT_00d352;
      uVar9 = lib_lerp_s16(uVar9,uVar8,DAT_0f18ea);
      DAT_00d352 = uVar9;
      cVar4 = DAT_00e347;
      if (cVar4 == 'd') {
        DAT_00e347 = 1;
        uVar9 = v_rpm_u16;
        uVar8 = DAT_00d352;
        sVar6 = lib_muldiv_u16_s16_u16_rnd_sat(uVar9,uVar8,0x254d);
        DAT_00f70a = sVar6;
        uVar3 = v_vss_kmh;
        sVar6 = lib_map2d_u8_x8y16(0x7a60,uVar3,sVar6 + -0x8000);
        uVar9 = v_gbox_oil_temp;
        uVar10 = lib_lerp_u16(uVar9,sVar6 << 8,DAT_0f18e0,sVar6 << 8);
        v_gbox_oil_temp = uVar10;
        DAT_00f40f = (undefined1)(uVar10 >> 8);
        uVar9 = lib_map1d_u16_x8(0x7a6c,uVar10 >> 8);
        uVar9 = lib_mul_u16_shr15_sat(uVar9,0xffff);
        DAT_00d348 = uVar9;
      }
      else {
        cVar4 = DAT_00e347;
        DAT_00e347 = cVar4 + '\x01';
      }
      uVar10 = v_mon_flags_fd2c;
      if (((uVar10 & 0x40) == 0) && (uVar10 = v_can_rx_flags_c, (uVar10 & 4) == 0)) {
        sVar6 = DAT_00d474;
        if (sVar6 == 0) {
          v_gbox_ratio_nom = c_gbox_ratio_g1_nom;
          v_gbox_gear_esp = 0;
          uVar10 = v_tq_flags_a;
          v_tq_flags_a = uVar10 & 0xffdf;
          tq_esp_gear_debounce_clr(0);
        }
        else {
          uVar9 = v_rpm_u16;
          uVar13 = lib_rt_mul_32x32();
          uVar9 = v_vid_axle_ratio;
          uVar13 = lib_div_u32_u16_rnd_u32((short)uVar13,(short)((uint)uVar13 >> 0x10),uVar9);
          uVar9 = DAT_00d474;
          uVar13 = lib_div_u32_u16_rnd_u32((short)uVar13,(short)((uint)uVar13 >> 0x10),uVar9);
          uVar11 = (ushort)((uint)uVar13 >> 0x10);
          uVar10 = (ushort)uVar13;
          if (uVar11 - 6 == (ushort)(uVar10 < 0x8db8) && uVar10 == 0x8db8 ||
              (uVar11 < 6 || uVar11 == 6 && uVar10 < 0x8db8)) {
            uVar10 = v_can_rx_flags_a;
            if (((uVar10 & 0x800) == 0) && (uVar10 = v_o2_vss_flags, (uVar10 & 0x8000) != 0)) {
              uVar13 = lib_rt_mul_32x32();
              uVar9 = lib_div_u32_u16_rnd_sat
                                ((short)uVar13,(short)((uint)uVar13 >> 0x10),c_gbox_vss_rev_fac_alt)
              ;
              DAT_00d344 = uVar9;
            }
            else {
              uVar13 = lib_rt_mul_32x32();
              uVar9 = v_vid_vss_rev_fac;
              uVar9 = lib_div_u32_u16_rnd_sat((short)uVar13,(short)((uint)uVar13 >> 0x10),uVar9);
              DAT_00d344 = uVar9;
            }
            uVar10 = DAT_00d344;
            if (uVar10 < 499) {
              uVar10 = DAT_00d344;
              if (uVar10 < 10) {
                DAT_00d344 = 10;
              }
            }
            else {
              DAT_00d344 = 499;
            }
          }
          else {
            DAT_00d344 = 499;
          }
          uVar10 = DAT_00d344;
          if (c_gbox_ratio_g1_hi <= uVar10) {
            DAT_00d344 = c_gbox_ratio_g1_hi;
            uVar10 = v_tq_flags_a;
            v_tq_flags_a = uVar10 & 0xffdf;
          }
          uVar10 = DAT_00d344;
          if (uVar10 <= DAT_0f1dc8) {
            DAT_00d344 = DAT_0f1dc8;
            uVar10 = v_tq_flags_a;
            v_tq_flags_a = uVar10 & 0xffdf;
          }
          uVar9 = v_gbox_ratio_nom;
          uVar7 = lib_map1d_u16_x16(0x7a74,uVar9);
          uVar8 = DAT_00d346;
          uVar9 = DAT_00d344;
          uVar9 = lib_lerp_u16(uVar8,uVar9,uVar7,uVar7);
          DAT_00d346 = uVar9;
          bVar5 = v_vss_kmh;
          if (DAT_0f1a80 < bVar5) {
            uVar10 = DAT_00d346;
            if ((uVar10 < c_gbox_ratio_g1_lo) || (c_gbox_ratio_g1_hi <= uVar10)) {
              DAT_00e342 = 0;
              uVar10 = DAT_00d346;
              if ((uVar10 < DAT_0f1dc2) || (DAT_0f1db8 <= uVar10)) {
                DAT_00e343 = 0;
                uVar10 = DAT_00d346;
                if ((uVar10 < DAT_0f1dc4) || (DAT_0f1dba <= uVar10)) {
                  DAT_00e344 = 0;
                  uVar10 = DAT_00d346;
                  if ((uVar10 < DAT_0f1dc6) || (DAT_0f1dbc <= uVar10)) {
                    DAT_00e345 = 0;
                    uVar10 = DAT_00d346;
                    if ((DAT_0f1dc8 < uVar10) && (uVar10 < DAT_0f1dbe)) {
                      tq_esp_gear_debounce_clr(5);
                      bVar5 = DAT_00e346;
                      if (bVar5 < DAT_0f1db2) {
                        cVar4 = DAT_00e346;
                        DAT_00e346 = cVar4 + '\x01';
                        uVar10 = DAT_00d346;
                        if (uVar10 < c_gbox_ratio_g1_lo) {
                          uVar11 = v_tq_flags_a;
                          v_tq_flags_a = uVar11 | 0x20;
                          v_gbox_gear_esp = 0;
                          v_gbox_ratio_nom = uVar10;
                        }
                      }
                      else {
                        v_gbox_ratio_nom = DAT_0f20f0;
                        uVar10 = v_tq_flags_a;
                        v_tq_flags_a = uVar10 & 0xffdf;
                        v_gbox_gear_esp = 5;
                      }
                    }
                    else {
                      DAT_00e346 = 0;
                      uVar10 = DAT_00d346;
                      if (uVar10 < c_gbox_ratio_g1_lo) {
                        uVar11 = v_tq_flags_a;
                        v_tq_flags_a = uVar11 | 0x20;
                        v_gbox_gear_esp = 0;
                        v_gbox_ratio_nom = uVar10;
                      }
                    }
                  }
                  else {
                    tq_esp_gear_debounce_clr(4);
                    bVar5 = DAT_00e345;
                    if (bVar5 < DAT_0f1db1) {
                      cVar4 = DAT_00e345;
                      DAT_00e345 = cVar4 + '\x01';
                      uVar10 = DAT_00d346;
                      if (uVar10 < c_gbox_ratio_g1_lo) {
                        uVar11 = v_tq_flags_a;
                        v_tq_flags_a = uVar11 | 0x20;
                        v_gbox_gear_esp = 0;
                        v_gbox_ratio_nom = uVar10;
                      }
                    }
                    else {
                      v_gbox_ratio_nom = DAT_0f20ee;
                      uVar10 = v_tq_flags_a;
                      v_tq_flags_a = uVar10 & 0xffdf;
                      v_gbox_gear_esp = 4;
                    }
                  }
                }
                else {
                  tq_esp_gear_debounce_clr(3);
                  bVar5 = DAT_00e344;
                  if (bVar5 < DAT_0f1db0) {
                    cVar4 = DAT_00e344;
                    DAT_00e344 = cVar4 + '\x01';
                    uVar10 = DAT_00d346;
                    if (uVar10 < c_gbox_ratio_g1_lo) {
                      uVar11 = v_tq_flags_a;
                      v_tq_flags_a = uVar11 | 0x20;
                      v_gbox_gear_esp = 0;
                      v_gbox_ratio_nom = uVar10;
                    }
                  }
                  else {
                    v_gbox_ratio_nom = DAT_0f20ec;
                    uVar10 = v_tq_flags_a;
                    v_tq_flags_a = uVar10 & 0xffdf;
                    v_gbox_gear_esp = 3;
                  }
                }
              }
              else {
                tq_esp_gear_debounce_clr(2);
                bVar5 = DAT_00e343;
                if (bVar5 < DAT_0f1daf) {
                  cVar4 = DAT_00e343;
                  DAT_00e343 = cVar4 + '\x01';
                  uVar10 = DAT_00d346;
                  if (uVar10 < c_gbox_ratio_g1_lo) {
                    uVar11 = v_tq_flags_a;
                    v_tq_flags_a = uVar11 | 0x20;
                    v_gbox_gear_esp = 0;
                    v_gbox_ratio_nom = uVar10;
                  }
                }
                else {
                  v_gbox_ratio_nom = DAT_0f20ea;
                  uVar10 = v_tq_flags_a;
                  v_tq_flags_a = uVar10 & 0xffdf;
                  v_gbox_gear_esp = 2;
                }
              }
            }
            else {
              tq_esp_gear_debounce_clr(1);
              bVar5 = DAT_00e342;
              if (bVar5 < DAT_0f1dae) {
                cVar4 = DAT_00e342;
                DAT_00e342 = cVar4 + '\x01';
              }
              else {
                v_gbox_ratio_nom = c_gbox_ratio_g1_nom;
                uVar10 = v_tq_flags_a;
                v_tq_flags_a = uVar10 & 0xffdf;
                v_gbox_gear_esp = 1;
              }
            }
            uVar10 = DAT_00d346;
            if (uVar10 < DAT_0f20f0) {
              v_gbox_ratio_nom = DAT_0f20f0;
            }
            else {
              uVar10 = DAT_00d346;
              if (c_gbox_ratio_g1_nom < uVar10) {
                v_gbox_ratio_nom = c_gbox_ratio_g1_nom;
              }
            }
          }
          else {
            v_gbox_ratio_nom = c_gbox_ratio_g1_nom;
            v_gbox_gear_esp = 0;
            uVar10 = v_tq_flags_a;
            v_tq_flags_a = uVar10 & 0xffdf;
            tq_esp_gear_debounce_clr(0);
          }
        }
      }
      else {
        v_gbox_ratio_nom = 0xffff;
        v_gbox_gear_esp = 0;
        uVar10 = v_tq_flags_a;
        v_tq_flags_a = uVar10 & 0xffdf;
        tq_esp_gear_debounce_clr(0);
      }
    }
    if (DAT_0f22cc == '\0') {
      uVar10 = v_sys_cfg_flags;
      if ((uVar10 & 8) == 0) {
        uVar9 = v_rpm_u16;
        sVar6 = DAT_00d354;
        uVar10 = lib_map2d_u16_x16y16(0x7a98,uVar9,sVar6 + -0x8000);
        cVar4 = v_gbox_gear_esp;
        if (cVar4 == '\x10') {
          uVar1 = (uint)uVar10 * (uint)DAT_0f1a02;
        }
        else {
          uVar9 = v_gbox_ratio_nom;
          uVar11 = lib_map1d_u16_x16(0x7a90,uVar9);
          uVar1 = (uint)uVar11 * (uint)uVar10;
        }
        if (uVar1 < 0x40000000) {
          DAT_00d34c = (ushort)uVar1 >> 0xe | (short)(uVar1 >> 0x10) << 2;
        }
        else {
          DAT_00d34c = 0xffff;
        }
        uVar11 = DAT_00d34c;
        uVar10 = DAT_00d348;
        DAT_00d34e = (short)((uint)uVar11 * (uint)uVar10 >> 0x10);
        uVar9 = DAT_00d354;
        sVar6 = DAT_00d34e;
        uVar8 = lib_mul_s16_u16_shr16(uVar9,-1 - sVar6);
        DAT_00d34a = uVar8;
        uVar9 = DAT_00d342;
        sVar6 = lib_lerp_s16(uVar9,uVar8,DAT_0f18e4);
        DAT_00d342 = sVar6;
        if (sVar6 < 0) {
          DAT_00d342 = 0;
        }
        uVar10 = DAT_00d342;
        if (uVar10 == 0) {
          v_tq_gbox_loss = 0;
        }
        else {
          v_tq_gbox_loss = ~uVar10 + 1;
        }
      }
      else {
        sVar6 = v_at_tc_tq_loss;
        if (sVar6 < 1) {
          v_tq_gbox_loss = 0;
        }
        else {
          v_tq_gbox_loss = -sVar6;
        }
      }
    }
    else {
      v_tq_gbox_loss = 0;
    }
    uVar10 = v_eng_state_flags;
    if ((((((uVar10 & 0x100) == 0) && (uVar10 = v_eng_state_flags, (uVar10 & 0x200) == 0)) &&
         (uVar10 = v_mon_flags_fd2c, (uVar10 & 0x40) == 0)) &&
        ((uVar10 = v_ign_flags_b, (uVar10 & 0x100) == 0 &&
         (uVar10 = v_sys_cfg_flags, (uVar10 & 0x100) == 0)))) &&
       (((uVar10 = v_sys_cfg_flags, (uVar10 & 0x1000) == 0 &&
         ((uVar10 = v_imm_sec_flags, (uVar10 & 0x80) == 0 ||
          (uVar10 = v_imm_sec_flags, (uVar10 & 0x100) == 0)))) &&
        (uVar10 = DAT_00fd92, (uVar10 & 0x4000) == 0)))) {
      uVar10 = v_tq_flags_a;
      v_tq_flags_a = uVar10 & 0xff7f;
    }
    else {
      uVar10 = v_tq_flags_a;
      v_tq_flags_a = uVar10 | 0x80;
    }
    uVar10 = v_can_esp_tq_req;
    if (uVar10 < 0xfffe) {
      uVar10 = v_tq_flags_a;
      if (((((uVar10 & 0x80) == 0) && (uVar10 = v_can_rx_flags_b, (uVar10 & 0x100) != 0)) &&
          (uVar10 = v_can_rx_flags_b, (uVar10 & 0x200) != 0)) && (sVar6 = DAT_00c964, sVar6 != -1))
      {
        uVar10 = v_tq_flags_a;
        v_tq_flags_a = uVar10 | 0x40;
        uVar10 = v_tq_flags_a;
        v_tq_flags_a = uVar10 & 0xfeff;
        DAT_00f410 = 0;
        sVar6 = v_tq_gbox_loss;
        sVar2 = v_tq_loss;
        uVar13 = lib_add_sat_s32(sVar6 >> 0xf,sVar2 >> 0xf);
        uVar9 = v_can_esp_tq_req;
        lib_sub_u16_sat_s16(uVar9,10000);
        uVar9 = DAT_00c964;
        uVar14 = lib_rt_div_s32();
        iVar15 = lib_sub_sat_s32((short)uVar14,(short)((uint)uVar14 >> 0x10),(short)uVar13,
                                 (short)((uint)uVar13 >> 0x10));
        if ((iVar15 < 0x10000) && (iVar15 < 0)) {
          v_tq_esp_lim_eng = 0;
        }
        else if (iVar15 < 0x8000) {
          v_tq_esp_lim_eng = (short)iVar15;
        }
        else {
          v_tq_esp_lim_eng = 0x7fff;
        }
        uVar8 = v_tq_act_ind;
        uVar9 = DAT_00d01e;
        uVar8 = lib_mul_s16_u16_shr15_sat(uVar8,uVar9);
        uVar9 = v_ign_eff_base;
        uVar8 = lib_mul_s16_u16_shr15_sat(uVar8,uVar9,uVar8);
        uVar9 = v_tq_loss;
        uVar11 = lib_add_sat_s16(uVar8,uVar9,uVar8);
        DAT_00f70e = uVar11;
        uVar10 = v_tq_gbox_loss;
        uVar9 = DAT_00c964;
        lib_mul_s32_u16_sat(uVar11 + uVar10,
                            ((short)uVar11 >> 0xf) + ((short)uVar10 >> 0xf) +
                            (ushort)CARRY2(uVar11,uVar10),uVar9);
        iVar15 = lib_rt_div_s32();
        iVar15 = iVar15 + 0x200;
        if ((iVar15 < 0) || ((iVar15 < 0x10000 && ((short)iVar15 != -1)))) {
          if (iVar15 < 1) {
            DAT_00f710 = 0;
          }
          else {
            DAT_00f710 = (short)iVar15;
          }
        }
        else {
          DAT_00f710 = 0xffff;
        }
        uVar8 = DAT_00f710;
        uVar9 = v_can_esp_tq_req;
        iVar15 = lib_sub_sat_s32(uVar8,0,uVar9,0);
        iVar15 = iVar15 + 10000;
        if ((iVar15 < 0x10000) && (iVar15 < 0)) {
          DAT_00f712 = 0;
        }
        else if ((iVar15 < 0) || (iVar15 < 0x10000)) {
          DAT_00f712 = (short)iVar15;
        }
        else {
          DAT_00f712 = 0xffff;
        }
        uVar9 = DAT_00f712;
        uVar3 = v_rpm_u8;
        uVar11 = lib_map2d_u16_x16y8(0x7a84,uVar9,uVar3);
        uVar10 = v_can_esp_tq_req;
        uVar13 = lib_sub_sat_u32(uVar10 + uVar11,CARRY2(uVar10,uVar11),10000,0);
        if ((short)((uint)uVar13 >> 0x10) == 0 && (short)uVar13 != -1) {
          DAT_00f714 = (short)uVar13;
        }
        else {
          DAT_00f714 = 0xffff;
        }
        sVar6 = v_tq_gbox_loss;
        sVar2 = v_tq_loss;
        uVar13 = lib_add_sat_s32(sVar6 >> 0xf,sVar2 >> 0xf);
        uVar9 = DAT_00f714;
        uVar14 = lib_sub_sat_s32(uVar9,0,0x200,0);
        lib_mul_s32_u16_sat((short)uVar14,(short)((uint)uVar14 >> 0x10),0xc80);
        uVar9 = DAT_00c964;
        uVar14 = lib_rt_div_s32();
        iVar15 = lib_sub_sat_s32((short)uVar14,(short)((uint)uVar14 >> 0x10),(short)uVar13,
                                 (short)((uint)uVar13 >> 0x10));
        if ((iVar15 < 0x10000) && (iVar15 < 0)) {
          DAT_00d33c = 0;
        }
        else if (iVar15 < 0x8000) {
          DAT_00d33c = (short)iVar15;
        }
        else {
          DAT_00d33c = 0x7fff;
        }
      }
      else {
        uVar10 = v_tq_flags_a;
        v_tq_flags_a = uVar10 & 0xffbf;
        uVar10 = v_tq_flags_a;
        v_tq_flags_a = uVar10 | 0x100;
        DAT_00f410 = lib_add_sat_u8(DAT_00f410,1);
        if (DAT_0f1e33 <= DAT_00f410) {
          DAT_00f410 = DAT_0f1e33;
          uVar9 = v_tq_can_net_curr;
          sVar12 = lib_add_u16_s16_sat_s16(DAT_0f20cc,uVar9);
          sVar6 = DAT_00d33c;
          sVar2 = DAT_00d33c;
          if (sVar12 == sVar2 || sVar12 - sVar2 < 0 != SBORROW2(sVar12,sVar6)) {
            DAT_00d33c = 0x7fff;
          }
          else {
            uVar9 = DAT_00c964;
            uVar8 = lib_map1d_u16_x16(0x7a7c,uVar9,sVar12);
            uVar9 = DAT_00d33c;
            uVar9 = lib_add_sat_s16(uVar9,uVar8,uVar8);
            DAT_00d33c = uVar9;
          }
          uVar9 = DAT_00d33c;
          v_tq_esp_lim_eng = uVar9;
        }
      }
    }
    else {
      uVar10 = v_tq_flags_a;
      v_tq_flags_a = uVar10 & 0xffbf;
      uVar10 = v_tq_flags_a;
      v_tq_flags_a = uVar10 & 0xfeff;
      DAT_00f410 = 0;
      DAT_00d33c = 0x7fff;
      v_tq_esp_lim_eng = 0x7fff;
    }
  }
  return;
}


/* ---- disassembly ----
0d7978  mov [-r0],r9
0d797a  mov [-r0],r8
0d797c  mov [-r0],r7
0d797e  mov [-r0],r6
0d7980  sub r0,#0x4
0d7982  mov r4,0xc946
0d7986  jb r4.0x9,0x0d798e
0d798a  jmpa cc_UC,0x0d815c
0d798e  LAB_0d798e: jnb 0xfdf4.0x3,0x0d7996
0d7992  jmpa cc_UC,0x0d7d72
0d7996  LAB_0d7996: mov r12,0xc8d6
0d799a  mov r13,r12
0d799c  ashr r13,#0xf
0d799e  mov r4,0xd354
0d79a2  mov r5,r4
0d79a4  ashr r5,#0xf
0d79a6  sub r12,r4
0d79a8  subc r13,r5
0d79aa  calls 0x098f22
0d79ae  mov 0xd350,r4
0d79b2  mov r12,#0x7aa4
0d79b6  mov r13,r4
0d79b8  add r13,#0x8000
0d79bc  calls 0x097dbc
0d79c0  mov [r0],r4
0d79c2  mov r12,0xd354
0d79c6  mov r13,0xc8d6
0d79ca  mov r14,r4
0d79cc  calls 0x0985e2
0d79d0  mov 0xd354,r4
0d79d4  mov r12,0xd352
0d79d8  mov r13,r4
0d79da  mov r14,0x18ea
0d79de  calls 0x0985e2
0d79e2  mov 0xd352,r4
0d79e6  movb RL4,0xe347
0d79ea  cmpb RL4,#0x64
0d79ee  jmpr cc_NE,0x0d7a54
0d79f0  movb RL5,#0x1
0d79f2  movb 0xe347,RL5
0d79f6  mov r12,0xd198
0d79fa  mov r13,0xd352
0d79fe  mov r14,#0x254d
0d7a02  calls 0x098924
0d7a06  mov 0xf70a,r4
0d7a0a  mov r12,#0x7a60
0d7a0e  movbz r13,0xe39e
0d7a12  mov r14,r4
0d7a14  add r14,#0x8000
0d7a18  calls 0x097a54
0d7a1c  movbz r4,RL4
0d7a1e  shl r4,#0x8
0d7a20  mov [r0],r4
0d7a22  mov r12,0xf70c
0d7a26  mov r13,r4
0d7a28  mov r14,0x18e0
0d7a2c  calls 0x098580
0d7a30  mov 0xf70c,r4
0d7a34  shr r4,#0x8
0d7a36  movb 0xf40f,RL4
0d7a3a  mov r12,#0x7a6c
0d7a3e  movbz r13,RL4
0d7a40  calls 0x09808a
0d7a44  mov r12,r4
0d7a46  mov r13,#0xffff
0d7a4a  calls 0x098c60
0d7a4e  mov 0xd348,r4
0d7a52  jmpr cc_UC,0x0d7a58
0d7a54  LAB_0d7a54: subb 0xe347,0xff1e
0d7a58  LAB_0d7a58: jb 0xfd2c.0x6,0x0d7a64
0d7a5c  mov r4,0xc94a
0d7a60  jnb r4.0x2,0x0d7a78
0d7a64  LAB_0d7a64: mov 0xd33a,0xff1e
0d7a68  movb 0xe341,0xff1c
0d7a6c  bclr 0xfd80.0x5
0d7a6e  mov r12,#0x0
0d7a70  calls 0x0d8168
0d7a74  jmpa cc_UC,0x0d7d72
0d7a78  LAB_0d7a78: mov r4,0xd474
0d7a7c  cmp r4,#0x0
0d7a7e  jmpr cc_NE,0x0d7a98
0d7a80  mov r5,0x20e8
0d7a84  mov 0xd33a,r5
0d7a88  movb 0xe341,0xff1c
0d7a8c  bclr 0xfd80.0x5
0d7a8e  mov r12,#0x0
0d7a90  calls 0x0d8168
0d7a94  jmpa cc_UC,0x0d7d72
0d7a98  LAB_0d7a98: mov r4,0xd198
0d7a9c  mov r5,#0x0
0d7a9e  mov r10,#0x93e0
0d7aa2  mov r11,#0x4
0d7aa4  calls 0x0df5ea
0d7aa8  mov r12,r4
0d7aaa  mov r13,r5
0d7aac  mov r14,0xe4f4
0d7ab0  calls 0x098980
0d7ab4  mov r6,r4
0d7ab6  mov r7,r5
0d7ab8  mov r12,r6
0d7aba  mov r13,r7
0d7abc  mov r14,0xd474
0d7ac0  calls 0x098980
0d7ac4  mov r6,r4
0d7ac6  mov r7,r5
0d7ac8  sub r4,#0x8db8
0d7acc  subc r5,#0x6
0d7ace  jmpr cc_ULE,0x0d7ada
0d7ad0  mov r4,#0x1f3
0d7ad4  mov 0xd344,r4
0d7ad8  jmpr cc_UC,0x0d7b48
0d7ada  LAB_0d7ada: mov r4,0xc946
0d7ade  jb r4.0xb,0x0d7b06
0d7ae2  jnb 0xfd8a.0xf,0x0d7b06
0d7ae6  mov r4,r6
0d7ae8  mov r5,r7
0d7aea  mov r10,#0x2710
0d7aee  mov r11,#0x0
0d7af0  calls 0x0df5ea
0d7af4  mov r12,r4
0d7af6  mov r13,r5
0d7af8  mov r14,0x1a18
0d7afc  calls 0x09888e
0d7b00  mov 0xd344,r4
0d7b04  jmpr cc_UC,0x0d7b24
0d7b06  LAB_0d7b06: mov r4,r6
0d7b08  mov r5,r7
0d7b0a  mov r10,#0x2710
0d7b0e  mov r11,#0x0
0d7b10  calls 0x0df5ea
0d7b14  mov r12,r4
0d7b16  mov r13,r5
0d7b18  mov r14,0xe4f2
0d7b1c  calls 0x09888e
0d7b20  mov 0xd344,r4
0d7b24  LAB_0d7b24: mov r4,0xd344
0d7b28  cmp r4,#0x1f3
0d7b2c  jmpr cc_C,0x0d7b38
0d7b2e  mov r5,#0x1f3
0d7b32  mov 0xd344,r5
0d7b36  jmpr cc_UC,0x0d7b48
0d7b38  LAB_0d7b38: mov r4,0xd344
0d7b3c  cmp r4,#0xa
0d7b40  jmpr cc_NC,0x0d7b48
0d7b42  mov r5,#0xa
0d7b44  mov 0xd344,r5
0d7b48  LAB_0d7b48: mov r4,0xd344
0d7b4c  cmp r4,0x1db6
0d7b50  jmpr cc_C,0x0d7b5c
0d7b52  mov r5,0x1db6
0d7b56  mov 0xd344,r5
0d7b5a  bclr 0xfd80.0x5
0d7b5c  LAB_0d7b5c: mov r4,0xd344
0d7b60  cmp r4,0x1dc8
0d7b64  jmpr cc_UGT,0x0d7b70
0d7b66  mov r5,0x1dc8
0d7b6a  mov 0xd344,r5
0d7b6e  bclr 0xfd80.0x5
0d7b70  LAB_0d7b70: mov r12,#0x7a74
0d7b74  mov r13,0xd33a
0d7b78  calls 0x097dbc
0d7b7c  mov [r0],r4
0d7b7e  mov r12,0xd346
0d7b82  mov r13,0xd344
0d7b86  mov r14,r4
0d7b88  calls 0x098580
0d7b8c  mov 0xd346,r4
0d7b90  movb RL4,0xe39e
0d7b94  cmpb RL4,0x1a80
0d7b98  jmpr cc_UGT,0x0d7bb2
0d7b9a  mov r4,0x20e8
0d7b9e  mov 0xd33a,r4
0d7ba2  movb 0xe341,0xff1c
0d7ba6  bclr 0xfd80.0x5
0d7ba8  mov r12,#0x0
0d7baa  calls 0x0d8168
0d7bae  jmpa cc_UC,0x0d7d72
0d7bb2  LAB_0d7bb2: mov r4,0xd346
0d7bb6  cmp r4,0x1dc0
0d7bba  jmpr cc_C,0x0d7bee
0d7bbc  cmp r4,0x1db6
0d7bc0  jmpr cc_NC,0x0d7bee
0d7bc2  mov r12,#0x1
0d7bc4  calls 0x0d8168
0d7bc8  movb RL4,0xe342
0d7bcc  cmpb RL4,0x1dae
0d7bd0  jmpr cc_C,0x0d7be6
0d7bd2  mov r4,0x20e8
0d7bd6  mov 0xd33a,r4
0d7bda  bclr 0xfd80.0x5
0d7bdc  movb RL4,#0x1
0d7bde  movb 0xe341,RL4
0d7be2  jmpa cc_UC,0x0d7d4c
0d7be6  LAB_0d7be6: subb 0xe342,0xff1e
0d7bea  jmpa cc_UC,0x0d7d4c
0d7bee  LAB_0d7bee: movb 0xe342,0xff1c
0d7bf2  mov r4,0xd346
0d7bf6  cmp r4,0x1dc2
0d7bfa  jmpr cc_C,0x0d7c44
0d7bfc  cmp r4,0x1db8
0d7c00  jmpr cc_NC,0x0d7c44
0d7c02  mov r12,#0x2
0d7c04  calls 0x0d8168
0d7c08  movb RL4,0xe343
0d7c0c  cmpb RL4,0x1daf
0d7c10  jmpr cc_C,0x0d7c26
0d7c12  mov r4,0x20ea
0d7c16  mov 0xd33a,r4
0d7c1a  bclr 0xfd80.0x5
0d7c1c  movb RL4,#0x2
0d7c1e  movb 0xe341,RL4
0d7c22  jmpa cc_UC,0x0d7d4c
0d7c26  LAB_0d7c26: subb 0xe343,0xff1e
0d7c2a  mov r4,0xd346
0d7c2e  cmp r4,0x1dc0
0d7c32  jmpa cc_NC,0x0d7d4c
0d7c36  bset 0xfd80.0x5
0d7c38  movb 0xe341,0xff1c
0d7c3c  mov 0xd33a,r4
0d7c40  jmpa cc_UC,0x0d7d4c
0d7c44  LAB_0d7c44: movb 0xe343,0xff1c
0d7c48  mov r4,0xd346
0d7c4c  cmp r4,0x1dc4
0d7c50  jmpr cc_C,0x0d7c94
0d7c52  cmp r4,0x1dba
0d7c56  jmpr cc_NC,0x0d7c94
0d7c58  mov r12,#0x3
0d7c5a  calls 0x0d8168
0d7c5e  movb RL4,0xe344
0d7c62  cmpb RL4,0x1db0
0d7c66  jmpr cc_C,0x0d7c7a
0d7c68  mov r4,0x20ec
0d7c6c  mov 0xd33a,r4
0d7c70  bclr 0xfd80.0x5
0d7c72  movb RL4,#0x3
0d7c74  movb 0xe341,RL4
0d7c78  jmpr cc_UC,0x0d7d4c
0d7c7a  LAB_0d7c7a: subb 0xe344,0xff1e
0d7c7e  mov r4,0xd346
0d7c82  cmp r4,0x1dc0
0d7c86  jmpr cc_NC,0x0d7d4c
0d7c88  bset 0xfd80.0x5
0d7c8a  movb 0xe341,0xff1c
0d7c8e  mov 0xd33a,r4
0d7c92  jmpr cc_UC,0x0d7d4c
0d7c94  LAB_0d7c94: movb 0xe344,0xff1c
0d7c98  mov r4,0xd346
0d7c9c  cmp r4,0x1dc6
0d7ca0  jmpr cc_C,0x0d7ce4
0d7ca2  cmp r4,0x1dbc
0d7ca6  jmpr cc_NC,0x0d7ce4
0d7ca8  mov r12,#0x4
0d7caa  calls 0x0d8168
0d7cae  movb RL4,0xe345
0d7cb2  cmpb RL4,0x1db1
0d7cb6  jmpr cc_C,0x0d7cca
0d7cb8  mov r4,0x20ee
0d7cbc  mov 0xd33a,r4
0d7cc0  bclr 0xfd80.0x5
0d7cc2  movb RL4,#0x4
0d7cc4  movb 0xe341,RL4
0d7cc8  jmpr cc_UC,0x0d7d4c
0d7cca  LAB_0d7cca: subb 0xe345,0xff1e
0d7cce  mov r4,0xd346
0d7cd2  cmp r4,0x1dc0
0d7cd6  jmpr cc_NC,0x0d7d4c
0d7cd8  bset 0xfd80.0x5
0d7cda  movb 0xe341,0xff1c
0d7cde  mov 0xd33a,r4
0d7ce2  jmpr cc_UC,0x0d7d4c
0d7ce4  LAB_0d7ce4: movb 0xe345,0xff1c
0d7ce8  mov r4,0xd346
0d7cec  cmp r4,0x1dc8
0d7cf0  jmpr cc_ULE,0x0d7d34
0d7cf2  cmp r4,0x1dbe
0d7cf6  jmpr cc_NC,0x0d7d34
0d7cf8  mov r12,#0x5
0d7cfa  calls 0x0d8168
0d7cfe  movb RL4,0xe346
0d7d02  cmpb RL4,0x1db2
0d7d06  jmpr cc_C,0x0d7d1a
0d7d08  mov r4,0x20f0
0d7d0c  mov 0xd33a,r4
0d7d10  bclr 0xfd80.0x5
0d7d12  movb RL4,#0x5
0d7d14  movb 0xe341,RL4
0d7d18  jmpr cc_UC,0x0d7d4c
0d7d1a  LAB_0d7d1a: subb 0xe346,0xff1e
0d7d1e  mov r4,0xd346
0d7d22  cmp r4,0x1dc0
0d7d26  jmpr cc_NC,0x0d7d4c
0d7d28  bset 0xfd80.0x5
0d7d2a  movb 0xe341,0xff1c
0d7d2e  mov 0xd33a,r4
0d7d32  jmpr cc_UC,0x0d7d4c
0d7d34  LAB_0d7d34: movb 0xe346,0xff1c
0d7d38  mov r4,0xd346
0d7d3c  cmp r4,0x1dc0
0d7d40  jmpr cc_NC,0x0d7d4c
0d7d42  bset 0xfd80.0x5
0d7d44  movb 0xe341,0xff1c
0d7d48  mov 0xd33a,r4
0d7d4c  LAB_0d7d4c: mov r4,0xd346
0d7d50  cmp r4,0x20f0
0d7d54  jmpr cc_NC,0x0d7d60
0d7d56  mov r5,0x20f0
0d7d5a  mov 0xd33a,r5
0d7d5e  jmpr cc_UC,0x0d7d72
0d7d60  LAB_0d7d60: mov r4,0xd346
0d7d64  cmp r4,0x20e8
0d7d68  jmpr cc_ULE,0x0d7d72
0d7d6a  mov r5,0x20e8
0d7d6e  mov 0xd33a,r5
0d7d72  LAB_0d7d72: movb RL4,0x22cc
0d7d76  cmpb RL4,#0x0
0d7d78  jmpr cc_EQ,0x0d7d82
0d7d7a  mov 0xd340,0xff1c
0d7d7e  jmpa cc_UC,0x0d7e6e
0d7d82  LAB_0d7d82: jnb 0xfdf4.0x3,0x0d7d9c
0d7d86  mov r4,0xd35c
0d7d8a  cmp r4,#0x0
0d7d8c  jmpr cc_SLE,0x0d7d96
0d7d8e  neg r4
0d7d90  mov 0xd340,r4
0d7d94  jmpr cc_UC,0x0d7e6e
0d7d96  LAB_0d7d96: mov 0xd340,0xff1c
0d7d9a  jmpr cc_UC,0x0d7e6e
0d7d9c  LAB_0d7d9c: mov r12,#0x7a98
0d7da0  mov r13,0xd198
0d7da4  mov r14,0xd354
0d7da8  add r14,#0x8000
0d7dac  calls 0x09778e
0d7db0  mov [r0],r4
0d7db2  movb RL4,0xe341
0d7db6  cmpb RL4,#0x10
0d7dba  jmpr cc_NE,0x0d7dce
0d7dbc  mov r6,[r0]
0d7dbe  mov r4,0x1a02
0d7dc2  mulu r6,r4
0d7dc4  mov r7,0xfe0c
0d7dc8  mov r6,0xfe0e
0d7dcc  jmpr cc_UC,0x0d7de8
0d7dce  LAB_0d7dce: mov r12,#0x7a90
0d7dd2  mov r13,0xd33a
0d7dd6  calls 0x097dbc
0d7dda  mov r6,r4
0d7ddc  mov r4,[r0]
0d7dde  mulu r6,r4
0d7de0  mov r7,0xfe0c
0d7de4  mov r6,0xfe0e
0d7de8  LAB_0d7de8: cmp r7,#0x4000
0d7dec  jmpr cc_NE,0x0d7df0
0d7dee  cmp r6,#0x0
0d7df0  LAB_0d7df0: jmpr cc_C,0x0d7df8
0d7df2  mov 0xd34c,0xff1e
0d7df6  jmpr cc_UC,0x0d7e0a
0d7df8  LAB_0d7df8: mov r4,r6
0d7dfa  mov r5,r7
0d7dfc  mov r2,r5
0d7dfe  shr r4,#0xe
0d7e00  shr r5,#0xe
0d7e02  shl r2,#0x2
0d7e04  or r4,r2
0d7e06  mov 0xd34c,r4
0d7e0a  LAB_0d7e0a: mov r6,0xd34c
0d7e0e  mov r4,0xd348
0d7e12  mulu r6,r4
0d7e14  mov r7,0xfe0c
0d7e18  mov r6,0xfe0e
0d7e1c  mov r4,r6
0d7e1e  mov r5,r7
0d7e20  mov r4,r5
0d7e22  mov r5,0xff1c
0d7e26  mov 0xd34e,r4
0d7e2a  mov r12,0xd354
0d7e2e  mov r13,#0xffff
0d7e32  sub r13,0xd34e
0d7e36  calls 0x098cfc
0d7e3a  mov 0xd34a,r4
0d7e3e  mov r12,0xd342
0d7e42  mov r13,r4
0d7e44  mov r14,0x18e4
0d7e48  calls 0x0985e2
0d7e4c  mov 0xd342,r4
0d7e50  cmp r4,#0x0
0d7e52  jmpr cc_SGE,0x0d7e58
0d7e54  mov 0xd342,0xff1c
0d7e58  LAB_0d7e58: mov r4,0xd342
0d7e5c  cmp r4,#0x0
0d7e5e  jmpr cc_EQ,0x0d7e6a
0d7e60  cpl r4
0d7e62  add r4,#0x1
0d7e64  mov 0xd340,r4
0d7e68  jmpr cc_UC,0x0d7e6e
0d7e6a  LAB_0d7e6a: mov 0xd340,0xff1c
0d7e6e  LAB_0d7e6e: jb 0xfd30.0x8,0x0d7e92
0d7e72  jb 0xfd30.0x9,0x0d7e92
0d7e76  jb 0xfd2c.0x6,0x0d7e92
0d7e7a  jb 0xfd3a.0x8,0x0d7e92
0d7e7e  jb 0xfdf4.0x8,0x0d7e92
0d7e82  jb 0xfdf4.0xc,0x0d7e92
0d7e86  jnb 0xfdfe.0x7,0x0d7e8e
0d7e8a  jb 0xfdfe.0x8,0x0d7e92
0d7e8e  LAB_0d7e8e: jnb 0xfd92.0xe,0x0d7e96
0d7e92  LAB_0d7e92: bset 0xfd80.0x7
0d7e94  jmpr cc_UC,0x0d7e98
0d7e96  LAB_0d7e96: bclr 0xfd80.0x7
0d7e98  LAB_0d7e98: mov r4,0xc95e
0d7e9c  cmp r4,#0xfffe
0d7ea0  jmpa cc_NC,0x0d8144
0d7ea4  jnb 0xfd80.0x7,0x0d7eac
0d7ea8  jmpa cc_UC,0x0d80dc
0d7eac  LAB_0d7eac: mov r5,0xc948
0d7eb0  jb r5.0x8,0x0d7eb8
0d7eb4  jmpa cc_UC,0x0d80dc
0d7eb8  LAB_0d7eb8: mov r2,0xc948
0d7ebc  jb r2.0x9,0x0d7ec4
0d7ec0  jmpa cc_UC,0x0d80dc
0d7ec4  LAB_0d7ec4: mov r3,0xc964
0d7ec8  cmp r3,#0xffff
0d7ecc  jmpa cc_NC,0x0d80dc
0d7ed0  bset 0xfd80.0x6
0d7ed2  bclr 0xfd80.0x8
0d7ed4  movb 0xf410,0xff1c
0d7ed8  mov r12,0xd340
0d7edc  mov r13,r12
0d7ede  ashr r13,#0xf
0d7ee0  mov r14,0xd376
0d7ee4  mov r15,r14
0d7ee6  ashr r15,#0xf
0d7ee8  calls 0x098480
0d7eec  mov [-r0],r4
0d7eee  mov [-r0],r5
0d7ef0  mov r12,0xc95e
0d7ef4  mov r13,#0x2710
0d7ef8  calls 0x098ffa
0d7efc  mov r2,#0xc80
0d7f00  mul r4,r2
0d7f02  mov r5,0xfe0c
0d7f06  mov r4,0xfe0e
0d7f0a  mov r2,0xc964
0d7f0e  mov r3,r2
0d7f10  ashr r3,#0xf
0d7f12  mov r10,r2
0d7f14  mov r11,r3
0d7f16  calls 0x0df60a
0d7f1a  mov r12,r4
0d7f1c  mov r13,r5
0d7f1e  mov r15,[r0+]
0d7f20  mov r14,[r0+]
0d7f22  calls 0x0990ec
0d7f26  mov r8,r4
0d7f28  mov r9,r5
0d7f2a  cmp r9,#0x0
0d7f2c  jmpr cc_SGT,0x0d7f3a
0d7f2e  jmpr cc_SLT,0x0d7f34
0d7f30  cmp r8,#0x0
0d7f32  jmpr cc_NC,0x0d7f3a
0d7f34  LAB_0d7f34: mov 0xd33e,0xff1c
0d7f38  jmpr cc_UC,0x0d7f56
0d7f3a  LAB_0d7f3a: cmp r9,#0x0
0d7f3c  jmpr cc_SLT,0x0d7f50
0d7f3e  jmpr cc_SGT,0x0d7f46
0d7f40  cmp r8,#0x7fff
0d7f44  jmpr cc_ULE,0x0d7f50
0d7f46  LAB_0d7f46: mov r4,#0x7fff
0d7f4a  mov 0xd33e,r4
0d7f4e  jmpr cc_UC,0x0d7f56
0d7f50  LAB_0d7f50: mov r4,r8
0d7f52  mov 0xd33e,r4
0d7f56  LAB_0d7f56: mov r12,0xd3bc
0d7f5a  mov r13,0xd01e
0d7f5e  calls 0x098ba0
0d7f62  mov [r0+#0x2],r4
0d7f66  mov r12,r4
0d7f68  mov r13,0xcb0e
0d7f6c  calls 0x098ba0
0d7f70  mov [r0+#0x2],r4
0d7f74  mov r12,r4
0d7f76  mov r13,0xd376
0d7f7a  calls 0x0984b2
0d7f7e  mov 0xf70e,r4
0d7f82  mov r5,r4
0d7f84  ashr r5,#0xf
0d7f86  mov r12,r4
0d7f88  mov r13,r5
0d7f8a  mov r4,0xd340
0d7f8e  mov r5,r4
0d7f90  ashr r5,#0xf
0d7f92  add r12,r4
0d7f94  addc r13,r5
0d7f96  mov r14,0xc964
0d7f9a  calls 0x098d44
0d7f9e  mov r10,#0xc80
0d7fa2  mov r11,#0x0
0d7fa4  calls 0x0df60a
0d7fa8  mov r8,r4
0d7faa  mov r9,r5
0d7fac  add r8,#0x200
0d7fb0  addc r9,#0x0
0d7fb2  cmp r9,#0x0
0d7fb4  jmpr cc_SLT,0x0d7fc4
0d7fb6  jmpr cc_SGT,0x0d7fbe
0d7fb8  cmp r8,#0xffff
0d7fbc  jmpr cc_C,0x0d7fc4
0d7fbe  LAB_0d7fbe: mov 0xf710,0xff1e
0d7fc2  jmpr cc_UC,0x0d7fda
0d7fc4  LAB_0d7fc4: cmp r9,#0x0
0d7fc6  jmpr cc_SGT,0x0d7fd4
0d7fc8  jmpr cc_SLT,0x0d7fce
0d7fca  cmp r8,#0x0
0d7fcc  jmpr cc_UGT,0x0d7fd4
0d7fce  LAB_0d7fce: mov 0xf710,0xff1c
0d7fd2  jmpr cc_UC,0x0d7fda
0d7fd4  LAB_0d7fd4: mov r4,r8
0d7fd6  mov 0xf710,r4
0d7fda  LAB_0d7fda: mov r12,0xf710
0d7fde  mov r13,#0x0
0d7fe0  mov r14,0xc95e
0d7fe4  mov r15,#0x0
0d7fe6  calls 0x0990ec
0d7fea  mov r8,r4
0d7fec  mov r9,r5
0d7fee  add r8,#0x2710
0d7ff2  addc r9,#0x0
0d7ff4  cmp r9,#0x0
0d7ff6  jmpr cc_SGT,0x0d8004
0d7ff8  jmpr cc_SLT,0x0d7ffe
0d7ffa  cmp r8,#0x0
0d7ffc  jmpr cc_NC,0x0d8004
0d7ffe  LAB_0d7ffe: mov 0xf712,0xff1c
0d8002  jmpr cc_UC,0x0d801c
0d8004  LAB_0d8004: cmp r9,#0x0
0d8006  jmpr cc_SLT,0x0d8016
0d8008  jmpr cc_SGT,0x0d8010
0d800a  cmp r8,#0xffff
0d800e  jmpr cc_ULE,0x0d8016
0d8010  LAB_0d8010: mov 0xf712,0xff1e
0d8014  jmpr cc_UC,0x0d801c
0d8016  LAB_0d8016: mov r4,r8
0d8018  mov 0xf712,r4
0d801c  LAB_0d801c: mov r12,#0x7a84
0d8020  mov r13,0xf712
0d8024  movbz r14,0xe2c0
0d8028  calls 0x097c9a
0d802c  mov r5,#0x0
0d802e  mov r6,0xc95e
0d8032  mov r7,#0x0
0d8034  add r6,r4
0d8036  addc r7,r5
0d8038  mov r12,r6
0d803a  mov r13,r7
0d803c  mov r14,#0x2710
0d8040  mov r15,#0x0
0d8042  calls 0x09907a
0d8046  mov r6,r4
0d8048  mov r7,r5
0d804a  cmp r7,#0x0
0d804c  jmpr cc_NE,0x0d8052
0d804e  cmp r6,#0xffff
0d8052  LAB_0d8052: jmpr cc_C,0x0d805a
0d8054  mov 0xf714,0xff1e
0d8058  jmpr cc_UC,0x0d8060
0d805a  LAB_0d805a: mov r4,r6
0d805c  mov 0xf714,r4
0d8060  LAB_0d8060: mov r12,0xd340
0d8064  mov r13,r12
0d8066  ashr r13,#0xf
0d8068  mov r14,0xd376
0d806c  mov r15,r14
0d806e  ashr r15,#0xf
0d8070  calls 0x098480
0d8074  mov [-r0],r4
0d8076  mov [-r0],r5
0d8078  mov r12,0xf714
0d807c  mov r13,#0x0
0d807e  mov r14,#0x200
0d8082  mov r15,#0x0
0d8084  calls 0x0990ec
0d8088  mov r12,r4
0d808a  mov r13,r5
0d808c  mov r14,#0xc80
0d8090  calls 0x098d44
0d8094  mov r10,0xc964
0d8098  mov r11,#0x0
0d809a  calls 0x0df60a
0d809e  mov r12,r4
0d80a0  mov r13,r5
0d80a2  mov r15,[r0+]
0d80a4  mov r14,[r0+]
0d80a6  calls 0x0990ec
0d80aa  mov r8,r4
0d80ac  mov r9,r5
0d80ae  cmp r9,#0x0
0d80b0  jmpr cc_SGT,0x0d80be
0d80b2  jmpr cc_SLT,0x0d80b8
0d80b4  cmp r8,#0x0
0d80b6  jmpr cc_NC,0x0d80be
0d80b8  LAB_0d80b8: mov 0xd33c,0xff1c
0d80bc  jmpr cc_UC,0x0d815c
0d80be  LAB_0d80be: cmp r9,#0x0
0d80c0  jmpr cc_SLT,0x0d80d4
0d80c2  jmpr cc_SGT,0x0d80ca
0d80c4  cmp r8,#0x7fff
0d80c8  jmpr cc_ULE,0x0d80d4
0d80ca  LAB_0d80ca: mov r4,#0x7fff
0d80ce  mov 0xd33c,r4
0d80d2  jmpr cc_UC,0x0d815c
0d80d4  LAB_0d80d4: mov r4,r8
0d80d6  mov 0xd33c,r4
0d80da  jmpr cc_UC,0x0d815c
0d80dc  LAB_0d80dc: bclr 0xfd80.0x6
0d80de  bset 0xfd80.0x8
0d80e0  movbz r12,0xf410
0d80e4  mov r13,#0x1
0d80e6  calls 0x09853e
0d80ea  movb 0xf410,RL4
0d80ee  cmpb RL4,0x1e33
0d80f2  jmpr cc_C,0x0d815c
0d80f4  movb RL5,0x1e33
0d80f8  movb 0xf410,RL5
0d80fc  mov r12,0x20cc
0d8100  mov r13,0xd466
0d8104  calls 0x098570
0d8108  mov [r0+#0x2],r4
0d810c  cmp r4,0xd33c
0d8110  jmpr cc_SLE,0x0d8132
0d8112  mov r12,#0x7a7c
0d8116  mov r13,0xc964
0d811a  calls 0x097dbc
0d811e  mov [r0+#0x2],r4
0d8122  mov r12,0xd33c
0d8126  mov r13,r4
0d8128  calls 0x0984b2
0d812c  mov 0xd33c,r4
0d8130  jmpr cc_UC,0x0d813a
0d8132  LAB_0d8132: mov r4,#0x7fff
0d8136  mov 0xd33c,r4
0d813a  LAB_0d813a: mov r4,0xd33c
0d813e  mov 0xd33e,r4
0d8142  jmpr cc_UC,0x0d815c
0d8144  LAB_0d8144: bclr 0xfd80.0x6
0d8146  bclr 0xfd80.0x8
0d8148  movb 0xf410,0xff1c
0d814c  mov r4,#0x7fff
0d8150  mov 0xd33c,r4
0d8154  mov r5,#0x7fff
0d8158  mov 0xd33e,r5
0d815c  LAB_0d815c: add r0,#0x4
0d815e  mov r6,[r0+]
0d8160  mov r7,[r0+]
0d8162  mov r8,[r0+]
0d8164  mov r9,[r0+]
0d8166  rets
*/
