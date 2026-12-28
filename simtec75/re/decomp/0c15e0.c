// cam_target_schedule @ 0c15e0  (1788 bytes)

/* compute final intake (D508) and exhaust (D63C) cam targets from idle/part/full maps, blend, slew,
   PT1 */

void cam_target_schedule(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar7 = 0;
  uVar8 = 0;
  if (((v_cam_ctrl_state != 4) || ((v_idle_cl_flags & 0x80) == 0)) && (v_cam_ctrl_state != 2)) {
    cam_tgt_park_reset();
    return;
  }
  if ((v_cam_flags & 0x10) != 0) {
    if (v_cam_in_struct == '\0') {
      uVar7 = (ushort)DAT_00d51c << 8;
    }
    if (v_cam_ex_struct == '\0') {
      uVar8 = (ushort)DAT_00d650 << 8;
    }
    goto LAB_0c1b08;
  }
  if (v_cam_mode_sel != '\0') {
    if (v_cam_mode_sel == '\x01') {
      uVar1 = DAT_00d506;
      if (v_cam_in_struct != '\0') {
        uVar1 = 0;
      }
      uVar2 = DAT_00d63a;
      if (v_cam_ex_struct != '\0') {
        uVar2 = 0;
      }
    }
    else {
      uVar1 = DAT_00d504;
      if (v_cam_in_struct != '\0') {
        uVar1 = 0;
      }
      uVar2 = DAT_00d638;
      if (v_cam_ex_struct != '\0') {
        uVar2 = 0;
      }
    }
    if (v_cam_in_struct == '\0') {
      uVar5 = lib_add_u16_s16_sat_u16(uVar1,c_cam_in_tgt_ofs_cal);
      uVar7 = lib_mul_sat_u16(uVar5,0x100);
    }
    if (v_cam_ex_struct == '\0') {
      uVar5 = lib_sub_u16_s16_sat_u16(uVar2,c_cam_ex_tgt_ofs_cal);
      uVar8 = lib_mul_sat_u16(uVar5,0x100);
    }
    goto LAB_0c1b08;
  }
  if ((v_eng_flags & 4) == 0) {
    if ((DAT_00fd7c & 8) == 0) {
      if ((v_cam_flags & 0x1000) == 0) {
        if (c_cam_step_mode == '\0') {
          lib_axis_set_a_u16(0x66c,0x1d,v_rpm);
          lib_axis_set_b_u16(0x68e,0x1d,v_cam_load);
        }
        else {
          lib_axis_idx_a_u16(0x66c,0x1d,v_rpm);
          lib_axis_idx_b_u16(0x68e,0x1d,v_cam_load);
        }
        if ((v_cam_in_struct == '\0') && (DAT_00d529 != '\0')) {
          if (c_cam_step_mode == '\0') {
            uVar1 = lib_split2d_u8((short)&DAT_0716cd,0x1d);
            uVar2 = lib_split2d_u8(0x1345,0x1d);
            uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
            uVar7 = uVar7 & 0xff;
          }
          else {
            uVar1 = lib_split2d_step_u8((short)&DAT_0716cd,0x1d);
            uVar2 = lib_split2d_step_u8(0x1345,0x1d);
            uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
            uVar7 = uVar7 & 0xff;
          }
        }
        if ((v_cam_ex_struct == '\0') && (DAT_00d65d != '\0')) {
          if (c_cam_step_mode == '\0') {
            uVar1 = lib_split2d_u8(0x160d,0x1d);
            uVar2 = lib_split2d_u8(0x1285,0x1d);
            uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
            uVar8 = uVar8 & 0xff;
          }
          else {
            uVar1 = lib_split2d_step_u8(0x160d,0x1d);
            uVar2 = lib_split2d_step_u8(0x1285,0x1d);
            uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
            uVar8 = uVar8 & 0xff;
          }
        }
      }
      else {
        if (c_cam_step_mode == '\0') {
          lib_axis_set_a_u16(0x66c,0x1d,v_rpm);
        }
        else {
          lib_axis_idx_a_u16(0x66c,0x1d,v_rpm);
        }
        if ((v_cam_in_struct == '\0') && (DAT_00d529 != '\0')) {
          if (c_cam_step_mode == '\0') {
            uVar1 = lib_split1d_u8(0x15b5,0x1d);
            uVar2 = lib_split1d_u8(0x122d,0x1d);
            uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
            uVar7 = uVar7 & 0xff;
          }
          else {
            uVar1 = lib_split1d_step_u8(0x15b5,0x1d);
            uVar2 = lib_split1d_step_u8(0x122d,0x1d);
            uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
            uVar7 = uVar7 & 0xff;
          }
        }
        if ((v_cam_ex_struct == '\0') && (DAT_00d65d != '\0')) {
          if (c_cam_step_mode == '\0') {
            uVar1 = lib_split1d_u8(0x15a5,0x1d);
            uVar2 = lib_split1d_u8(0x121d,0x1d);
            uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
            uVar8 = uVar8 & 0xff;
          }
          else {
            uVar1 = lib_split1d_step_u8(0x15a5,0x1d);
            uVar2 = lib_split1d_step_u8(0x121d,0x1d);
            uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
            uVar8 = uVar8 & 0xff;
          }
        }
      }
      goto LAB_0c1970;
    }
    if (v_cam_in_struct == '\0') {
      v_cam_in_tgt_raw = v_cam_in_tgt_alt;
    }
    if (v_cam_ex_struct == '\0') {
      v_cam_ex_tgt_raw = v_cam_ex_tgt_alt;
    }
  }
  else {
    if (c_cam_step_mode == '\0') {
      lib_axis_set_a_u16(0x6a8,0x1d,v_rpm);
      lib_axis_set_b_u16(0x6b6,0x1d,v_cam_load);
    }
    else {
      lib_axis_idx_a_u16(0x6a8,0x1d,v_rpm);
      lib_axis_idx_b_u16(0x6b6,0x1d,v_cam_load);
    }
    if ((v_cam_in_struct == '\0') && (DAT_00d529 != '\0')) {
      if (c_cam_step_mode == '\0') {
        uVar1 = lib_split2d_u8(0x15e9,0x1d);
        uVar2 = lib_split2d_u8(0x1261,0x1d);
        uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_idle);
        uVar7 = uVar7 & 0xff;
      }
      else {
        uVar1 = lib_split2d_step_u8(0x15e9,0x1d);
        uVar2 = lib_split2d_step_u8(0x1261,0x1d);
        uVar7 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_idle);
        uVar7 = uVar7 & 0xff;
      }
    }
    if ((v_cam_ex_struct == '\0') && (DAT_00d65d != '\0')) {
      if (c_cam_step_mode == '\0') {
        uVar1 = lib_split2d_u8(0x15c5,0x1d);
        uVar2 = lib_split2d_u8(0x123d,0x1d);
        uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_idle);
        uVar8 = uVar8 & 0xff;
      }
      else {
        uVar1 = lib_split2d_step_u8(0x15c5,0x1d);
        uVar2 = lib_split2d_step_u8(0x123d,0x1d);
        uVar8 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_idle);
        uVar8 = uVar8 & 0xff;
      }
    }
