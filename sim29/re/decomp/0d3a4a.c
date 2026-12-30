// fuel_rpm_cyl_cut_seg @ 0d3a4a  (268 bytes)

/* Segment (task 0x09 0d273e) staged high-RPM selective cylinder fuel-cut: stage-1 4992 rpm
   (0xF1C8B, hyst 96) & stage-2 5792 rpm (0xF1C8D, hyst 96), looks up 4-cyl cut patterns
   0xF57D8..0xF581C -> 0xFD74.6/.7/.8 */

void fuel_rpm_cyl_cut_seg(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x8000) == 0) {
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xffbf;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xff7f;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xfeff;
    return;
  }
  bVar1 = v_rpm_u8;
  if (c_fuel_cut_rpm_stg1 < bVar1) {
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 | 0x200;
  }
  else {
    bVar7 = lib_sub_sat_u8(c_fuel_cut_rpm_stg1,DAT_0f1c8c);
    bVar1 = v_rpm_u8;
    bVar2 = v_rpm_u8;
    if (bVar7 != bVar2 && bVar1 <= bVar7) {
      uVar4 = DAT_00fd74;
      DAT_00fd74 = uVar4 & 0xfdff;
    }
  }
  bVar1 = v_rpm_u8;
  if (c_fuel_cut_rpm_stg2 < bVar1) {
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 | 0x400;
  }
  else {
    bVar7 = lib_sub_sat_u8(c_fuel_cut_rpm_stg2,(undefined1)DAT_0f1c8e);
    bVar1 = v_rpm_u8;
    bVar2 = v_rpm_u8;
    if (bVar7 != bVar2 && bVar1 <= bVar7) {
      uVar4 = DAT_00fd74;
      DAT_00fd74 = uVar4 & 0xfbff;
    }
  }
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x400) != 0) {
    uVar3 = DAT_00e2c3;
    lib_axis_idx_a_u8(0x14df,0x3d,uVar3);
    lib_split1d_step_u8((short)&DAT_0f181c,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xffbf | uVar6 & 0x40;
    lib_split1d_step_u8((short)&DAT_0f17dc,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xff7f | ((uVar6 & 0x40) >> 6) << 7;
    lib_split1d_step_u8((short)&DAT_0f17e4,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xfeff | ((uVar6 & 0x40) >> 6) << 8;
    return;
  }
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x200) != 0) {
    uVar3 = DAT_00e2c3;
    lib_axis_idx_a_u8(0x14df,0x3d,uVar3);
    lib_split1d_step_u8((short)&DAT_0f1818,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xffbf | uVar6 & 0x40;
    lib_split1d_step_u8((short)&DAT_0f17d8,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xff7f | ((uVar6 & 0x40) >> 6) << 7;
    lib_split1d_step_u8((short)&DAT_0f17e0,0x3d);
    uVar5 = PSW;
    uVar4 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
    uVar5 = DAT_00fd74;
    uVar6 = PSW;
    uVar4 = DAT_00fd74;
    DAT_00fd74 = uVar4 & 0xfeff | ((uVar6 & 0x40) >> 6) << 8;
    return;
  }
  uVar4 = DAT_00fd74;
  DAT_00fd74 = uVar4 & 0xffbf;
  uVar4 = DAT_00fd74;
  DAT_00fd74 = uVar4 & 0xff7f;
  uVar4 = DAT_00fd74;
  DAT_00fd74 = uVar4 & 0xfeff;
  return;
}


/* ---- disassembly ----
0d3a4a  jb 0xfd30.0xf,0x0d3a52
0d3a4e  jmpa cc_UC,0x0d3b4e
0d3a52  LAB_0d3a52: movb RL4,0xe2c0
0d3a56  cmpb RL4,0x1c8b
0d3a5a  jmpr cc_ULE,0x0d3a60
0d3a5c  bset 0xfd74.0x9
0d3a5e  jmpr cc_UC,0x0d3a74
0d3a60  LAB_0d3a60: movbz r12,0x1c8b
0d3a64  movbz r13,0x1c8c
0d3a68  calls 0x099064
0d3a6c  cmpb RL4,0xe2c0
0d3a70  jmpr cc_ULE,0x0d3a74
0d3a72  bclr 0xfd74.0x9
0d3a74  LAB_0d3a74: movb RL4,0xe2c0
0d3a78  cmpb RL4,0x1c8d
0d3a7c  jmpr cc_ULE,0x0d3a82
0d3a7e  bset 0xfd74.0xa
0d3a80  jmpr cc_UC,0x0d3a96
0d3a82  LAB_0d3a82: movbz r12,0x1c8d
0d3a86  movbz r13,0x1c8e
0d3a8a  calls 0x099064
0d3a8e  cmpb RL4,0xe2c0
0d3a92  jmpr cc_ULE,0x0d3a96
0d3a94  bclr 0xfd74.0xa
0d3a96  LAB_0d3a96: jnb 0xfd74.0xa,0x0d3aee
0d3a9a  mov r12,#0x14df
0d3a9e  mov r13,#0x3d
0d3aa2  movbz r14,0xe2c3
0d3aa6  calls 0x097756
0d3aaa  mov r12,#0x181c
0d3aae  mov r13,#0x3d
0d3ab2  calls 0x097722
0d3ab6  cmpb RL4,#0x0
0d3ab8  bmovn 0xff10.0x6,0xff10.0x3
0d3abc  bmov 0xfd74.0x6,0xff10.0x6
0d3ac0  mov r12,#0x17dc
0d3ac4  mov r13,#0x3d
0d3ac8  calls 0x097722
0d3acc  cmpb RL4,#0x0
0d3ace  bmovn 0xff10.0x6,0xff10.0x3
0d3ad2  bmov 0xfd74.0x7,0xff10.0x6
0d3ad6  mov r12,#0x17e4
0d3ada  mov r13,#0x3d
0d3ade  calls 0x097722
0d3ae2  cmpb RL4,#0x0
0d3ae4  bmovn 0xff10.0x6,0xff10.0x3
0d3ae8  bmov 0xfd74.0x8,0xff10.0x6
0d3aec  rets
0d3aee  LAB_0d3aee: jnb 0xfd74.0x9,0x0d3b46
0d3af2  mov r12,#0x14df
0d3af6  mov r13,#0x3d
0d3afa  movbz r14,0xe2c3
0d3afe  calls 0x097756
0d3b02  mov r12,#0x1818
0d3b06  mov r13,#0x3d
0d3b0a  calls 0x097722
0d3b0e  cmpb RL4,#0x0
0d3b10  bmovn 0xff10.0x6,0xff10.0x3
0d3b14  bmov 0xfd74.0x6,0xff10.0x6
0d3b18  mov r12,#0x17d8
0d3b1c  mov r13,#0x3d
0d3b20  calls 0x097722
0d3b24  cmpb RL4,#0x0
0d3b26  bmovn 0xff10.0x6,0xff10.0x3
0d3b2a  bmov 0xfd74.0x7,0xff10.0x6
0d3b2e  mov r12,#0x17e0
0d3b32  mov r13,#0x3d
0d3b36  calls 0x097722
0d3b3a  cmpb RL4,#0x0
0d3b3c  bmovn 0xff10.0x6,0xff10.0x3
0d3b40  bmov 0xfd74.0x8,0xff10.0x6
0d3b44  rets
0d3b46  LAB_0d3b46: bclr 0xfd74.0x6
0d3b48  bclr 0xfd74.0x7
0d3b4a  bclr 0xfd74.0x8
0d3b4c  rets
0d3b4e  LAB_0d3b4e: bclr 0xfd74.0x6
0d3b50  bclr 0xfd74.0x7
0d3b52  bclr 0xfd74.0x8
0d3b54  rets
*/
