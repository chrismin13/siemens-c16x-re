// fuel_transient_comp @ 0dc790  (1306 bytes)

/* segment (via 0d3ca2): 7-state wall-film transient fuel compensation SM (0xE3A4=0..6);
   orchestrates delta calc (0dcd2e/ce), idle/tip-out check (0dce70), gain/decay lookup
   (0dcf12/0dd248), async filter (0dd5e8), wall-film integrator (0dd620) */

void fuel_transient_comp(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  undefined2 uVar7;
  
  uVar6 = v_fuel_tc_flags;
  if (((uVar6 & 0x10) != 0) &&
     (((cVar3 = DAT_00e3a7, cVar3 != '\0' || (cVar3 = DAT_00e3a8, cVar3 != '\0')) ||
      (cVar3 = DAT_00e3a9, cVar3 != '\0')))) {
    cVar3 = DAT_00e3a7;
    if (cVar3 != '\0') {
      DAT_00e3a7 = cVar3 + -1;
    }
    cVar3 = DAT_00e3a8;
    if (cVar3 != '\0') {
      DAT_00e3a8 = cVar3 + -1;
    }
    cVar3 = DAT_00e3a9;
    if (cVar3 != '\0') {
      DAT_00e3a9 = cVar3 + -1;
    }
  }
  uVar1 = v_fuel_tc_state;
  switch(uVar1) {
  case 0:
    uVar6 = v_crk_sync_flags;
    if ((uVar6 & 0x100) != 0) {
      v_fuel_tc_state = 1;
    }
    fuel_tc_ect_params();
    break;
  case 1:
    uVar6 = v_rpm_u16;
    if (DAT_0f1d24 < uVar6) {
      v_fuel_tc_state = 6;
    }
    else {
      uVar6 = v_eng_state_flags;
      if ((uVar6 & 0x2000) == 0) {
        uVar6 = v_eng_state_flags;
        if (((uVar6 & 0x800) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x1000) == 0)) {
          uVar6 = v_vss_tc_flags;
          if ((uVar6 & 0x1000) != 0) {
            uVar1 = v_ect;
            uVar6 = lib_map1d_u16_x8(0x7ba2,uVar1);
            sVar4 = v_fuel_tc_corr;
            if (sVar4 < 0) {
              uVar5 = 0;
            }
            else {
              uVar5 = v_fuel_tc_corr;
            }
            if (uVar5 <= uVar6) {
              uVar6 = v_fuel_tc_flags;
              v_fuel_tc_flags = uVar6 | 8;
              v_fuel_tc_state = 3;
            }
          }
        }
        else {
          v_fuel_tc_state = 4;
        }
      }
      else {
        v_fuel_tc_state = 5;
      }
    }
    break;
  case 2:
    uVar6 = v_rpm_u16;
    if (DAT_0f1d24 < uVar6) {
      v_fuel_tc_state = 6;
    }
    else {
      uVar6 = v_eng_state_flags;
      if (((uVar6 & 0x800) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x1000) == 0)) {
        uVar6 = v_eng_state_flags;
        if (((uVar6 & 0x2000) == 0) && (uVar6 = v_baro_hist_flags, (uVar6 & 0x400) == 0)) {
          uVar6 = v_vss_tc_flags;
          if ((uVar6 & 0x1000) != 0) {
            uVar1 = v_ect;
            uVar6 = lib_map1d_u16_x8(0x7ba2,uVar1);
            sVar4 = v_fuel_tc_corr;
            if (sVar4 < 0) {
              uVar5 = 0;
            }
            else {
              uVar5 = v_fuel_tc_corr;
            }
            if (uVar5 <= uVar6) {
              uVar6 = v_fuel_tc_flags;
              v_fuel_tc_flags = uVar6 | 8;
              v_fuel_tc_state = 3;
            }
          }
        }
        else {
          uVar7 = DAT_00d498;
          uVar6 = lib_mul_u16_u8_shr8(uVar7,DAT_0f1be2);
          v_fuel_tc_delta = uVar6;
          if (uVar6 < 0x8000) {
            sVar4 = v_fuel_tc_delta;
          }
          else {
            sVar4 = 0x7fff;
          }
          v_fuel_tc_delta = -sVar4;
          uVar6 = v_vss_tc_flags;
          v_vss_tc_flags = uVar6 & 0xefff;
          uVar6 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar6 | 2;
          v_fuel_tc_state = 5;
        }
      }
      else {
        uVar6 = v_vss_tc_flags;
        v_vss_tc_flags = uVar6 & 0xefff;
        v_fuel_tc_state = 4;
      }
    }
    break;
  case 3:
    uVar6 = v_rpm_u16;
    if (DAT_0f1d24 < uVar6) {
      v_fuel_tc_state = 6;
    }
    else {
      uVar6 = v_eng_state_flags;
      if (((uVar6 & 0x800) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x1000) == 0)) {
        uVar6 = v_eng_state_flags;
        if (((uVar6 & 0x2000) != 0) || (uVar6 = v_baro_hist_flags, (uVar6 & 0x400) != 0)) {
          uVar7 = DAT_00d498;
          uVar6 = lib_mul_u16_u8_shr8(uVar7,DAT_0f1be2);
          v_fuel_tc_delta = uVar6;
          if (uVar6 < 0x8000) {
            sVar4 = v_fuel_tc_delta;
          }
          else {
            sVar4 = 0x7fff;
          }
          v_fuel_tc_delta = -sVar4;
          uVar6 = v_fuel_tc_flags;
          v_fuel_tc_flags = uVar6 | 2;
          v_fuel_tc_state = 5;
          uVar6 = v_vss_tc_flags;
          v_vss_tc_flags = uVar6 & 0xefff;
        }
      }
      else {
        v_fuel_tc_state = 4;
        uVar6 = v_vss_tc_flags;
        v_vss_tc_flags = uVar6 & 0xefff;
      }
    }
    break;
  case 4:
    uVar6 = v_rpm_u16;
    if (DAT_0f1d24 < uVar6) {
      v_fuel_tc_state = 6;
    }
    else {
      uVar6 = v_eng_state_flags;
      if (((uVar6 & 0x2000) == 0) && (uVar6 = v_baro_hist_flags, (uVar6 & 0x400) == 0)) {
        uVar6 = v_vss_tc_flags;
        if ((uVar6 & 0x1000) != 0) {
          uVar1 = v_ect;
          uVar6 = lib_map1d_u16_x8(0x7ba2,uVar1);
          sVar4 = v_fuel_tc_corr;
          if (sVar4 < 0) {
            uVar5 = 0;
          }
          else {
            uVar5 = v_fuel_tc_corr;
          }
          if (uVar6 < uVar5) {
            v_fuel_tc_state = 2;
          }
          else {
            uVar6 = v_fuel_tc_flags;
            v_fuel_tc_flags = uVar6 | 8;
            v_fuel_tc_state = 3;
          }
        }
      }
      else {
        uVar7 = DAT_00d498;
        uVar6 = lib_mul_u16_u8_shr8(uVar7,DAT_0f1be2);
        v_fuel_tc_delta = uVar6;
        if (uVar6 < 0x8000) {
          sVar4 = v_fuel_tc_delta;
        }
        else {
          sVar4 = 0x7fff;
        }
        v_fuel_tc_delta = -sVar4;
        uVar6 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar6 | 2;
        v_fuel_tc_state = 5;
      }
    }
    break;
  case 5:
    uVar6 = v_rpm_u16;
    if (DAT_0f1d24 < uVar6) {
      v_fuel_tc_state = 6;
    }
    else {
      uVar6 = v_eng_state_flags;
      if (((uVar6 & 0x2000) == 0) && (uVar6 = v_baro_hist_flags, (uVar6 & 0x400) == 0)) {
        DAT_00e3a9 = DAT_0f1b29;
        uVar7 = DAT_00d498;
        uVar6 = lib_mul_u16_u8_shr8(uVar7,DAT_0f1be3);
        v_fuel_tc_delta = uVar6;
        if (uVar6 < 0x8000) {
          uVar7 = v_fuel_tc_delta;
        }
        else {
          uVar7 = 0x7fff;
        }
        v_fuel_tc_delta = uVar7;
        v_fuel_tc_state = 4;
      }
    }
    break;
  case 6:
    uVar6 = v_rpm_u16;
    if ((DAT_0f1d24 < uVar6) && (sVar4 = v_fuel_tc_corr, sVar4 == 0)) {
      v_fuel_tc_state = 7;
    }
    else {
      uVar6 = v_rpm_u16;
      if (uVar6 < DAT_0f1d26) {
        v_fuel_tc_state = 0;
        fuel_tc_state_zero();
      }
    }
    break;
  case 7:
    uVar6 = v_rpm_u16;
    if (uVar6 < DAT_0f1d26) {
      v_fuel_tc_state = 0;
      fuel_tc_state_zero();
    }
    break;
  default:
    v_fuel_tc_state = 0;
    fuel_tc_state_zero();
  }
  uVar1 = v_rpm_u8;
  lib_axis_set_a_u8(0x13b8,0x3d,uVar1);
  uVar1 = v_ect;
  lib_axis_set_b_u8(0x1607,0x3d,uVar1);
  uVar1 = v_fuel_tc_state;
  switch(uVar1) {
  case 0:
    break;
  case 1:
    fuel_tc_load_delta();
    fuel_tc_cam_delta();
    fuel_tc_idle_detect();
    fuel_tc_params_lookup(2);
    fuel_tc_cam_params_lookup(2,1);
    v_fuel_tc_async = 0;
    DAT_00d494 = 0;
    fuel_tc_wallfilm_integrate();
    break;
  case 2:
    v_fuel_tc_delta = 0;
    DAT_00d494 = 0;
    fuel_tc_cam_delta();
    fuel_tc_idle_detect();
    fuel_tc_params_lookup(0);
    fuel_tc_cam_params_lookup(2,2);
    fuel_tc_async_filter();
    fuel_tc_wallfilm_integrate();
    break;
  case 3:
    DAT_00d494 = 0;
    fuel_tc_load_delta();
    fuel_tc_cam_delta();
    fuel_tc_idle_detect();
    fuel_tc_params_lookup(0);
    uVar6 = v_fuel_tc_flags;
    if ((uVar6 & 0x200) == 0) {
      fuel_tc_cam_params_lookup(0,1);
    }
    else {
      fuel_tc_cam_params_lookup(0,0);
    }
    fuel_tc_async_filter();
    fuel_tc_wallfilm_integrate();
    break;
  case 4:
    uVar6 = v_eng_state_flags;
    if ((uVar6 & 0x800) != 0) {
      uVar6 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar6 | 4;
    }
    fuel_tc_load_delta();
    fuel_tc_cam_delta();
    fuel_tc_idle_detect();
    cVar3 = DAT_00e3a9;
    if ((cVar3 == '\0') && (sVar4 = v_fuel_tc_delta, 0 < sVar4)) {
      uVar6 = v_lam_bank1_struct;
      if ((uVar6 & 1) == 0) {
        DAT_00d494 = 0;
      }
      else {
        uVar7 = v_lam_pi_out;
        uVar2 = DAT_00ce30;
        uVar7 = lib_sub_sat_s16(uVar7,uVar2);
        DAT_00d494 = uVar7;
      }
    }
    else {
      DAT_00d494 = 0;
    }
    uVar6 = v_vss_tc_flags;
    if ((uVar6 & 0x2000) == 0) {
      uVar6 = v_eng_state_flags;
      if ((uVar6 & 0x1000) == 0) {
        fuel_tc_params_lookup(1);
      }
      else {
        fuel_tc_params_lookup(2);
      }
    }
    else {
      fuel_tc_params_lookup(2);
    }
    uVar6 = v_fuel_tc_flags;
    if ((uVar6 & 0x80) == 0) {
      uVar6 = v_eng_state_flags;
      if ((uVar6 & 0x1000) == 0) {
        fuel_tc_cam_params_lookup(1,2);
      }
      else {
        fuel_tc_cam_params_lookup(2,2);
      }
    }
    else {
      fuel_tc_cam_params_lookup(2,2);
    }
    fuel_tc_async_filter();
    fuel_tc_wallfilm_integrate();
    break;
  case 5:
    v_fuel_tc_delta = 0;
    DAT_00d494 = 0;
    fuel_tc_cam_delta();
    fuel_tc_idle_detect();
    fuel_tc_params_lookup(2);
    uVar6 = v_fuel_tc_flags;
    if ((uVar6 & 2) == 0) {
      v_fuel_tc_delta = 0;
    }
    else {
      uVar6 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar6 & 0xfffd;
    }
    fuel_tc_cam_params_lookup(2,2);
    fuel_tc_async_filter();
    fuel_tc_wallfilm_integrate();
    break;
  case 6:
    v_fuel_tc_delta = 0;
    DAT_00d4a0 = 0;
    DAT_00d4a8 = 0;
    DAT_00d494 = 0;
    DAT_00d494 = 0;
    fuel_tc_idle_detect();
    fuel_tc_params_lookup(2);
    fuel_tc_cam_params_lookup(2,2);
    fuel_tc_async_filter();
    fuel_tc_wallfilm_integrate();
    break;
  case 7:
    v_fuel_tc_corr = 0;
    break;
  default:
    v_fuel_tc_state = 0;
  }
  uVar7 = v_fuel_mass_base;
  DAT_00d498 = uVar7;
  uVar1 = v_cam_in_angle_act;
  DAT_00e3b1 = uVar1;
  uVar1 = v_cam_ex_angle_act;
  DAT_00e3b4 = uVar1;
  uVar6 = v_fuel_tc_flags;
  uVar5 = v_fuel_tc_flags;
  v_fuel_tc_flags = uVar5 & 0xffef | ((uVar6 & 0x10) >> 4 ^ 1) << 4;
  uVar7 = v_vss_tc_flags;
  uVar6 = v_eng_state_flags;
  uVar5 = v_vss_tc_flags;
  v_vss_tc_flags = uVar5 & 0xbfff | ((uVar6 & 0x400) >> 10) << 0xe;
  return;
}