LAB_0c1970:
    if (v_cam_in_struct == '\0') {
      if (DAT_00d529 == '\0') {
        v_cam_in_tgt_raw = DAT_00d528;
      }
      else {
        uVar4 = lib_add_u16_s16_sat_u16(uVar7,v_cam_in_tgt_ofs);
        if (uVar4 < 0x100) {
          v_cam_in_tgt_raw = (undefined1)uVar4;
        }
        else {
          v_cam_in_tgt_raw = 0xff;
        }
      }
    }
    if (v_cam_ex_struct == '\0') {
      if (DAT_00d65d == '\0') {
        v_cam_ex_tgt_raw = DAT_00d65c;
      }
      else {
        uVar4 = lib_sub_u16_s16_sat_u16(uVar8,v_cam_ex_tgt_ofs);
        if (uVar4 < 0x100) {
          v_cam_ex_tgt_raw = (undefined1)uVar4;
        }
        else {
          v_cam_ex_tgt_raw = 0xff;
        }
      }
    }
  }
  if (v_cam_in_struct == '\0') {
    uVar5 = lib_add_u16_s16_sat_u16(v_cam_in_tgt_raw,c_cam_in_tgt_ofs_cal);
    uVar7 = lib_mul_sat_u16(uVar5,0x100);
    if (uVar7 < v_cam_in_tgt_slew) {
      uVar5 = lib_sub_sat_u16(v_cam_in_tgt_slew,v_cam_in_slew_adv);
      uVar7 = lib_max_u16(uVar7,uVar5);
    }
    else {
      uVar5 = lib_add_sat_u16(v_cam_in_tgt_slew,v_cam_in_slew_ret);
      uVar7 = lib_min_u16(uVar7,uVar5);
    }
  }
  if (v_cam_ex_struct == '\0') {
    uVar5 = lib_sub_u16_s16_sat_u16(v_cam_ex_tgt_raw,c_cam_ex_tgt_ofs_cal);
    uVar8 = lib_mul_sat_u16(uVar5,0x100);
    if (v_cam_ex_tgt_slew < uVar8) {
      uVar5 = lib_add_sat_u16(v_cam_ex_tgt_slew,v_cam_ex_slew_ret);
      uVar8 = lib_min_u16(uVar8,uVar5);
    }
    else {
      uVar5 = lib_sub_sat_u16(v_cam_ex_tgt_slew,v_cam_ex_slew_adv);
      uVar8 = lib_max_u16(uVar8,uVar5);
    }
  }
