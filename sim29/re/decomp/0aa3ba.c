// evap_ramp_sched_100ms @ 0aa3ba  (554 bytes)

/* 100 ms (task 0x32 0d2a3e): executes EVAP purge fraction ramping for SM states 1..7 using target
   12x12 u16 map 0xFC414, min map 0xFC534, ramp rate maps 0xFC2AC..E8, and vapor estimator
   0aa706/0aa840 */

void evap_ramp_sched_100ms(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  char cVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  undefined2 uVar9;
  
  cVar5 = v_evap_sm_sub;
  if (cVar5 == '\0') {
    uVar4 = v_evap_sm_state;
    switch(uVar4) {
    case 3:
      uVar6 = v_rpm_u8;
      uVar4 = v_air_charge._1_1_;
      uVar8 = lib_map2d_u16_x8y8(0x5df2,uVar6,uVar4);
      uVar7 = v_air_cyl_flow;
      lib_axis_set_a_u16(0x1084,0x3d,uVar7);
      uVar1 = v_evap_air_frac;
      uVar2 = v_evap_air_frac;
      if (uVar8 == uVar2 || uVar8 < uVar1) {
        uVar7 = lib_split1d_u16(0x2ac,0x3f);
      }
      else {
        uVar7 = lib_split1d_u16(0x2e8,0x3f);
      }
      uVar9 = v_evap_vapor_raw;
      uVar9 = lib_map1d_u16_x16(0x5e16,uVar9);
      evap_frac_ratelim(uVar8,uVar9,uVar7);
      uVar7 = v_air_cyl_flow;
      uVar7 = lib_map1d_u16_x16(0x5e56,uVar7);
      v_evap_vapor_gain = uVar7;
      evap_vapor_conc_est();
      break;
    case 4:
      uVar7 = v_air_cyl_flow;
      uVar9 = lib_map1d_u16_x16(0x5e1e,uVar7);
      uVar7 = v_evap_air_frac;
      uVar7 = lib_add_sat_u16(uVar7,uVar9);
      v_evap_air_frac = uVar7;
      uVar7 = v_air_cyl_flow;
      uVar7 = lib_map1d_u16_x16(0x5e5e,uVar7);
      v_evap_vapor_gain = uVar7;
      evap_vapor_conc_est();
      break;
    case 5:
      evap_vapor_gain_calc();
      evap_vapor_conc_est();
      break;
    case 6:
      uVar7 = v_air_cyl_flow;
      uVar9 = lib_map1d_u16_x16(0x5e0e,uVar7);
      uVar7 = v_evap_vapor_raw;
      uVar7 = lib_map1d_u16_x16(0x5e16,uVar7);
      evap_frac_ratelim(0,uVar7,uVar9);
      sVar3 = v_evap_air_frac;
      if (sVar3 == 0) {
        uVar1 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar1 | 0x10;
      }
      uVar7 = v_air_cyl_flow;
      uVar7 = lib_map1d_u16_x16(0x5e4e,uVar7);
      v_evap_vapor_gain = uVar7;
      evap_vapor_conc_est();
      break;
    case 7:
      uVar7 = v_air_cyl_flow;
      uVar7 = lib_map1d_u16_x16(0x5e0e,uVar7);
      evap_frac_ratelim(0,0x4000,uVar7);
    }
  }
  else {
    cVar5 = v_evap_sm_state;
    if (cVar5 == '\x01') {
      uVar7 = v_air_cyl_flow;
      lib_axis_set_a_u16(0x1084,0x3d,uVar7);
      uVar1 = v_obd_byp_clutch_flags;
      if ((uVar1 & 4) == 0) {
        uVar1 = v_obd_byp_clutch_flags;
        if ((uVar1 & 8) == 0) {
          uVar7 = lib_split1d_u16(0x2ac,0x3f);
        }
        else {
          uVar7 = lib_split1d_u16(0x2c4,0x3f);
        }
      }
      else {
        uVar7 = lib_split1d_u16(0x2b8,0x3f);
      }
      cVar5 = v_evap_sm_sub;
      if ((cVar5 == '\x01') || (cVar5 == '\n')) {
        uVar9 = 0x4000;
      }
      else {
        uVar9 = v_evap_vapor_raw;
        uVar9 = lib_map1d_u16_x16(0x5e16,uVar9);
      }
      evap_frac_ratelim(0,uVar9,uVar7);
      sVar3 = v_evap_air_frac;
      if (sVar3 == 0) {
        uVar1 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar1 | 0x100;
      }
    }
    else if (cVar5 == '\x02') {
      uVar6 = v_rpm_u8;
      uVar4 = v_air_charge._1_1_;
      uVar8 = lib_map2d_u16_x8y8(0x5e3a,uVar6,uVar4);
      uVar7 = v_air_cyl_flow;
      lib_axis_set_a_u16(0x1084,0x3d,uVar7);
      uVar1 = v_evap_air_frac;
      uVar2 = v_evap_air_frac;
      if (uVar8 == uVar2 || uVar8 < uVar1) {
        uVar7 = lib_split1d_u16(0x2ac,0x3f);
      }
      else {
        uVar7 = lib_split1d_u16(0x2e8,0x3f);
      }
      evap_frac_ratelim(uVar8,0x4000,uVar7);
      uVar1 = v_evap_air_frac;
      if (uVar8 == uVar1) {
        uVar1 = v_evap_flags_fd2a;
        v_evap_flags_fd2a = uVar1 | 0x100;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0aa3ba  mov [-r0],r9
0aa3bc  mov [-r0],r8
0aa3be  mov [-r0],r7
0aa3c0  movb RL4,0xe0ea
0aa3c4  cmpb RL4,#0x0
0aa3c6  jmpa cc_NE,0x0aa4f6
0aa3ca  movb RL5,0xe0e9
0aa3ce  subb RL5,#0x3
0aa3d0  cmpb RL5,#0x4
0aa3d2  jmpa cc_UGT,0x0aa5dc
0aa3d6  movbz r5,RL5
0aa3d8  shl r5,#0x1
0aa3da  add r5,#0x5e9c
0aa3de  mov r5,[r5]
0aa3e0  switchD: jmpi cc_UC,[r5]
0aa3e2  caseD_3: mov r12,#0x5df2
0aa3e6  movbz r13,0xe2c0
0aa3ea  movbz r14,0xd047
0aa3ee  calls 0x097e3e
0aa3f2  mov r9,r4
0aa3f4  mov r12,#0x1084
0aa3f8  mov r13,#0x3d
0aa3fc  mov r14,0xd04a
0aa400  calls 0x09749e
0aa404  cmp r9,0xc9f4
0aa408  jmpr cc_UGT,0x0aa41a
0aa40a  mov r12,#0x2ac
0aa40e  mov r13,#0x3f
0aa412  calls 0x0975b4
0aa416  mov r7,r4
0aa418  jmpr cc_UC,0x0aa428
0aa41a  LAB_0aa41a: mov r12,#0x2e8
0aa41e  mov r13,#0x3f
0aa422  calls 0x0975b4
0aa426  mov r7,r4
0aa428  LAB_0aa428: mov r12,#0x5e16
0aa42c  mov r13,0xca1a
0aa430  calls 0x097dbc
0aa434  mov r13,r4
0aa436  mov r12,r9
0aa438  mov r14,r7
0aa43a  calls 0x0aa912
0aa43e  mov r12,#0x5e56
0aa442  mov r13,0xd04a
0aa446  calls 0x097dbc
0aa44a  mov 0xca1c,r4
0aa44e  calls 0x0aa706
0aa452  jmpa cc_UC,0x0aa5dc
0aa456  caseD_4: mov r12,#0x5e1e
0aa45a  mov r13,0xd04a
0aa45e  calls 0x097dbc
0aa462  mov r13,r4
0aa464  mov r12,0xc9f4
0aa468  calls 0x09854e
0aa46c  mov 0xc9f4,r4
0aa470  mov r12,#0x5e5e
0aa474  mov r13,0xd04a
0aa478  calls 0x097dbc
0aa47c  mov 0xca1c,r4
0aa480  calls 0x0aa706
0aa484  jmpa cc_UC,0x0aa5dc
0aa488  caseD_6: mov r12,#0x5e0e
0aa48c  mov r13,0xd04a
0aa490  calls 0x097dbc
0aa494  mov [-r0],r4
0aa496  mov r12,#0x5e16
0aa49a  mov r13,0xca1a
0aa49e  calls 0x097dbc
0aa4a2  mov r13,r4
0aa4a4  mov r12,#0x0
0aa4a6  mov r14,[r0+]
0aa4a8  calls 0x0aa912
0aa4ac  mov r4,0xc9f4
0aa4b0  cmp r4,#0x0
0aa4b2  jmpr cc_NE,0x0aa4b6
0aa4b4  bset 0xfd2a.0x4
0aa4b6  LAB_0aa4b6: mov r12,#0x5e4e
0aa4ba  mov r13,0xd04a
0aa4be  calls 0x097dbc
0aa4c2  mov 0xca1c,r4
0aa4c6  calls 0x0aa706
0aa4ca  jmpa cc_UC,0x0aa5dc
0aa4ce  caseD_7: mov r12,#0x5e0e
0aa4d2  mov r13,0xd04a
0aa4d6  calls 0x097dbc
0aa4da  mov r14,r4
0aa4dc  mov r12,#0x0
0aa4de  mov r13,#0x4000
0aa4e2  calls 0x0aa912
0aa4e6  jmpa cc_UC,0x0aa5dc
0aa4ea  caseD_5: calls 0x0aa840
0aa4ee  calls 0x0aa706
0aa4f2  jmpa cc_UC,0x0aa5dc
0aa4f6  LAB_0aa4f6: movb RL4,0xe0e9
0aa4fa  cmpb RL4,#0x1
0aa4fc  jmpr cc_EQ,0x0aa504
0aa4fe  cmpb RL4,#0x2
0aa500  jmpr cc_EQ,0x0aa582
0aa502  jmpr cc_UC,0x0aa5dc
0aa504  LAB_0aa504: mov r12,#0x1084
0aa508  mov r13,#0x3d
0aa50c  mov r14,0xd04a
0aa510  calls 0x09749e
0aa514  jnb 0xfd12.0x2,0x0aa528
0aa518  mov r12,#0x2b8
0aa51c  mov r13,#0x3f
0aa520  calls 0x0975b4
0aa524  mov r7,r4
0aa526  jmpr cc_UC,0x0aa54a
0aa528  LAB_0aa528: jnb 0xfd12.0x3,0x0aa53c
0aa52c  mov r12,#0x2c4
0aa530  mov r13,#0x3f
0aa534  calls 0x0975b4
0aa538  mov r7,r4
0aa53a  jmpr cc_UC,0x0aa54a
0aa53c  LAB_0aa53c: mov r12,#0x2ac
0aa540  mov r13,#0x3f
0aa544  calls 0x0975b4
0aa548  mov r7,r4
0aa54a  LAB_0aa54a: movb RL4,0xe0ea
0aa54e  cmpb RL4,#0x1
0aa550  jmpr cc_EQ,0x0aa558
0aa552  cmpb RL4,#0xa
0aa556  jmpr cc_NE,0x0aa55e
0aa558  LAB_0aa558: mov r8,#0x4000
0aa55c  jmpr cc_UC,0x0aa56c
0aa55e  LAB_0aa55e: mov r12,#0x5e16
0aa562  mov r13,0xca1a
0aa566  calls 0x097dbc
0aa56a  mov r8,r4
0aa56c  LAB_0aa56c: mov r12,#0x0
0aa56e  mov r13,r8
0aa570  mov r14,r7
0aa572  calls 0x0aa912
0aa576  mov r4,0xc9f4
0aa57a  cmp r4,#0x0
0aa57c  jmpr cc_NE,0x0aa5dc
0aa57e  bset 0xfd2a.0x8
0aa580  jmpr cc_UC,0x0aa5dc
0aa582  LAB_0aa582: mov r12,#0x5e3a
0aa586  movbz r13,0xe2c0
0aa58a  movbz r14,0xd047
0aa58e  calls 0x097e3e
0aa592  mov r9,r4
0aa594  mov r12,#0x1084
0aa598  mov r13,#0x3d
0aa59c  mov r14,0xd04a
0aa5a0  calls 0x09749e
0aa5a4  cmp r9,0xc9f4
0aa5a8  jmpr cc_UGT,0x0aa5ba
0aa5aa  mov r12,#0x2ac
0aa5ae  mov r13,#0x3f
0aa5b2  calls 0x0975b4
0aa5b6  mov r7,r4
0aa5b8  jmpr cc_UC,0x0aa5c8
0aa5ba  LAB_0aa5ba: mov r12,#0x2e8
0aa5be  mov r13,#0x3f
0aa5c2  calls 0x0975b4
0aa5c6  mov r7,r4
0aa5c8  LAB_0aa5c8: mov r12,r9
0aa5ca  mov r13,#0x4000
0aa5ce  mov r14,r7
0aa5d0  calls 0x0aa912
0aa5d4  cmp r9,0xc9f4
0aa5d8  jmpr cc_NE,0x0aa5dc
0aa5da  bset 0xfd2a.0x8
0aa5dc  default: mov r7,[r0+]
0aa5de  mov r8,[r0+]
0aa5e0  mov r9,[r0+]
0aa5e2  rets
*/