/* ---- disassembly ----
0dc790  jnb 0xfd8e.0x4,0x0dc7d6
0dc794  movb RL4,0xe3a7
0dc798  cmpb RL4,#0x0
0dc79a  jmpr cc_NE,0x0dc7ac
0dc79c  movb RL5,0xe3a8
0dc7a0  cmpb RL5,#0x0
0dc7a2  jmpr cc_NE,0x0dc7ac
0dc7a4  movb RL3,0xe3a9
0dc7a8  cmpb RL3,#0x0
0dc7aa  jmpr cc_EQ,0x0dc7d6
0dc7ac  LAB_0dc7ac: movb RL4,0xe3a7
0dc7b0  cmpb RL4,#0x0
0dc7b2  jmpr cc_EQ,0x0dc7ba
0dc7b4  subb RL4,#0x1
0dc7b6  movb 0xe3a7,RL4
0dc7ba  LAB_0dc7ba: movb RL4,0xe3a8
0dc7be  cmpb RL4,#0x0
0dc7c0  jmpr cc_EQ,0x0dc7c8
0dc7c2  subb RL4,#0x1
0dc7c4  movb 0xe3a8,RL4
0dc7c8  LAB_0dc7c8: movb RL4,0xe3a9
0dc7cc  cmpb RL4,#0x0
0dc7ce  jmpr cc_EQ,0x0dc7d6
0dc7d0  subb RL4,#0x1
0dc7d2  movb 0xe3a9,RL4
0dc7d6  LAB_0dc7d6: movb RL4,0xe3a4
0dc7da  cmpb RL4,#0x7
0dc7dc  default: jmpa cc_UGT,0x0dcabc
0dc7e0  movbz r4,RL4
0dc7e2  shl r4,#0x1
0dc7e4  add r4,#0x7baa
0dc7e8  mov r4,[r4]
0dc7ea  switchD: jmpi cc_UC,[r4]
0dc7ec  caseD_0: jnb 0xfdd4.0x8,0x0dc7f6
0dc7f0  movb RL4,#0x1
0dc7f2  movb 0xe3a4,RL4
0dc7f6  LAB_0dc7f6: calls 0x0dc6a8
0dc7fa  jmpa cc_UC,0x0dcac4
0dc7fe  caseD_1: mov r4,0xd198
0dc802  extp 0x3c, #0x1
0dc806  cmp r4,0x1d24
0dc80a  jmpr cc_ULE,0x0dc816
0dc80c  movb RL4,#0x6
0dc80e  movb 0xe3a4,RL4
0dc812  jmpa cc_UC,0x0dcac4
0dc816  LAB_0dc816: jnb 0xfd30.0xd,0x0dc824
0dc81a  movb RL4,#0x5
0dc81c  movb 0xe3a4,RL4
0dc820  jmpa cc_UC,0x0dcac4
0dc824  LAB_0dc824: jb 0xfd30.0xb,0x0dc82c
0dc828  jnb 0xfd30.0xc,0x0dc836
0dc82c  LAB_0dc82c: movb RL4,#0x4
0dc82e  movb 0xe3a4,RL4
0dc832  jmpa cc_UC,0x0dcac4
0dc836  LAB_0dc836: jb 0xfd8c.0xc,0x0dc83e
0dc83a  jmpa cc_UC,0x0dcac4
0dc83e  LAB_0dc83e: mov r12,#0x7ba2
0dc842  movbz r13,0xe30e
0dc846  calls 0x09808a
0dc84a  mov [-r0],r4
0dc84c  mov r4,0xd47c
0dc850  cmp r4,#0x0
0dc852  jmpr cc_SGE,0x0dc85a
0dc854  jmpr cc_UC,0x0dc856
0dc856  LAB_0dc856: mov r4,#0x0
0dc858  jmpr cc_UC,0x0dc85e
0dc85a  LAB_0dc85a: mov r4,0xd47c
0dc85e  LAB_0dc85e: mov r5,[r0+]
0dc860  cmp r4,r5
0dc862  jmpa cc_UGT,0x0dcac4
0dc866  bset 0xfd8e.0x3
0dc868  movb RL4,#0x3
0dc86a  movb 0xe3a4,RL4
0dc86e  jmpa cc_UC,0x0dcac4
0dc872  caseD_2: mov r4,0xd198
0dc876  extp 0x3c, #0x1
0dc87a  cmp r4,0x1d24
0dc87e  jmpr cc_ULE,0x0dc88a
0dc880  movb RL4,#0x6
0dc882  movb 0xe3a4,RL4
0dc886  jmpa cc_UC,0x0dcac4
0dc88a  LAB_0dc88a: jb 0xfd30.0xb,0x0dc892
0dc88e  jnb 0xfd30.0xc,0x0dc89e
0dc892  LAB_0dc892: bclr 0xfd8c.0xc
0dc894  movb RL4,#0x4
0dc896  movb 0xe3a4,RL4
0dc89a  jmpa cc_UC,0x0dcac4
0dc89e  LAB_0dc89e: jb 0xfd30.0xd,0x0dc8a6
0dc8a2  jnb 0xfd1c.0xa,0x0dc8dc
0dc8a6  LAB_0dc8a6: mov r12,0xd498
0dc8aa  movbz r13,0x1be2
0dc8ae  calls 0x098bee
0dc8b2  mov 0xd492,r4
0dc8b6  cmp r4,#0x7fff
0dc8ba  jmpr cc_ULE,0x0dc8c4
0dc8bc  jmpr cc_UC,0x0dc8be
0dc8be  LAB_0dc8be: mov r4,#0x7fff
0dc8c2  jmpr cc_UC,0x0dc8c8
0dc8c4  LAB_0dc8c4: mov r4,0xd492
0dc8c8  LAB_0dc8c8: neg r4
0dc8ca  mov 0xd492,r4
0dc8ce  bclr 0xfd8c.0xc
0dc8d0  bset 0xfd8e.0x1
0dc8d2  movb RL4,#0x5
0dc8d4  movb 0xe3a4,RL4
0dc8d8  jmpa cc_UC,0x0dcac4
0dc8dc  LAB_0dc8dc: jb 0xfd8c.0xc,0x0dc8e4
0dc8e0  jmpa cc_UC,0x0dcac4
0dc8e4  LAB_0dc8e4: mov r12,#0x7ba2
0dc8e8  movbz r13,0xe30e
0dc8ec  calls 0x09808a
0dc8f0  mov [-r0],r4
0dc8f2  mov r4,0xd47c
0dc8f6  cmp r4,#0x0
0dc8f8  jmpr cc_SGE,0x0dc900
0dc8fa  jmpr cc_UC,0x0dc8fc
0dc8fc  LAB_0dc8fc: mov r4,#0x0
0dc8fe  jmpr cc_UC,0x0dc904
0dc900  LAB_0dc900: mov r4,0xd47c
0dc904  LAB_0dc904: mov r5,[r0+]
0dc906  cmp r4,r5
0dc908  jmpa cc_UGT,0x0dcac4
0dc90c  bset 0xfd8e.0x3
0dc90e  movb RL4,#0x3
0dc910  movb 0xe3a4,RL4
0dc914  jmpa cc_UC,0x0dcac4
0dc918  caseD_3: mov r4,0xd198
0dc91c  extp 0x3c, #0x1
0dc920  cmp r4,0x1d24
0dc924  jmpr cc_ULE,0x0dc930
0dc926  movb RL4,#0x6
0dc928  movb 0xe3a4,RL4
0dc92c  jmpa cc_UC,0x0dcac4
0dc930  LAB_0dc930: jb 0xfd30.0xb,0x0dc938
0dc934  jnb 0xfd30.0xc,0x0dc944
0dc938  LAB_0dc938: movb RL4,#0x4
0dc93a  movb 0xe3a4,RL4
0dc93e  bclr 0xfd8c.0xc
0dc940  jmpa cc_UC,0x0dcac4
0dc944  LAB_0dc944: jb 0xfd30.0xd,0x0dc950
0dc948  jb 0xfd1c.0xa,0x0dc950
0dc94c  jmpa cc_UC,0x0dcac4
0dc950  LAB_0dc950: mov r12,0xd498
0dc954  movbz r13,0x1be2
0dc958  calls 0x098bee
0dc95c  mov 0xd492,r4
0dc960  cmp r4,#0x7fff
0dc964  jmpr cc_ULE,0x0dc96e
0dc966  jmpr cc_UC,0x0dc968
0dc968  LAB_0dc968: mov r4,#0x7fff
0dc96c  jmpr cc_UC,0x0dc972
0dc96e  LAB_0dc96e: mov r4,0xd492
0dc972  LAB_0dc972: neg r4
0dc974  mov 0xd492,r4
0dc978  bset 0xfd8e.0x1
0dc97a  movb RL4,#0x5
0dc97c  movb 0xe3a4,RL4
0dc980  bclr 0xfd8c.0xc
0dc982  jmpa cc_UC,0x0dcac4
0dc986  caseD_4: mov r4,0xd198
0dc98a  extp 0x3c, #0x1
0dc98e  cmp r4,0x1d24
0dc992  jmpr cc_ULE,0x0dc99e
0dc994  movb RL4,#0x6
0dc996  movb 0xe3a4,RL4
0dc99a  jmpa cc_UC,0x0dcac4
0dc99e  LAB_0dc99e: jb 0xfd30.0xd,0x0dc9a6
0dc9a2  jnb 0xfd1c.0xa,0x0dc9da
0dc9a6  LAB_0dc9a6: mov r12,0xd498
0dc9aa  movbz r13,0x1be2
0dc9ae  calls 0x098bee
0dc9b2  mov 0xd492,r4
0dc9b6  cmp r4,#0x7fff
0dc9ba  jmpr cc_ULE,0x0dc9c4
0dc9bc  jmpr cc_UC,0x0dc9be
0dc9be  LAB_0dc9be: mov r4,#0x7fff
0dc9c2  jmpr cc_UC,0x0dc9c8
0dc9c4  LAB_0dc9c4: mov r4,0xd492
0dc9c8  LAB_0dc9c8: neg r4
0dc9ca  mov 0xd492,r4
0dc9ce  bset 0xfd8e.0x1
0dc9d0  movb RL4,#0x5
0dc9d2  movb 0xe3a4,RL4
0dc9d6  jmpa cc_UC,0x0dcac4
0dc9da  LAB_0dc9da: jb 0xfd8c.0xc,0x0dc9e2
0dc9de  jmpa cc_UC,0x0dcac4
0dc9e2  LAB_0dc9e2: mov r12,#0x7ba2
0dc9e6  movbz r13,0xe30e
0dc9ea  calls 0x09808a
0dc9ee  mov [-r0],r4
0dc9f0  mov r4,0xd47c
0dc9f4  cmp r4,#0x0
0dc9f6  jmpr cc_SGE,0x0dc9fe
0dc9f8  jmpr cc_UC,0x0dc9fa
0dc9fa  LAB_0dc9fa: mov r4,#0x0
0dc9fc  jmpr cc_UC,0x0dca02
0dc9fe  LAB_0dc9fe: mov r4,0xd47c
0dca02  LAB_0dca02: mov r5,[r0+]
0dca04  cmp r4,r5
0dca06  jmpr cc_UGT,0x0dca12
0dca08  bset 0xfd8e.0x3
0dca0a  movb RL4,#0x3
0dca0c  movb 0xe3a4,RL4
0dca10  jmpr cc_UC,0x0dcac4
0dca12  LAB_0dca12: movb RL4,#0x2
0dca14  movb 0xe3a4,RL4
0dca18  jmpr cc_UC,0x0dcac4
0dca1a  caseD_5: mov r4,0xd198
0dca1e  extp 0x3c, #0x1
0dca22  cmp r4,0x1d24
0dca26  jmpr cc_ULE,0x0dca30
0dca28  movb RL4,#0x6
0dca2a  movb 0xe3a4,RL4
0dca2e  jmpr cc_UC,0x0dcac4
0dca30  LAB_0dca30: jb 0xfd30.0xd,0x0dcac4
0dca34  jb 0xfd1c.0xa,0x0dcac4
0dca38  movb RL4,0x1b29
0dca3c  movb 0xe3a9,RL4
0dca40  mov r12,0xd498
0dca44  movbz r13,0x1be3
0dca48  calls 0x098bee
0dca4c  mov 0xd492,r4
0dca50  cmp r4,#0x7fff
0dca54  jmpr cc_ULE,0x0dca5e
0dca56  jmpr cc_UC,0x0dca58
0dca58  LAB_0dca58: mov r4,#0x7fff
0dca5c  jmpr cc_UC,0x0dca62
0dca5e  LAB_0dca5e: mov r4,0xd492
0dca62  LAB_0dca62: mov 0xd492,r4
0dca66  movb RL4,#0x4
0dca68  movb 0xe3a4,RL4
0dca6c  jmpr cc_UC,0x0dcac4
0dca6e  caseD_6: mov r4,0xd198
0dca72  extp 0x3c, #0x1
0dca76  cmp r4,0x1d24
0dca7a  jmpr cc_ULE,0x0dca8c
0dca7c  mov r5,0xd47c
0dca80  cmp r5,#0x0
0dca82  jmpr cc_NE,0x0dca8c
0dca84  movb RL4,#0x7
0dca86  movb 0xe3a4,RL4
0dca8a  jmpr cc_UC,0x0dcac4
0dca8c  LAB_0dca8c: mov r4,0xd198
0dca90  extp 0x3c, #0x1
0dca94  cmp r4,0x1d26
0dca98  jmpr cc_NC,0x0dcac4
0dca9a  movb 0xe3a4,0xff1c
0dca9e  calla cc_UC,0x0dccaa
0dcaa2  jmpr cc_UC,0x0dcac4
0dcaa4  caseD_7: mov r4,0xd198
0dcaa8  extp 0x3c, #0x1
0dcaac  cmp r4,0x1d26
0dcab0  jmpr cc_NC,0x0dcac4
0dcab2  movb 0xe3a4,0xff1c
0dcab6  calla cc_UC,0x0dccaa
0dcaba  jmpr cc_UC,0x0dcac4
0dcabc  LAB_0dcabc: movb 0xe3a4,0xff1c
0dcac0  calla cc_UC,0x0dccaa
0dcac4  LAB_0dcac4: mov r12,#0x13b8
0dcac8  mov r13,#0x3d
0dcacc  movbz r14,0xe2c0
0dcad0  calls 0x0973ea
0dcad4  mov r12,#0x1607
0dcad8  mov r13,#0x3d
0dcadc  movbz r14,0xe30e
0dcae0  calls 0x09738c
0dcae4  movb RL4,0xe3a4
0dcae8  cmpb RL4,#0x7
0dcaea  default: jmpa cc_UGT,0x0dcc84
0dcaee  movbz r4,RL4
0dcaf0  shl r4,#0x1
0dcaf2  add r4,#0x7bba
0dcaf6  mov r4,[r4]
0dcaf8  switchD: jmpi cc_UC,[r4]
0dcafa  caseD_1: calla cc_UC,0x0dcd2e
0dcafe  calla cc_UC,0x0dcdce
0dcb02  calla cc_UC,0x0dce70
0dcb06  mov r12,#0x2
0dcb08  calla cc_UC,0x0dcf12
0dcb0c  mov r12,#0x2
0dcb0e  mov r13,#0x1
0dcb10  calla cc_UC,0x0dd248
0dcb14  mov 0xd482,0xff1c
0dcb18  mov 0xd494,0xff1c
0dcb1c  calla cc_UC,0x0dd620
0dcb20  jmpa cc_UC,0x0dcc88
0dcb24  caseD_2: mov 0xd492,0xff1c
0dcb28  mov 0xd494,0xff1c
0dcb2c  calla cc_UC,0x0dcdce
0dcb30  calla cc_UC,0x0dce70
0dcb34  mov r12,#0x0
0dcb36  calla cc_UC,0x0dcf12
0dcb3a  mov r12,#0x2
0dcb3c  mov r13,#0x2
0dcb3e  calla cc_UC,0x0dd248
0dcb42  calla cc_UC,0x0dd5e8
0dcb46  calla cc_UC,0x0dd620
0dcb4a  jmpa cc_UC,0x0dcc88
0dcb4e  caseD_3: mov 0xd494,0xff1c
0dcb52  calla cc_UC,0x0dcd2e
0dcb56  calla cc_UC,0x0dcdce
0dcb5a  calla cc_UC,0x0dce70
0dcb5e  mov r12,#0x0
0dcb60  calla cc_UC,0x0dcf12
0dcb64  jb 0xfd8e.0x9,0x0dcb72
0dcb68  mov r12,#0x0
0dcb6a  mov r13,#0x1
0dcb6c  calla cc_UC,0x0dd248
0dcb70  jmpr cc_UC,0x0dcb7a
0dcb72  LAB_0dcb72: mov r12,#0x0
0dcb74  mov r13,#0x0
0dcb76  calla cc_UC,0x0dd248
0dcb7a  LAB_0dcb7a: calla cc_UC,0x0dd5e8
0dcb7e  calla cc_UC,0x0dd620
0dcb82  jmpa cc_UC,0x0dcc88
0dcb86  caseD_4: jnb 0xfd30.0xb,0x0dcb8c
0dcb8a  bset 0xfd8e.0x2
0dcb8c  LAB_0dcb8c: calla cc_UC,0x0dcd2e
0dcb90  calla cc_UC,0x0dcdce
0dcb94  calla cc_UC,0x0dce70
0dcb98  movb RL4,0xe3a9
0dcb9c  cmpb RL4,#0x0
0dcb9e  jmpr cc_NE,0x0dcbca
0dcba0  mov r4,0xd492
0dcba4  cmp r4,#0x0
0dcba6  jmpr cc_SLE,0x0dcbca
0dcba8  mov r5,0xce28
0dcbac  and r5,#0x1
0dcbae  cmp r5,#0x0
0dcbb0  jmpr cc_EQ,0x0dcbc4
0dcbb2  mov r12,0xce2c
0dcbb6  mov r13,0xce30
0dcbba  calls 0x09904a
0dcbbe  mov 0xd494,r4
0dcbc2  jmpr cc_UC,0x0dcbce
0dcbc4  LAB_0dcbc4: mov 0xd494,0xff1c
0dcbc8  jmpr cc_UC,0x0dcbce
0dcbca  LAB_0dcbca: mov 0xd494,0xff1c
0dcbce  LAB_0dcbce: jb 0xfd8c.0xd,0x0dcbe6
0dcbd2  jnb 0xfd30.0xc,0x0dcbde
0dcbd6  mov r12,#0x2
0dcbd8  calla cc_UC,0x0dcf12
0dcbdc  jmpr cc_UC,0x0dcbec
0dcbde  LAB_0dcbde: mov r12,#0x1
0dcbe0  calla cc_UC,0x0dcf12
0dcbe4  jmpr cc_UC,0x0dcbec
0dcbe6  LAB_0dcbe6: mov r12,#0x2
0dcbe8  calla cc_UC,0x0dcf12
0dcbec  LAB_0dcbec: jb 0xfd8e.0x7,0x0dcc08
0dcbf0  jnb 0xfd30.0xc,0x0dcbfe
0dcbf4  mov r12,#0x2
0dcbf6  mov r13,#0x2
0dcbf8  calla cc_UC,0x0dd248
0dcbfc  jmpr cc_UC,0x0dcc10
0dcbfe  LAB_0dcbfe: mov r12,#0x1
0dcc00  mov r13,#0x2
0dcc02  calla cc_UC,0x0dd248
0dcc06  jmpr cc_UC,0x0dcc10
0dcc08  LAB_0dcc08: mov r12,#0x2
0dcc0a  mov r13,#0x2
0dcc0c  calla cc_UC,0x0dd248
0dcc10  LAB_0dcc10: calla cc_UC,0x0dd5e8
0dcc14  calla cc_UC,0x0dd620
0dcc18  jmpr cc_UC,0x0dcc88
0dcc1a  caseD_5: mov 0xd492,0xff1c
0dcc1e  mov 0xd494,0xff1c
0dcc22  calla cc_UC,0x0dcdce
0dcc26  calla cc_UC,0x0dce70
0dcc2a  mov r12,#0x2
0dcc2c  calla cc_UC,0x0dcf12
0dcc30  jnb 0xfd8e.0x1,0x0dcc38
0dcc34  bclr 0xfd8e.0x1
0dcc36  jmpr cc_UC,0x0dcc3c
0dcc38  LAB_0dcc38: mov 0xd492,0xff1c
0dcc3c  LAB_0dcc3c: mov r12,#0x2
0dcc3e  mov r13,#0x2
0dcc40  calla cc_UC,0x0dd248
0dcc44  calla cc_UC,0x0dd5e8
0dcc48  calla cc_UC,0x0dd620
0dcc4c  jmpr cc_UC,0x0dcc88
0dcc4e  caseD_6: mov 0xd492,0xff1c
0dcc52  mov 0xd4a0,0xff1c
0dcc56  mov 0xd4a8,0xff1c
0dcc5a  mov 0xd494,0xff1c
0dcc5e  mov 0xd494,0xff1c
0dcc62  calla cc_UC,0x0dce70
0dcc66  mov r12,#0x2
0dcc68  calla cc_UC,0x0dcf12
0dcc6c  mov r12,#0x2
0dcc6e  mov r13,#0x2
0dcc70  calla cc_UC,0x0dd248
0dcc74  calla cc_UC,0x0dd5e8
0dcc78  calla cc_UC,0x0dd620
0dcc7c  jmpr cc_UC,0x0dcc88
0dcc7e  caseD_7: mov 0xd47c,0xff1c
0dcc82  jmpr cc_UC,0x0dcc88
0dcc84  LAB_0dcc84: movb 0xe3a4,0xff1c
0dcc88  caseD_0: mov r4,0xd102
0dcc8c  mov 0xd498,r4
0dcc90  movb RL4,0xcb92
0dcc94  movb 0xe3b1,RL4
0dcc98  movb RL5,0xcca8
0dcc9c  movb 0xe3b4,RL5
0dcca0  bxor 0xfd8e.0x4,0xfd1e.0x0
0dcca4  bmov 0xfd8c.0xe,0xfd30.0xa
0dcca8  rets
*/