LAB_0c1b08:
  if (v_cam_in_struct == '\0') {
    sVar6 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_max_stroke);
    v_cam_in_tgt_slew = lib_clamp_u16(uVar7,sVar6 << 8,(ushort)c_cam_in_park << 8);
    uVar7 = v_cam_in_tgt_slew;
    if (DAT_00d4f2 == '\0') {
      uVar7 = lib_absdiff_u16(v_cam_in_tgt_slew,v_cam_in_tgt_pt1);
      lib_axis_set_a_u8(0xf02,0x1c,uVar7 >> 8);
      sVar6 = lib_split1d_u8(0x193f,0x1d);
      uVar7 = lib_lerp_u16(v_cam_in_tgt_pt1,v_cam_in_tgt_slew,sVar6 << 8);
    }
    v_cam_in_tgt_pt1 = uVar7;
    v_cam_in_tgt = (byte)(v_cam_in_tgt_pt1 >> 8);
    bVar3 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_park_snap);
    if (bVar3 <= v_cam_in_tgt) {
      v_cam_in_tgt = c_cam_in_park;
    }
  }
  if (v_cam_ex_struct == '\0') {
    sVar6 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_max_stroke);
    v_cam_ex_tgt_slew = lib_clamp_u16(uVar8,sVar6 << 8,(ushort)c_cam_ex_park << 8);
    uVar7 = v_cam_ex_tgt_slew;
    if (DAT_00d626 == '\0') {
      uVar7 = lib_absdiff_u16(v_cam_ex_tgt_slew,v_cam_ex_tgt_pt1);
      lib_axis_set_a_u8(0xf02,0x1c,uVar7 >> 8);
      sVar6 = lib_split1d_u8(0x1939,0x1d);
      uVar7 = lib_lerp_u16(v_cam_ex_tgt_pt1,v_cam_ex_tgt_slew,sVar6 << 8);
    }
    v_cam_ex_tgt_pt1 = uVar7;
    v_cam_ex_tgt = (byte)(v_cam_ex_tgt_pt1 >> 8);
    bVar3 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_park_snap);
    if (((bVar3 <= v_cam_ex_tgt) || ((DAT_00d614 != '\0' && (c_cam_ex_flt_park_en_a != '\0')))) ||
       ((DAT_00d615 != '\0' && (c_cam_ex_flt_park_en_b != '\0')))) {
      v_cam_ex_tgt = c_cam_ex_park;
    }
  }
  if (v_cam_in_struct == '\0') {
    bVar3 = lib_absdiff_u8(DAT_00d510,v_cam_in_tgt);
    DAT_00d511 = bVar3 <= c_cam_tgt_chg_hys;
    if (!(bool)DAT_00d511) {
      DAT_00d510 = v_cam_in_tgt;
    }
    DAT_00d512 = DAT_00d512 == '\0';
  }
  if (v_cam_ex_struct == '\0') {
    bVar3 = lib_absdiff_u8(DAT_00d644,v_cam_ex_tgt);
    DAT_00d645 = bVar3 <= c_cam_tgt_chg_hys;
    if (!(bool)DAT_00d645) {
      DAT_00d644 = v_cam_ex_tgt;
    }
    DAT_00d646 = DAT_00d646 == '\0';
  }
  return;
}


