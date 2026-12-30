// at_tc_tq_loss_task @ 0d8324  (432 bytes)

/* Task 0x21 (20 ms idle / 40 ms off-idle Q2) AT hydrodynamic torque-converter drag model (0xD35C,
   proportional to N^2 * K(speed_ratio), 5-state P/N<->D/R ramp SM 0xE349); forces 0xD35C = 0 on
   manual (0xFDF4.3 == 0) */

void at_tc_tq_loss_task(void)

{
  ushort uVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  short sVar10;
  short sVar11;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x400) != 0) ||
     ((uVar1 = v_eng_state_flags, (uVar1 & 0x400) == 0 &&
      (uVar1 = v_tq_flags_a, (uVar1 & 0x800) != 0)))) {
    uVar1 = v_eng_state_flags;
    if ((uVar1 & 0x400) == 0) {
      DAT_00e34d = 4;
    }
    else {
      DAT_00e34d = 2;
    }
    uVar1 = v_sys_cfg_flags;
    if ((uVar1 & 8) == 0) {
      v_at_tc_tq_loss = 0;
      uVar1 = v_tq_flags_a;
      v_tq_flags_a = uVar1 & 0xfdff;
    }
    else {
      if ((DAT_0f2297 == '\0') || (uVar1 = v_can_rx_flags_a, (uVar1 & 0x1000) != 0)) {
        uVar4 = v_gear_at;
        uVar2 = v_vss_kmh;
        sVar6 = lib_map2d_u16_x8y8(0x7ad0,uVar4,uVar2);
        DAT_00d35e = sVar6 + -0x8000;
      }
      else {
        uVar9 = DAT_00c952;
        DAT_00d35e = uVar9;
      }
      if ((DAT_0f22ba == '\0') || (uVar1 = v_can_rx_flags_b, (uVar1 & 0x2000) != 0)) {
        uVar4 = DAT_00e2d4;
        DAT_00e348 = uVar4;
      }
      else {
        uVar4 = DAT_00e0a4;
        DAT_00e348 = uVar4;
      }
      uVar9 = DAT_00d35e;
      uVar7 = lib_s16_max0(uVar9);
      uVar9 = v_idle_rpm_target;
      uVar4 = lib_div_shl8_sat_u8(uVar7,uVar9);
      DAT_00e34c = uVar4;
      if ((DAT_0f22c1 == '\0') || (uVar1 = v_can_rx_flags_a, (uVar1 & 0x400) != 0)) {
        uVar4 = DAT_00e348;
        lib_axis_set_a_u8(0xc86,0x3d,uVar4);
        uVar8 = lib_split1d_u16(0x3e14,0x3d);
        uVar4 = DAT_00e34c;
        lib_axis_set_a_u8(0x7dc,0x3d,uVar4);
        uVar9 = v_idle_rpm_target;
        uVar7 = v_idle_rpm_target;
        uVar9 = lib_muldiv_u16_rnd_sat(uVar9,uVar7,0x40);
        uVar7 = lib_split1d_u16(0xf0a,0x3e);
        uVar7 = lib_mul_u16_shr15_sat(uVar7,uVar9);
        uVar9 = v_idle_adapt_load;
        uVar9 = lib_add_u16_s16_sat_s16(uVar8,uVar9);
        sVar6 = lib_mul_s16_u16_shr16(uVar9,uVar7);
        if (sVar6 < 0) {
          DAT_00d362 = 0;
        }
        else {
          DAT_00d362 = sVar6;
        }
      }
      else {
        uVar9 = DAT_00c950;
        DAT_00d362 = uVar9;
      }
      uVar4 = DAT_00e349;
      switch(uVar4) {
      case 0:
        uVar1 = v_baro_hist_flags;
        if ((uVar1 & 0x800) == 0) {
          v_at_tc_tq_loss = 0;
        }
        else {
          uVar4 = DAT_00e348;
          lib_axis_set_a_u8(0x16d0,0x3d,uVar4);
          cVar5 = lib_split1d_u8(0xcf2,0x3f);
          DAT_00e34b = cVar5;
          if (cVar5 == '\0') {
            DAT_00e349 = 2;
            sVar6 = DAT_00d362;
            if (sVar6 == 0) {
              Ram00d360 = 0;
            }
            else {
              uVar4 = DAT_00e0a4;
              lib_axis_set_a_u8(0x16c7,0x3d,uVar4);
              uVar4 = lib_split1d_u8(0x1560,0x3f);
              uVar9 = DAT_00d362;
              sVar6 = lib_div_s16_u16_rnd(uVar9,uVar4);
              if (sVar6 < 2) {
                sVar6 = 1;
              }
              Ram00d360 = sVar6;
            }
          }
          else {
            DAT_00e349 = 1;
          }
        }
        break;
      case 1:
        uVar1 = v_baro_hist_flags;
        if ((uVar1 & 0x800) == 0) {
          DAT_00e349 = 0;
        }
        else {
          cVar5 = DAT_00e34b;
          if (cVar5 == '\0') {
            DAT_00e349 = 2;
            sVar6 = DAT_00d362;
            if (sVar6 == 0) {
              Ram00d360 = 0;
            }
            else {
              uVar4 = DAT_00e0a4;
              lib_axis_set_a_u8(0x16c7,0x3d,uVar4);
              uVar4 = lib_split1d_u8(0x1560,0x3f);
              uVar9 = DAT_00d362;
              sVar6 = lib_div_s16_u16_rnd(uVar9,uVar4);
              if (sVar6 < 2) {
                sVar6 = 1;
              }
              Ram00d360 = sVar6;
            }
          }
          else {
            uVar4 = DAT_00e34d;
            uVar4 = lib_sub_sat_u8(cVar5,uVar4);
            DAT_00e34b = uVar4;
          }
        }
        break;
      case 2:
        uVar1 = v_baro_hist_flags;
        if ((uVar1 & 0x800) == 0) {
          DAT_00e349 = 4;
          sVar6 = DAT_00d362;
          if (sVar6 == 0) {
            Ram00d360 = 0;
          }
          else {
            uVar4 = DAT_00e0a4;
            lib_axis_set_a_u8(0x16c7,0x3d,uVar4);
            uVar4 = lib_split1d_u8(0x1558,0x3f);
            uVar9 = DAT_00d362;
            sVar6 = lib_div_s16_u16_rnd(uVar9,uVar4);
            if (sVar6 < 2) {
              sVar6 = 1;
            }
            Ram00d360 = sVar6;
          }
        }
        else {
          sVar6 = v_at_tc_tq_loss;
          sVar11 = DAT_00d362;
          sVar10 = DAT_00d362;
          if (sVar6 - sVar10 < 0 == SBORROW2(sVar6,sVar11)) {
            DAT_00e349 = 3;
          }
          else {
            uVar9 = Ram00d360;
            uVar4 = DAT_00e34d;
            uVar7 = lib_mul_s16_u16_sat(uVar9,uVar4);
            uVar9 = v_at_tc_tq_loss;
            sVar10 = lib_add_sat_s16(uVar9,uVar7);
            sVar6 = DAT_00d362;
            sVar11 = DAT_00d362;
            if (sVar10 - sVar11 < 0 == SBORROW2(sVar10,sVar6)) {
              sVar10 = DAT_00d362;
            }
            v_at_tc_tq_loss = sVar10;
          }
        }
        break;
      case 3:
        uVar1 = v_baro_hist_flags;
        if ((uVar1 & 0x800) == 0) {
          DAT_00e349 = 4;
          sVar6 = DAT_00d362;
          if (sVar6 == 0) {
            Ram00d360 = 0;
          }
          else {
            uVar4 = DAT_00e0a4;
            lib_axis_set_a_u8(0x16c7,0x3d,uVar4);
            uVar4 = lib_split1d_u8(0x1558,0x3f);
            uVar9 = DAT_00d362;
            sVar6 = lib_div_s16_u16_rnd(uVar9,uVar4);
            if (sVar6 < 2) {
              sVar6 = 1;
            }
            Ram00d360 = sVar6;
          }
        }
        else {
          uVar9 = DAT_00d362;
          v_at_tc_tq_loss = uVar9;
        }
        break;
      case 4:
        sVar6 = v_at_tc_tq_loss;
        if (sVar6 == 0) {
          DAT_00e349 = 0;
        }
        else {
          uVar9 = Ram00d360;
          uVar4 = DAT_00e34d;
          sVar11 = lib_mul_s16_u16_sat(uVar9,uVar4);
          sVar6 = v_at_tc_tq_loss;
          if (sVar6 - sVar11 < 0) {
            sVar6 = 0;
          }
          else {
            uVar9 = Ram00d360;
            uVar4 = DAT_00e34d;
            sVar11 = lib_mul_s16_u16_sat(uVar9,uVar4);
            sVar6 = v_at_tc_tq_loss;
            sVar6 = sVar6 - sVar11;
          }
          v_at_tc_tq_loss = sVar6;
        }
        break;
      default:
        DAT_00e349 = 0;
        v_at_tc_tq_loss = 0;
        DAT_00e34b = 0;
      }
      uVar1 = v_tq_flags_a;
      if (((uVar1 & 0x400) == 0) || (uVar1 = v_baro_hist_flags, (uVar1 & 0x800) == 0)) {
        uVar4 = DAT_00e348;
        lib_axis_set_a_u8(0x16d0,0x3d,uVar4);
        uVar4 = lib_split1d_u8(0xd36,0x3f);
        DAT_00e34a = uVar4;
        uVar1 = v_baro_hist_flags;
        uVar3 = v_tq_flags_a;
        v_tq_flags_a = uVar3 & 0xfbff | ((uVar1 & 0x800) >> 0xb) << 10;
      }
      uVar1 = v_tq_flags_a;
      if ((uVar1 & 0x400) == 0) {
        uVar1 = v_tq_flags_a;
        v_tq_flags_a = uVar1 & 0xfdff;
      }
      else {
        cVar5 = DAT_00e34a;
        if (cVar5 == '\0') {
          uVar1 = v_tq_flags_a;
          v_tq_flags_a = uVar1 | 0x200;
        }
        else {
          uVar4 = DAT_00e34d;
          uVar4 = lib_sub_sat_u8(cVar5,uVar4);
          DAT_00e34a = uVar4;
        }
      }
    }
  }
  uVar1 = v_tq_flags_a;
  uVar3 = v_tq_flags_a;
  v_tq_flags_a = uVar3 & 0xf7ff | ((uVar1 & 0x800) >> 0xb ^ 1) << 0xb;
  return;
}


