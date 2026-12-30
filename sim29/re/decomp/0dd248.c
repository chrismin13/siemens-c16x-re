// fuel_tc_cam_params_lookup @ 0dd248  (928 bytes)

/* called by 0dc790: when 0xFD8E.5 enabled, looks up intake & exhaust cam transient wall-film decay
   (0xD49C/0xD4A4) and gain (0xD49E/0xD4A6) vs ECT and mode */

void fuel_tc_cam_params_lookup(short param_1,short param_2)

{
  undefined2 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  short sVar6;
  
  uVar5 = v_fuel_tc_flags;
  if ((uVar5 & 0x20) != 0) {
    sVar6 = DAT_00d4a0;
    if (sVar6 < 1) {
      sVar6 = DAT_00d4a0;
      if (sVar6 < 0) {
        uVar5 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar5 & 0xffbf;
      }
    }
    else {
      uVar5 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar5 | 0x40;
    }
    uVar2 = v_ect;
    lib_axis_set_a_u8(0x1607,0x3d,uVar2);
    if (param_1 == 0) {
      uVar5 = v_fuel_tc_flags;
      if ((uVar5 & 0x40) == 0) {
        uVar2 = v_ect;
        lib_axis_set_a_u8(0x1607,0x3d,uVar2);
        uVar5 = lib_split1d_u8(0x22f6,0x3d);
        DAT_00d49c = uVar5 & 0xff;
        sVar6 = lib_split1d_u8(0x2938,0x3d);
        DAT_00d49e = sVar6 << 8;
      }
      else {
        uVar2 = v_ect;
        lib_axis_set_a_u8(0x1607,0x3d,uVar2);
        sVar6 = lib_split1d_u8(0x230e,0x3d);
        DAT_00d49c = sVar6 << 8;
        sVar6 = lib_split1d_u8(0x2990,0x3d);
        DAT_00d49e = sVar6 << 8;
      }
    }
    else {
      if (param_1 == 1) {
        uVar5 = v_fuel_tc_flags;
        if ((uVar5 & 0x40) == 0) {
          bVar3 = lib_split1d_u8(0x22fe,0x3d);
          bVar4 = lib_split1d_u8(0x2940,0x3d);
        }
        else {
          bVar3 = lib_split1d_u8(0x2316,0x3d);
          bVar4 = lib_split1d_u8(0x2998,0x3d);
        }
      }
      else {
        uVar5 = v_fuel_tc_flags;
        if ((uVar5 & 0x40) == 0) {
          bVar3 = lib_split1d_u8(0x2306,0x3d);
          bVar4 = lib_split1d_u8(0x2948,0x3d);
        }
        else {
          bVar3 = lib_split1d_u8(0x231e,0x3d);
          bVar4 = lib_split1d_u8(0x29a0,0x3d);
        }
      }
      uVar2 = v_rpm_u8;
      lib_axis_set_a_u8(0x13b8,0x3d,uVar2);
      uVar1 = v_air_charge;
      lib_axis_set_b_u16(0x116e,0x3d,uVar1);
      uVar5 = v_fuel_tc_flags;
      if ((uVar5 & 0x40) == 0) {
        uVar5 = lib_split2d_u8((short)&DAT_0f2246,0x3d);
        DAT_00d49c = (uVar5 & 0xff) * (ushort)bVar3;
        uVar5 = lib_split2d_u8(0x2950,0x3d);
        DAT_00d49e = (uVar5 & 0xff) * (ushort)bVar4;
      }
      else {
        uVar5 = lib_split2d_u8((short)&PTR_DAT_0f2286,0x3d);
        DAT_00d49c = (uVar5 & 0xff) * (ushort)bVar3;
        uVar5 = lib_split2d_u8(0x29a8,0x3d);
        DAT_00d49e = (uVar5 & 0xff) * (ushort)bVar4;
      }
    }
    sVar6 = DAT_00d4a8;
    if (sVar6 < 1) {
      sVar6 = DAT_00d4a8;
      if (sVar6 < 0) {
        uVar5 = v_fuel_tc_flags;
        v_fuel_tc_flags = uVar5 & 0xfeff;
      }
    }
    else {
      uVar5 = v_fuel_tc_flags;
      v_fuel_tc_flags = uVar5 | 0x100;
    }
    uVar2 = v_ect;
    lib_axis_set_a_u8(0x1607,0x3d,uVar2);
    if (param_2 == 0) {
      uVar5 = v_fuel_tc_flags;
      if ((uVar5 & 0x100) == 0) {
        sVar6 = lib_split1d_u8((short)&c_tq_flag_fd82_8,0x3d);
        DAT_00d4a4 = sVar6 << 8;
        sVar6 = lib_split1d_u8(0x2888,0x3d);
        DAT_00d4a6 = sVar6 << 8;
      }
      else {
        sVar6 = lib_split1d_u8((short)&DAT_0f22de,0x3d);
        DAT_00d4a4 = sVar6 << 8;
        sVar6 = lib_split1d_u8(0x28e0,0x3d);
        DAT_00d4a6 = sVar6 << 8;
      }
    }
    else if (param_2 == 1) {
      uVar5 = v_fuel_tc_flags;
      if ((uVar5 & 0x100) == 0) {
        sVar6 = lib_split1d_u8((short)&DAT_0f22ce,0x3d);
        DAT_00d4a4 = sVar6 << 8;
        sVar6 = lib_split1d_u8(0x2890,0x3d);
        DAT_00d4a6 = sVar6 << 8;
      }
      else {
        sVar6 = lib_split1d_u8((short)&DAT_0f22e6,0x3d);
        DAT_00d4a4 = sVar6 << 8;
        sVar6 = lib_split1d_u8(0x28e8,0x3d);
        DAT_00d4a6 = sVar6 << 8;
      }
    }
    else {
      uVar5 = v_fuel_tc_flags;
      if ((uVar5 & 0x100) == 0) {
        bVar3 = lib_split1d_u8((short)&DAT_0f22d6,0x3d);
        bVar4 = lib_split1d_u8(0x28d8,0x3d);
        uVar2 = v_rpm_u8;
        lib_axis_set_a_u8(0x13b8,0x3d,uVar2);
        uVar1 = v_air_charge;
        lib_axis_set_b_u16(0x116e,0x3d,uVar1);
        uVar5 = lib_split2d_u8((short)&DAT_0f21c6,0x3d);
        DAT_00d4a4 = (uVar5 & 0xff) * (ushort)bVar3;
        uVar5 = lib_split2d_u8(0x2898,0x3d);
        DAT_00d4a6 = (uVar5 & 0xff) * (ushort)bVar4;
      }
      else {
        bVar3 = lib_split1d_u8((short)&DAT_0f22ee,0x3d);
        bVar4 = lib_split1d_u8(0x2930,0x3d);
        uVar2 = v_rpm_u8;
        lib_axis_set_a_u8(0x13b8,0x3d,uVar2);
        uVar1 = v_air_charge;
        lib_axis_set_b_u16(0x116e,0x3d,uVar1);
        uVar5 = lib_split2d_u8((short)&DAT_0f2206,0x3d);
        DAT_00d4a4 = (uVar5 & 0xff) * (ushort)bVar3;
        uVar5 = lib_split2d_u8(0x28f0,0x3d);
        DAT_00d4a6 = (uVar5 & 0xff) * (ushort)bVar4;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0dd248  mov [-r0],r9
0dd24a  mov [-r0],r8
0dd24c  mov [-r0],r7
0dd24e  mov [-r0],r6
0dd250  mov r8,r13
0dd252  mov r9,r12
0dd254  jb 0xfd8e.0x5,0x0dd25c
0dd258  jmpa cc_UC,0x0dd5de
0dd25c  LAB_0dd25c: mov r4,0xd4a0
0dd260  cmp r4,#0x0
0dd262  jmpr cc_SLE,0x0dd268
0dd264  bset 0xfd8e.0x6
0dd266  jmpr cc_UC,0x0dd272
0dd268  LAB_0dd268: mov r4,0xd4a0
0dd26c  cmp r4,#0x0
0dd26e  jmpr cc_SGE,0x0dd272
0dd270  bclr 0xfd8e.0x6
0dd272  LAB_0dd272: mov r12,#0x1607
0dd276  mov r13,#0x3d
0dd27a  movbz r14,0xe30e
0dd27e  calls 0x0973ea
0dd282  cmp r9,#0x0
0dd284  jmpr cc_NE,0x0dd300
0dd286  jnb 0xfd8e.0x6,0x0dd2c6
0dd28a  mov r12,#0x1607
0dd28e  mov r13,#0x3d
0dd292  movbz r14,0xe30e
0dd296  calls 0x0973ea
0dd29a  mov r12,#0x230e
0dd29e  mov r13,#0x3d
0dd2a2  calls 0x0975ec
0dd2a6  movbz r4,RL4
0dd2a8  shl r4,#0x8
0dd2aa  mov 0xd49c,r4
0dd2ae  mov r12,#0x2990
0dd2b2  mov r13,#0x3d
0dd2b6  calls 0x0975ec
0dd2ba  movbz r4,RL4
0dd2bc  shl r4,#0x8
0dd2be  mov 0xd49e,r4
0dd2c2  jmpa cc_UC,0x0dd410
0dd2c6  LAB_0dd2c6: mov r12,#0x1607
0dd2ca  mov r13,#0x3d
0dd2ce  movbz r14,0xe30e
0dd2d2  calls 0x0973ea
0dd2d6  mov r12,#0x22f6
0dd2da  mov r13,#0x3d
0dd2de  calls 0x0975ec
0dd2e2  movbz r4,RL4
0dd2e4  mov 0xd49c,r4
0dd2e8  mov r12,#0x2938
0dd2ec  mov r13,#0x3d
0dd2f0  calls 0x0975ec
0dd2f4  movbz r4,RL4
0dd2f6  shl r4,#0x8
0dd2f8  mov 0xd49e,r4
0dd2fc  jmpa cc_UC,0x0dd410
0dd300  LAB_0dd300: cmp r9,#0x1
0dd302  jmpr cc_NE,0x0dd344
0dd304  jnb 0xfd8e.0x6,0x0dd326
0dd308  mov r12,#0x2316
0dd30c  mov r13,#0x3d
0dd310  calls 0x0975ec
0dd314  movb RL6,RL4
0dd316  mov r12,#0x2998
0dd31a  mov r13,#0x3d
0dd31e  calls 0x0975ec
0dd322  movb RL7,RL4
0dd324  jmpr cc_UC,0x0dd382
0dd326  LAB_0dd326: mov r12,#0x22fe
0dd32a  mov r13,#0x3d
0dd32e  calls 0x0975ec
0dd332  movb RL6,RL4
0dd334  mov r12,#0x2940
0dd338  mov r13,#0x3d
0dd33c  calls 0x0975ec
0dd340  movb RL7,RL4
0dd342  jmpr cc_UC,0x0dd382
0dd344  LAB_0dd344: jnb 0xfd8e.0x6,0x0dd366
0dd348  mov r12,#0x231e
0dd34c  mov r13,#0x3d
0dd350  calls 0x0975ec
0dd354  movb RL6,RL4
0dd356  mov r12,#0x29a0
0dd35a  mov r13,#0x3d
0dd35e  calls 0x0975ec
0dd362  movb RL7,RL4
0dd364  jmpr cc_UC,0x0dd382
0dd366  LAB_0dd366: mov r12,#0x2306
0dd36a  mov r13,#0x3d
0dd36e  calls 0x0975ec
0dd372  movb RL6,RL4
0dd374  mov r12,#0x2948
0dd378  mov r13,#0x3d
0dd37c  calls 0x0975ec
0dd380  movb RL7,RL4
0dd382  LAB_0dd382: mov r12,#0x13b8
0dd386  mov r13,#0x3d
0dd38a  movbz r14,0xe2c0
0dd38e  calls 0x0973ea
0dd392  mov r12,#0x116e
0dd396  mov r13,#0x3d
0dd39a  mov r14,0xd046
0dd39e  calls 0x097440
0dd3a2  jnb 0xfd8e.0x6,0x0dd3dc
0dd3a6  mov r12,#0x2286
0dd3aa  mov r13,#0x3d
0dd3ae  calls 0x097624
0dd3b2  movbz r4,RL4
0dd3b4  movbz r5,RL6
0dd3b6  mul r4,r5
0dd3b8  mov r4,0xfe0e
0dd3bc  mov 0xd49c,r4
0dd3c0  mov r12,#0x29a8
0dd3c4  mov r13,#0x3d
0dd3c8  calls 0x097624
0dd3cc  movbz r4,RL4
0dd3ce  movbz r5,RL7
0dd3d0  mulu r4,r5
0dd3d2  mov r4,0xfe0e
0dd3d6  mov 0xd49e,r4
0dd3da  jmpr cc_UC,0x0dd410
0dd3dc  LAB_0dd3dc: mov r12,#0x2246
0dd3e0  mov r13,#0x3d
0dd3e4  calls 0x097624
0dd3e8  movbz r4,RL4
0dd3ea  movbz r5,RL6
0dd3ec  mul r4,r5
0dd3ee  mov r4,0xfe0e
0dd3f2  mov 0xd49c,r4
0dd3f6  mov r12,#0x2950
0dd3fa  mov r13,#0x3d
0dd3fe  calls 0x097624
0dd402  movbz r4,RL4
0dd404  movbz r5,RL7
0dd406  mulu r4,r5
0dd408  mov r4,0xfe0e
0dd40c  mov 0xd49e,r4
0dd410  LAB_0dd410: mov r4,0xd4a8
0dd414  cmp r4,#0x0
0dd416  jmpr cc_SLE,0x0dd41c
0dd418  bset 0xfd8e.0x8
0dd41a  jmpr cc_UC,0x0dd426
0dd41c  LAB_0dd41c: mov r4,0xd4a8
0dd420  cmp r4,#0x0
0dd422  jmpr cc_SGE,0x0dd426
0dd424  bclr 0xfd8e.0x8
0dd426  LAB_0dd426: mov r12,#0x1607
0dd42a  mov r13,#0x3d
0dd42e  movbz r14,0xe30e
0dd432  calls 0x0973ea
0dd436  cmp r8,#0x0
0dd438  jmpr cc_NE,0x0dd46e
0dd43a  jnb 0xfd8e.0x8,0x0dd442
0dd43e  jmpa cc_UC,0x0dd5b6
0dd442  LAB_0dd442: mov r12,#0x22c6
0dd446  mov r13,#0x3d
0dd44a  calls 0x0975ec
0dd44e  movbz r4,RL4
0dd450  shl r4,#0x8
0dd452  mov 0xd4a4,r4
0dd456  mov r12,#0x2888
0dd45a  mov r13,#0x3d
0dd45e  calls 0x0975ec
0dd462  movbz r4,RL4
0dd464  shl r4,#0x8
0dd466  mov 0xd4a6,r4
0dd46a  jmpa cc_UC,0x0dd5de
0dd46e  LAB_0dd46e: cmp r8,#0x1
0dd470  jmpr cc_NE,0x0dd4ce
0dd472  jnb 0xfd8e.0x8,0x0dd4a2
0dd476  mov r12,#0x22e6
0dd47a  mov r13,#0x3d
0dd47e  calls 0x0975ec
0dd482  movbz r4,RL4
0dd484  shl r4,#0x8
0dd486  mov 0xd4a4,r4
0dd48a  mov r12,#0x28e8
0dd48e  mov r13,#0x3d
0dd492  calls 0x0975ec
0dd496  movbz r4,RL4
0dd498  shl r4,#0x8
0dd49a  mov 0xd4a6,r4
0dd49e  jmpa cc_UC,0x0dd5de
0dd4a2  LAB_0dd4a2: mov r12,#0x22ce
0dd4a6  mov r13,#0x3d
0dd4aa  calls 0x0975ec
0dd4ae  movbz r4,RL4
0dd4b0  shl r4,#0x8
0dd4b2  mov 0xd4a4,r4
0dd4b6  mov r12,#0x2890
0dd4ba  mov r13,#0x3d
0dd4be  calls 0x0975ec
0dd4c2  movbz r4,RL4
0dd4c4  shl r4,#0x8
0dd4c6  mov 0xd4a6,r4
0dd4ca  jmpa cc_UC,0x0dd5de
0dd4ce  LAB_0dd4ce: jnb 0xfd8e.0x8,0x0dd544
0dd4d2  mov r12,#0x22ee
0dd4d6  mov r13,#0x3d
0dd4da  calls 0x0975ec
0dd4de  movb RL6,RL4
0dd4e0  mov r12,#0x2930
0dd4e4  mov r13,#0x3d
0dd4e8  calls 0x0975ec
0dd4ec  movb RL7,RL4
0dd4ee  mov r12,#0x13b8
0dd4f2  mov r13,#0x3d
0dd4f6  movbz r14,0xe2c0
0dd4fa  calls 0x0973ea
0dd4fe  mov r12,#0x116e
0dd502  mov r13,#0x3d
0dd506  mov r14,0xd046
0dd50a  calls 0x097440
0dd50e  mov r12,#0x2206
0dd512  mov r13,#0x3d
0dd516  calls 0x097624
0dd51a  movbz r4,RL4
0dd51c  movbz r5,RL6
0dd51e  mul r4,r5
0dd520  mov r4,0xfe0e
0dd524  mov 0xd4a4,r4
0dd528  mov r12,#0x28f0
0dd52c  mov r13,#0x3d
0dd530  calls 0x097624
0dd534  movbz r4,RL4
0dd536  movbz r5,RL7
0dd538  mulu r4,r5
0dd53a  mov r4,0xfe0e
0dd53e  mov 0xd4a6,r4
0dd542  jmpr cc_UC,0x0dd5de
0dd544  LAB_0dd544: mov r12,#0x22d6
0dd548  mov r13,#0x3d
0dd54c  calls 0x0975ec
0dd550  movb RL6,RL4
0dd552  mov r12,#0x28d8
0dd556  mov r13,#0x3d
0dd55a  calls 0x0975ec
0dd55e  movb RL7,RL4
0dd560  mov r12,#0x13b8
0dd564  mov r13,#0x3d
0dd568  movbz r14,0xe2c0
0dd56c  calls 0x0973ea
0dd570  mov r12,#0x116e
0dd574  mov r13,#0x3d
0dd578  mov r14,0xd046
0dd57c  calls 0x097440
0dd580  mov r12,#0x21c6
0dd584  mov r13,#0x3d
0dd588  calls 0x097624
0dd58c  movbz r4,RL4
0dd58e  movbz r5,RL6
0dd590  mul r4,r5
0dd592  mov r4,0xfe0e
0dd596  mov 0xd4a4,r4
0dd59a  mov r12,#0x2898
0dd59e  mov r13,#0x3d
0dd5a2  calls 0x097624
0dd5a6  movbz r4,RL4
0dd5a8  movbz r5,RL7
0dd5aa  mulu r4,r5
0dd5ac  mov r4,0xfe0e
0dd5b0  mov 0xd4a6,r4
0dd5b4  jmpr cc_UC,0x0dd5de
0dd5b6  LAB_0dd5b6: mov r12,#0x22de
0dd5ba  mov r13,#0x3d
0dd5be  calls 0x0975ec
0dd5c2  movbz r4,RL4
0dd5c4  shl r4,#0x8
0dd5c6  mov 0xd4a4,r4
0dd5ca  mov r12,#0x28e0
0dd5ce  mov r13,#0x3d
0dd5d2  calls 0x0975ec
0dd5d6  movbz r4,RL4
0dd5d8  shl r4,#0x8
0dd5da  mov 0xd4a6,r4
0dd5de  LAB_0dd5de: mov r6,[r0+]
0dd5e0  mov r7,[r0+]
0dd5e2  mov r8,[r0+]
0dd5e4  mov r9,[r0+]
0dd5e6  ret
*/