/* ---- disassembly ----
0c15e0  mov [-r0],r9
0c15e2  mov [-r0],r8
0c15e4  mov [-r0],r7
0c15e6  mov [-r0],r6
0c15e8  mov r6,#0x0
0c15ea  mov r8,#0x0
0c15ec  mov r7,#0x0
0c15ee  mov r9,#0x0
0c15f0  mov r12,0xd3ea
0c15f4  cmp r12,#0x4
0c15f6  jmpr cc_NE,0x0c15fc
0c15f8  jb 0xfd4e.0x7,0x0c1606
0c15fc  LAB_0c15fc: mov r12,0xd3ea
0c1600  cmp r12,#0x2
0c1602  jmpa cc_NE,0x0c1cce
0c1606  LAB_0c1606: jnb 0xfd50.0x4,0x0c160e
0c160a  jmpa cc_UC,0x0c1af0
0c160e  LAB_0c160e: movb RL1,0xc969
0c1612  jmpa cc_NE,0x0c1a84
0c1616  jb 0xfdbe.0x2,0x0c161e
0c161a  jmpa cc_UC,0x0c1738
0c161e  LAB_0c161e: movb RL2,0x470
0c1622  jmpr cc_EQ,0x0c1646
0c1624  mov r12,#0x6a8
0c1628  mov r13,#0x1d
0c162c  mov r14,0xe15a
0c1630  calls 0x0a3420
0c1634  mov r12,#0x6b6
0c1638  mov r13,#0x1d
0c163c  mov r14,0xd402
0c1640  calls 0x0a3458
0c1644  jmpr cc_UC,0x0c1666
0c1646  LAB_0c1646: mov r12,#0x6a8
0c164a  mov r13,#0x1d
0c164e  mov r14,0xe15a
0c1652  calls 0x0a30b6
0c1656  mov r12,#0x6b6
0c165a  mov r13,#0x1d
0c165e  mov r14,0xd402
0c1662  calls 0x0a310a
0c1666  LAB_0c1666: movb RL1,0xd40c
0c166a  jmpr cc_NE,0x0c16ca
0c166c  movb RL2,0xd529
0c1670  jmpr cc_EQ,0x0c16ca
0c1672  movb RL6,0x470
0c1676  jmpr cc_EQ,0x0c16a2
0c1678  mov r12,#0x15e9
0c167c  mov r13,#0x1d
0c1680  calls 0x0a3372
0c1684  movbz r8,RL4
0c1686  mov r12,#0x1261
0c168a  mov r13,#0x1d
0c168e  calls 0x0a3372
0c1692  movbz r12,RL4
0c1694  movbs r14,0xd50e
0c1698  mov r13,r8
0c169a  calls 0x0a4bba
0c169e  movbz r6,RL4
0c16a0  jmpr cc_UC,0x0c16ca
0c16a2  LAB_0c16a2: mov r12,#0x15e9
0c16a6  mov r13,#0x1d
0c16aa  calls 0x0a31d8
0c16ae  movbz r8,RL4
0c16b0  mov r12,#0x1261
0c16b4  mov r13,#0x1d
0c16b8  calls 0x0a31d8
0c16bc  movbz r12,RL4
0c16be  movbs r14,0xd50e
0c16c2  mov r13,r8
0c16c4  calls 0x0a4bba
0c16c8  movbz r6,RL4
0c16ca  LAB_0c16ca: movb RL1,0xd540
0c16ce  jmpa cc_NE,0x0c1970
0c16d2  movb RL2,0xd65d
0c16d6  jmpa cc_EQ,0x0c1970
0c16da  movb RL7,0x470
0c16de  jmpr cc_EQ,0x0c170c
0c16e0  mov r12,#0x15c5
0c16e4  mov r13,#0x1d
0c16e8  calls 0x0a3372
0c16ec  movbz r8,RL4
0c16ee  mov r12,#0x123d
0c16f2  mov r13,#0x1d
0c16f6  calls 0x0a3372
0c16fa  movbz r12,RL4
0c16fc  movbs r14,0xd642
0c1700  mov r13,r8
0c1702  calls 0x0a4bba
0c1706  movbz r7,RL4
0c1708  jmpa cc_UC,0x0c1970
0c170c  LAB_0c170c: mov r12,#0x15c5
0c1710  mov r13,#0x1d
0c1714  calls 0x0a31d8
0c1718  movbz r8,RL4
0c171a  mov r12,#0x123d
0c171e  mov r13,#0x1d
0c1722  calls 0x0a31d8
0c1726  movbz r12,RL4
0c1728  movbs r14,0xd642
0c172c  mov r13,r8
0c172e  calls 0x0a4bba
0c1732  movbz r7,RL4
0c1734  jmpa cc_UC,0x0c1970
0c1738  LAB_0c1738: jnb 0xfd7c.0x3,0x0c175e
0c173c  movb RL1,0xd40c
0c1740  jmpr cc_NE,0x0c174a
0c1742  movb RL2,0xd538
0c1746  movb 0xd509,RL2
0c174a  LAB_0c174a: movb RL1,0xd540
0c174e  jmpa cc_NE,0x0c19d8
0c1752  movb RL2,0xd66c
0c1756  movb 0xd63d,RL2
0c175a  jmpa cc_UC,0x0c19d8
0c175e  LAB_0c175e: jb 0xfd50.0xc,0x0c1766
0c1762  jmpa cc_UC,0x0c1860
0c1766  LAB_0c1766: movb RL1,0x470
0c176a  jmpr cc_EQ,0x0c177e
0c176c  mov r12,#0x66c
0c1770  mov r13,#0x1d
0c1774  mov r14,0xe15a
0c1778  calls 0x0a3420
0c177c  jmpr cc_UC,0x0c178e
0c177e  LAB_0c177e: mov r12,#0x66c
0c1782  mov r13,#0x1d
0c1786  mov r14,0xe15a
0c178a  calls 0x0a30b6
0c178e  LAB_0c178e: movb RL1,0xd40c
0c1792  jmpr cc_NE,0x0c17f2
0c1794  movb RL2,0xd529
0c1798  jmpr cc_EQ,0x0c17f2
0c179a  movb RL6,0x470
0c179e  jmpr cc_EQ,0x0c17ca
0c17a0  mov r12,#0x15b5
0c17a4  mov r13,#0x1d
0c17a8  calls 0x0a3358
0c17ac  movbz r8,RL4
0c17ae  mov r12,#0x122d
0c17b2  mov r13,#0x1d
0c17b6  calls 0x0a3358
0c17ba  movbz r12,RL4
0c17bc  movbs r14,0xd50f
0c17c0  mov r13,r8
0c17c2  calls 0x0a4bba
0c17c6  movbz r6,RL4
0c17c8  jmpr cc_UC,0x0c17f2
0c17ca  LAB_0c17ca: mov r12,#0x15b5
0c17ce  mov r13,#0x1d
0c17d2  calls 0x0a3168
0c17d6  movbz r8,RL4
0c17d8  mov r12,#0x122d
0c17dc  mov r13,#0x1d
0c17e0  calls 0x0a3168
0c17e4  movbz r12,RL4
0c17e6  movbs r14,0xd50f
0c17ea  mov r13,r8
0c17ec  calls 0x0a4bba
0c17f0  movbz r6,RL4
0c17f2  LAB_0c17f2: movb RL1,0xd540
0c17f6  jmpa cc_NE,0x0c1970
0c17fa  movb RL2,0xd65d
0c17fe  jmpa cc_EQ,0x0c1970
0c1802  movb RL7,0x470
0c1806  jmpr cc_EQ,0x0c1834
0c1808  mov r12,#0x15a5
0c180c  mov r13,#0x1d
0c1810  calls 0x0a3358
0c1814  movbz r8,RL4
0c1816  mov r12,#0x121d
0c181a  mov r13,#0x1d
0c181e  calls 0x0a3358
0c1822  movbz r12,RL4
0c1824  movbs r14,0xd643
0c1828  mov r13,r8
0c182a  calls 0x0a4bba
0c182e  movbz r7,RL4
0c1830  jmpa cc_UC,0x0c1970
0c1834  LAB_0c1834: mov r12,#0x15a5
0c1838  mov r13,#0x1d
0c183c  calls 0x0a3168
0c1840  movbz r8,RL4
0c1842  mov r12,#0x121d
0c1846  mov r13,#0x1d
0c184a  calls 0x0a3168
0c184e  movbz r12,RL4
0c1850  movbs r14,0xd643
0c1854  mov r13,r8
0c1856  calls 0x0a4bba
0c185a  movbz r7,RL4
0c185c  jmpa cc_UC,0x0c1970
0c1860  LAB_0c1860: movb RL1,0x470
0c1864  jmpr cc_EQ,0x0c1888
0c1866  mov r12,#0x66c
0c186a  mov r13,#0x1d
0c186e  mov r14,0xe15a
0c1872  calls 0x0a3420
0c1876  mov r12,#0x68e
0c187a  mov r13,#0x1d
0c187e  mov r14,0xd402
0c1882  calls 0x0a3458
0c1886  jmpr cc_UC,0x0c18a8
0c1888  LAB_0c1888: mov r12,#0x66c
0c188c  mov r13,#0x1d
0c1890  mov r14,0xe15a
0c1894  calls 0x0a30b6
0c1898  mov r12,#0x68e
0c189c  mov r13,#0x1d
0c18a0  mov r14,0xd402
0c18a4  calls 0x0a310a
0c18a8  LAB_0c18a8: movb RL1,0xd40c
0c18ac  jmpr cc_NE,0x0c190c
0c18ae  movb RL2,0xd529
0c18b2  jmpr cc_EQ,0x0c190c
0c18b4  movb RL6,0x470
0c18b8  jmpr cc_EQ,0x0c18e4
0c18ba  mov r12,#0x16cd
0c18be  mov r13,#0x1d
0c18c2  calls 0x0a3372
0c18c6  movbz r8,RL4
0c18c8  mov r12,#0x1345
0c18cc  mov r13,#0x1d
0c18d0  calls 0x0a3372
0c18d4  movbz r12,RL4
0c18d6  movbs r14,0xd50f
0c18da  mov r13,r8
0c18dc  calls 0x0a4bba
0c18e0  movbz r6,RL4
0c18e2  jmpr cc_UC,0x0c190c
0c18e4  LAB_0c18e4: mov r12,#0x16cd
0c18e8  mov r13,#0x1d
0c18ec  calls 0x0a31d8
0c18f0  movbz r8,RL4
0c18f2  mov r12,#0x1345
0c18f6  mov r13,#0x1d
0c18fa  calls 0x0a31d8
0c18fe  movbz r12,RL4
0c1900  movbs r14,0xd50f
0c1904  mov r13,r8
0c1906  calls 0x0a4bba
0c190a  movbz r6,RL4
0c190c  LAB_0c190c: movb RL1,0xd540
0c1910  jmpr cc_NE,0x0c1970
0c1912  movb RL2,0xd65d
0c1916  jmpr cc_EQ,0x0c1970
0c1918  movb RL7,0x470
0c191c  jmpr cc_EQ,0x0c1948
0c191e  mov r12,#0x160d
0c1922  mov r13,#0x1d
0c1926  calls 0x0a3372
0c192a  movbz r8,RL4
0c192c  mov r12,#0x1285
0c1930  mov r13,#0x1d
0c1934  calls 0x0a3372
0c1938  movbz r12,RL4
0c193a  movbs r14,0xd643
0c193e  mov r13,r8
0c1940  calls 0x0a4bba
0c1944  movbz r7,RL4
0c1946  jmpr cc_UC,0x0c1970
0c1948  LAB_0c1948: mov r12,#0x160d
0c194c  mov r13,#0x1d
0c1950  calls 0x0a31d8
0c1954  movbz r8,RL4
0c1956  mov r12,#0x1285
0c195a  mov r13,#0x1d
0c195e  calls 0x0a31d8
0c1962  movbz r12,RL4
0c1964  movbs r14,0xd643
0c1968  mov r13,r8
0c196a  calls 0x0a4bba
0c196e  movbz r7,RL4
0c1970  LAB_0c1970: movb RL1,0xd40c
0c1974  jmpr cc_NE,0x0c19a4
0c1976  movb RL2,0xd529
0c197a  jmpr cc_EQ,0x0c199c
0c197c  mov r12,r6
0c197e  mov r13,0xd51e
0c1982  calls 0x0a42f4
0c1986  mov r8,r4
0c1988  cmp r8,#0xff
0c198c  jmpr cc_ULE,0x0c1994
0c198e  movb 0xd509,0xff1e
0c1992  jmpr cc_UC,0x0c19a4
0c1994  LAB_0c1994: mov r1,r8
0c1996  movb 0xd509,RL1
0c199a  jmpr cc_UC,0x0c19a4
0c199c  LAB_0c199c: movb RL1,0xd528
0c19a0  movb 0xd509,RL1
0c19a4  LAB_0c19a4: movb RL1,0xd540
0c19a8  jmpr cc_NE,0x0c19d8
0c19aa  movb RL2,0xd65d
0c19ae  jmpr cc_EQ,0x0c19d0
0c19b0  mov r12,r7
0c19b2  mov r13,0xd652
0c19b6  calls 0x0a4eda
0c19ba  mov r9,r4
0c19bc  cmp r9,#0xff
0c19c0  jmpr cc_ULE,0x0c19c8
0c19c2  movb 0xd63d,0xff1e
0c19c6  jmpr cc_UC,0x0c19d8
0c19c8  LAB_0c19c8: mov r1,r9
0c19ca  movb 0xd63d,RL1
0c19ce  jmpr cc_UC,0x0c19d8
0c19d0  LAB_0c19d0: movb RL1,0xd65c
0c19d4  movb 0xd63d,RL1
0c19d8  LAB_0c19d8: movb RL1,0xd40c
0c19dc  jmpr cc_NE,0x0c1a2a
0c19de  movbz r12,0xd509
0c19e2  mov r13,0x8f0
0c19e6  calls 0x0a42f4
0c19ea  mov r12,r4
0c19ec  mov r13,#0x100
0c19f0  calls 0x0a4bfa
0c19f4  mov r8,r4
0c19f6  cmp r8,0xd50a
0c19fa  jmpr cc_NC,0x0c1a14
0c19fc  mov r12,0xd50a
0c1a00  mov r13,0xd52a
0c1a04  calls 0x0a4eb2
0c1a08  mov r13,r4
0c1a0a  mov r12,r8
0c1a0c  calls 0x0a483c
0c1a10  mov r6,r4
0c1a12  jmpr cc_UC,0x0c1a2a
0c1a14  LAB_0c1a14: mov r12,0xd50a
0c1a18  mov r13,0xd52c
0c1a1c  calls 0x0a42e6
0c1a20  mov r13,r4
0c1a22  mov r12,r8
0c1a24  calls 0x0a4824
0c1a28  mov r6,r4
0c1a2a  LAB_0c1a2a: movb RL1,0xd540
0c1a2e  jmpa cc_NE,0x0c1b08
0c1a32  movbz r12,0xd63d
0c1a36  mov r13,0x8ee
0c1a3a  calls 0x0a4eda
0c1a3e  mov r12,r4
0c1a40  mov r13,#0x100
0c1a44  calls 0x0a4bfa
0c1a48  mov r9,r4
0c1a4a  cmp r9,0xd63e
0c1a4e  jmpr cc_ULE,0x0c1a6a
0c1a50  mov r12,0xd63e
0c1a54  mov r13,0xd65e
0c1a58  calls 0x0a42e6
0c1a5c  mov r13,r4
0c1a5e  mov r12,r9
0c1a60  calls 0x0a4824
0c1a64  mov r7,r4
0c1a66  jmpa cc_UC,0x0c1b08
0c1a6a  LAB_0c1a6a: mov r12,0xd63e
0c1a6e  mov r13,0xd660
0c1a72  calls 0x0a4eb2
0c1a76  mov r13,r4
0c1a78  mov r12,r9
0c1a7a  calls 0x0a483c
0c1a7e  mov r7,r4
0c1a80  jmpa cc_UC,0x0c1b08
0c1a84  LAB_0c1a84: movb RL1,0xc969
0c1a88  cmpb RL1,#0x1
0c1a8a  jmpr cc_NE,0x0c1aa2
0c1a8c  movb RL2,0xd40c
0c1a90  jmpr cc_NE,0x0c1a96
0c1a92  movbz r8,0xd506
0c1a96  LAB_0c1a96: movb RL1,0xd540
0c1a9a  jmpr cc_NE,0x0c1ab6
0c1a9c  movbz r9,0xd63a
0c1aa0  jmpr cc_UC,0x0c1ab6
0c1aa2  LAB_0c1aa2: movb RL1,0xd40c
0c1aa6  jmpr cc_NE,0x0c1aac
0c1aa8  movbz r8,0xd504
0c1aac  LAB_0c1aac: movb RL1,0xd540
0c1ab0  jmpr cc_NE,0x0c1ab6
0c1ab2  movbz r9,0xd638
0c1ab6  LAB_0c1ab6: movb RL1,0xd40c
0c1aba  jmpr cc_NE,0x0c1ad2
0c1abc  mov r12,r8
0c1abe  mov r13,0x8f0
0c1ac2  calls 0x0a42f4
0c1ac6  mov r12,r4
0c1ac8  mov r13,#0x100
0c1acc  calls 0x0a4bfa
0c1ad0  mov r6,r4
0c1ad2  LAB_0c1ad2: movb RL1,0xd540
0c1ad6  jmpr cc_NE,0x0c1b08
0c1ad8  mov r12,r9
0c1ada  mov r13,0x8ee
0c1ade  calls 0x0a4eda
0c1ae2  mov r12,r4
0c1ae4  mov r13,#0x100
0c1ae8  calls 0x0a4bfa
0c1aec  mov r7,r4
0c1aee  jmpr cc_UC,0x0c1b08
0c1af0  LAB_0c1af0: movb RL1,0xd40c
0c1af4  jmpr cc_NE,0x0c1afc
0c1af6  movbz r6,0xd51c
0c1afa  shl r6,#0x8
0c1afc  LAB_0c1afc: movb RL1,0xd540
0c1b00  jmpr cc_NE,0x0c1b08
0c1b02  movbz r7,0xd650
0c1b06  shl r7,#0x8
0c1b08  LAB_0c1b08: movb RL1,0xd40c
0c1b0c  jmpa cc_NE,0x0c1ba0
0c1b10  movbz r12,0x104
0c1b14  movbz r13,0xe6
0c1b18  calls 0x0a4e94
0c1b1c  movbz r13,RL4
0c1b1e  shl r13,#0x8
0c1b20  mov r12,r6
0c1b22  movbz r14,0x104
0c1b26  shl r14,#0x8
0c1b28  calls 0x0a478a
0c1b2c  mov 0xd50a,r4
0c1b30  movb RL6,0xd4f2
0c1b34  jmpr cc_NE,0x0c1b72
0c1b36  mov r12,r4
0c1b38  mov r13,0xd50c
0c1b3c  calls 0x0a4ea8
0c1b40  mov r14,r4
0c1b42  shr r14,#0x8
0c1b44  mov r12,#0xf02
0c1b48  mov r13,#0x1c
0c1b4c  calls 0x0a3002
0c1b50  mov r12,#0x193f
0c1b54  mov r13,#0x1d
0c1b58  calls 0x0a3168
0c1b5c  movbz r14,RL4
0c1b5e  shl r14,#0x8
0c1b60  mov r12,0xd50c
0c1b64  mov r13,0xd50a
0c1b68  calls 0x0a438a
0c1b6c  mov 0xd50c,r4
0c1b70  jmpr cc_UC,0x0c1b7a
0c1b72  LAB_0c1b72: mov r8,0xd50a
0c1b76  mov 0xd50c,r8
0c1b7a  LAB_0c1b7a: mov r8,0xd50c
0c1b7e  shr r8,#0x8
0c1b80  mov r6,r8
0c1b82  movb 0xd508,RL6
0c1b86  movbz r12,0x104
0c1b8a  movbz r13,0x115
0c1b8e  calls 0x0a4e94
0c1b92  cmpb RL4,0xd508
0c1b96  jmpr cc_UGT,0x0c1ba0
0c1b98  movb RL6,0x104
0c1b9c  movb 0xd508,RL6
0c1ba0  LAB_0c1ba0: movb RL6,0xd540
0c1ba4  jmpa cc_NE,0x0c1c54
0c1ba8  movbz r12,0x103
0c1bac  movbz r13,0xe5
0c1bb0  calls 0x0a4e94
0c1bb4  movbz r13,RL4
0c1bb6  shl r13,#0x8
0c1bb8  mov r12,r7
0c1bba  movbz r14,0x103
0c1bbe  shl r14,#0x8
0c1bc0  calls 0x0a478a
0c1bc4  mov 0xd63e,r4
0c1bc8  movb RL6,0xd626
0c1bcc  jmpr cc_NE,0x0c1c0a
0c1bce  mov r12,r4
0c1bd0  mov r13,0xd640
0c1bd4  calls 0x0a4ea8
0c1bd8  mov r14,r4
0c1bda  shr r14,#0x8
0c1bdc  mov r12,#0xf02
0c1be0  mov r13,#0x1c
0c1be4  calls 0x0a3002
0c1be8  mov r12,#0x1939
0c1bec  mov r13,#0x1d
0c1bf0  calls 0x0a3168
0c1bf4  movbz r14,RL4
0c1bf6  shl r14,#0x8
0c1bf8  mov r12,0xd640
0c1bfc  mov r13,0xd63e
0c1c00  calls 0x0a438a
0c1c04  mov 0xd640,r4
0c1c08  jmpr cc_UC,0x0c1c12
0c1c0a  LAB_0c1c0a: mov r8,0xd63e
0c1c0e  mov 0xd640,r8
0c1c12  LAB_0c1c12: mov r8,0xd640
0c1c16  shr r8,#0x8
0c1c18  mov r6,r8
0c1c1a  movb 0xd63c,RL6
0c1c1e  movbz r12,0x103
0c1c22  movbz r13,0x114
0c1c26  calls 0x0a4e94
0c1c2a  cmpb RL4,0xd63c
0c1c2e  jmpr cc_ULE,0x0c1c4c
0c1c30  movb RL6,0xd614
0c1c34  cmpb RL6,#0x0
0c1c36  jmpr cc_EQ,0x0c1c3e
0c1c38  movb RL7,0x469
0c1c3c  jmpr cc_NE,0x0c1c4c
0c1c3e  LAB_0c1c3e: movb RL6,0xd615
0c1c42  cmpb RL6,#0x0
0c1c44  jmpr cc_EQ,0x0c1c54
0c1c46  movb RL7,0x46d
0c1c4a  jmpr cc_EQ,0x0c1c54
0c1c4c  LAB_0c1c4c: movb RL6,0x103
0c1c50  movb 0xd63c,RL6
0c1c54  LAB_0c1c54: movb RL6,0xd40c
0c1c58  jmpr cc_NE,0x0c1c90
0c1c5a  movbz r12,0xd510
0c1c5e  movbz r13,0xd508
0c1c62  calls 0x0a4e82
0c1c66  cmpb RL4,0x111
0c1c6a  jmpr cc_UGT,0x0c1c74
0c1c6c  movb RL6,#0x1
0c1c6e  movb 0xd511,RL6
0c1c72  jmpr cc_UC,0x0c1c80
0c1c74  LAB_0c1c74: movb 0xd511,0xff1c
0c1c78  movb RL6,0xd508
0c1c7c  movb 0xd510,RL6
0c1c80  LAB_0c1c80: movb RL6,0xd512
0c1c84  jmpr cc_NE,0x0c1c8a
0c1c86  movb RL6,#0x1
0c1c88  jmpr cc_UC,0x0c1c8c
0c1c8a  LAB_0c1c8a: movb RL6,#0x0
0c1c8c  LAB_0c1c8c: movb 0xd512,RL6
0c1c90  LAB_0c1c90: movb RL6,0xd540
0c1c94  jmpr cc_NE,0x0c1cd2
0c1c96  movbz r12,0xd644
0c1c9a  movbz r13,0xd63c
0c1c9e  calls 0x0a4e82
0c1ca2  cmpb RL4,0x111
0c1ca6  jmpr cc_UGT,0x0c1cb0
0c1ca8  movb RL6,#0x1
0c1caa  movb 0xd645,RL6
0c1cae  jmpr cc_UC,0x0c1cbc
0c1cb0  LAB_0c1cb0: movb 0xd645,0xff1c
0c1cb4  movb RL6,0xd63c
0c1cb8  movb 0xd644,RL6
0c1cbc  LAB_0c1cbc: movb RL6,0xd646
0c1cc0  jmpr cc_NE,0x0c1cc6
0c1cc2  movb RL6,#0x1
0c1cc4  jmpr cc_UC,0x0c1cc8
0c1cc6  LAB_0c1cc6: movb RL6,#0x0
0c1cc8  LAB_0c1cc8: movb 0xd646,RL6
0c1ccc  jmpr cc_UC,0x0c1cd2
0c1cce  LAB_0c1cce: calls 0x0c1570
0c1cd2  LAB_0c1cd2: mov r6,[r0+]
0c1cd4  mov r7,[r0+]
0c1cd6  mov r8,[r0+]
0c1cd8  mov r9,[r0+]
0c1cda  rets
*/