/* ---- disassembly ----
0d8324  mov [-r0],r9
0d8326  mov [-r0],r8
0d8328  jb 0xfd30.0xa,0x0d833c
0d832c  jnb 0xfd30.0xa,0x0d8334
0d8330  jmpa cc_UC,0x0d8704
0d8334  LAB_0d8334: jb 0xfd80.0xb,0x0d833c
0d8338  jmpa cc_UC,0x0d8704
0d833c  LAB_0d833c: jnb 0xfd30.0xa,0x0d8348
0d8340  movb RL4,#0x2
0d8342  movb 0xe34d,RL4
0d8346  jmpr cc_UC,0x0d834e
0d8348  LAB_0d8348: movb RL4,#0x4
0d834a  movb 0xe34d,RL4
0d834e  LAB_0d834e: jb 0xfdf4.0x3,0x0d8356
0d8352  jmpa cc_UC,0x0d86fe
0d8356  LAB_0d8356: movb RL4,0x2297
0d835a  cmpb RL4,#0x0
0d835c  jmpr cc_EQ,0x0d8370
0d835e  mov r4,0xc946
0d8362  jb r4.0xc,0x0d8370
0d8366  mov r5,0xc952
0d836a  mov 0xd35e,r5
0d836e  jmpr cc_UC,0x0d8388
0d8370  LAB_0d8370: mov r12,#0x7ad0
0d8374  movbz r13,0xe063
0d8378  movbz r14,0xe39e
0d837c  calls 0x097e3e
0d8380  add r4,#0x8000
0d8384  mov 0xd35e,r4
0d8388  LAB_0d8388: movb RL4,0x22ba
0d838c  cmpb RL4,#0x0
0d838e  jmpr cc_EQ,0x0d83a2
0d8390  mov r4,0xc948
0d8394  jb r4.0xd,0x0d83a2
0d8398  movb RL4,0xe0a4
0d839c  movb 0xe348,RL4
0d83a0  jmpr cc_UC,0x0d83aa
0d83a2  LAB_0d83a2: movb RL4,0xe2d4
0d83a6  movb 0xe348,RL4
0d83aa  LAB_0d83aa: mov r12,0xd35e
0d83ae  calls 0x098e8e
0d83b2  mov r12,r4
0d83b4  mov r13,0xd1ac
0d83b8  calls 0x098842
0d83bc  movb 0xe34c,RL4
0d83c0  movb RL5,0x22c1
0d83c4  cmpb RL5,#0x0
0d83c6  jmpr cc_EQ,0x0d83da
0d83c8  mov r4,0xc946
0d83cc  jb r4.0xa,0x0d83da
0d83d0  mov r5,0xc950
0d83d4  mov 0xd362,r5
0d83d8  jmpr cc_UC,0x0d8452
0d83da  LAB_0d83da: mov r12,#0xc86
0d83de  mov r13,#0x3d
0d83e2  movbz r14,0xe348
0d83e6  calls 0x0973ea
0d83ea  mov r12,#0x3e14
0d83ee  mov r13,#0x3d
0d83f2  calls 0x0975b4
0d83f6  mov r8,r4
0d83f8  mov r12,#0x7dc
0d83fc  mov r13,#0x3d
0d8400  movbz r14,0xe34c
0d8404  calls 0x0973ea
0d8408  mov r12,0xd1ac
0d840c  mov r13,0xd1ac
0d8410  mov r14,#0x40
0d8414  calls 0x098794
0d8418  mov [-r0],r4
0d841a  mov r12,#0xf0a
0d841e  mov r13,#0x3e
0d8422  calls 0x0975b4
0d8426  mov r12,r4
0d8428  mov r13,[r0+]
0d842a  calls 0x098c60
0d842e  mov [-r0],r4
0d8430  mov r12,r8
0d8432  mov r13,0xc2ce
0d8436  calls 0x098570
0d843a  mov r12,r4
0d843c  mov r13,[r0+]
0d843e  calls 0x098cfc
0d8442  mov r9,r4
0d8444  cmp r9,#0x0
0d8446  jmpr cc_SGE,0x0d844e
0d8448  mov 0xd362,0xff1c
0d844c  jmpr cc_UC,0x0d8452
0d844e  LAB_0d844e: mov 0xd362,r9
0d8452  LAB_0d8452: movb RL4,0xe349
0d8456  cmpb RL4,#0x4
0d8458  jmpa cc_UGT,0x0d86a2
0d845c  movbz r4,RL4
0d845e  shl r4,#0x1
0d8460  add r4,#0x7adc
0d8464  mov r4,[r4]
0d8466  jmpi cc_UC,[r4]
0d86a2  LAB_0d86a2: movb 0xe349,0xff1c
0d86a6  mov 0xd35c,0xff1c
0d86aa  movb 0xe34b,0xff1c
0d86ae  jnb 0xfd80.0xa,0x0d86b6
0d86b2  jb 0xfd1c.0xb,0x0d86da
0d86b6  LAB_0d86b6: mov r12,#0x16d0
0d86ba  mov r13,#0x3d
0d86be  movbz r14,0xe348
0d86c2  calls 0x0973ea
0d86c6  mov r12,#0xd36
0d86ca  mov r13,#0x3f
0d86ce  calls 0x0975ec
0d86d2  movb 0xe34a,RL4
0d86d6  bmov 0xfd80.0xa,0xfd1c.0xb
0d86da  LAB_0d86da: jnb 0xfd80.0xa,0x0d86fa
0d86de  movb RL4,0xe34a
0d86e2  cmpb RL4,#0x0
0d86e4  jmpr cc_ULE,0x0d86f6
0d86e6  movbz r12,RL4
0d86e8  movbz r13,0xe34d
0d86ec  calls 0x099064
0d86f0  movb 0xe34a,RL4
0d86f4  jmpr cc_UC,0x0d8704
0d86f6  LAB_0d86f6: bset 0xfd80.0x9
0d86f8  jmpr cc_UC,0x0d8704
0d86fa  LAB_0d86fa: bclr 0xfd80.0x9
0d86fc  jmpr cc_UC,0x0d8704
0d86fe  LAB_0d86fe: mov 0xd35c,0xff1c
0d8702  bclr 0xfd80.0x9
0d8704  LAB_0d8704: bxor 0xfd80.0xb,0xfd1e.0x0
0d8708  mov r8,[r0+]
0d870a  mov r9,[r0+]
0d870c  rets
*/
