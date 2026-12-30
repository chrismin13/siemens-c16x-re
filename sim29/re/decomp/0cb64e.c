// misf_test_pattern_inject @ 0cb64e  (650 bytes)

/* Segment group B (0d273e, 650B): factory calibration misfire injector (gated by 0xF229D, 0 on
   Focus/Morgan, 1 on Caterham with cuts off); reads 16x16 pattern 0x93568 (0xF5C40) and calls
   0cb90c/0cb952 */

void misf_test_pattern_inject(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  char cVar5;
  undefined2 uVar6;
  short sVar7;
  short sVar8;
  
  if ((c_misf_test_inj_en == '\0') || (cVar5 = DAT_00e2c3, DAT_00f3f3 != cVar5)) {
    uVar3 = v_misf_flags_a;
    v_misf_flags_a = uVar3 & 0xefff;
    DAT_00f3f2 = 0;
    uVar3 = v_misf_flags_a;
    v_misf_flags_a = uVar3 & 0xdfff;
    uVar3 = v_misf_flags_a;
    v_misf_flags_a = uVar3 & 0xf7ff;
    DAT_00f6d0 = 0;
    sVar7 = DAT_00f6ce;
    if (sVar7 != 0) {
      DAT_00f6ce = 0;
      DAT_00f6cc = 0;
      uVar3 = v_ign_coil_cut_lat;
      v_ign_coil_cut_lat = uVar3 & 0xff;
    }
    sVar7 = DAT_00f6ca;
    if (sVar7 != 0) {
      DAT_00f6ca = 0;
    }
  }
  else {
    cVar5 = DAT_00e2c3;
    DAT_00f3f3 = cVar5 + 1;
    if (3 < DAT_00f3f3) {
      DAT_00f3f3 = cVar5 - 3;
    }
    uVar3 = v_misf_flags_a;
    if (((uVar3 & 0x1000) == 0) && (DAT_00f3f3 == DAT_0f1dd1)) {
      uVar3 = v_misf_flags_a;
      v_misf_flags_a = uVar3 | 0x1000;
      DAT_00f3f4 = 0xf < v_inj_start_tooth;
      if (0x2d < v_inj_start_tooth) {
        DAT_00f3f4 = 2;
      }
      if (0x4b < v_inj_start_tooth) {
        DAT_00f3f4 = 3;
      }
      DAT_00f3f6 = DAT_00f3f4;
      uVar1 = v_ign_angle_cyl_int;
      uVar2 = DAT_00e14a;
      uVar6 = lib_max_u16(uVar1,uVar2);
      uVar1 = DAT_00e14b;
      uVar6 = lib_max_u16(uVar6,uVar1);
      uVar1 = DAT_00e14c;
      sVar7 = lib_max_u16(uVar6,uVar1);
      DAT_00f3f5 = 3;
      uVar4 = v_ign_dwell_ticks;
      uVar6 = v_rpm_u16;
      sVar8 = lib_muldiv_u16_rnd_sat(uVar4,uVar6,0x5b70);
      if (sVar8 + sVar7 + -0x3f < 0xf0) {
        DAT_00f3f5 = DAT_00f3f5 + 1;
      }
      DAT_00f3f7 = DAT_00f3f5;
    }
    uVar3 = v_misf_flags_a;
    if ((uVar3 & 0x1000) == 0) {
      uVar3 = v_misf_flags_a;
      v_misf_flags_a = uVar3 & 0xdfff;
      DAT_00f3f2 = 0;
    }
    else if (DAT_0f2294 == '\0') {
      cVar5 = lib_step2d_u8_x8y8(0x7568,DAT_00f3f2,DAT_00f3f2 & 0xf);
      if (cVar5 == '\0') {
        uVar3 = v_misf_flags_a;
        v_misf_flags_a = uVar3 | 0x2000;
      }
      else {
        uVar3 = v_misf_flags_a;
        v_misf_flags_a = uVar3 & 0xdfff;
      }
      DAT_00f3f2 = DAT_00f3f2 + 1;
    }
    else {
      if (DAT_00f3f2 == 0) {
        uVar3 = v_misf_flags_a;
        v_misf_flags_a = uVar3 | 0x2000;
        DAT_00f3f2 = DAT_0f1c15;
      }
      else {
        uVar3 = v_misf_flags_a;
        v_misf_flags_a = uVar3 & 0xdfff;
      }
      if (DAT_00f3f2 != 0) {
        DAT_00f3f2 = DAT_00f3f2 - 1;
      }
    }
    sVar7 = DAT_00f6d0;
    DAT_00f6d0 = sVar7 << 1;
    uVar3 = v_misf_flags_a;
    if ((uVar3 & 0x2000) == 0) {
      uVar3 = DAT_00f6d0;
      DAT_00f6d0 = uVar3 & 0xfffe;
    }
    else {
      DAT_00f6d0 = sVar7 << 1 | 1;
    }
    uVar3 = v_misf_flags_a;
    v_misf_flags_a = uVar3 & 0xf7ff;
    if (((DAT_0f227c != '\0') || (DAT_0f226d != '\0')) && (uVar3 = DAT_00f6d0, (uVar3 & 2) != 0)) {
      uVar3 = v_misf_flags_a;
      v_misf_flags_a = uVar3 | 0x800;
    }
    DAT_00f3f4 = 0xf < v_inj_start_tooth;
    if (0x2d < v_inj_start_tooth) {
      DAT_00f3f4 = 2;
    }
    if (0x4b < v_inj_start_tooth) {
      DAT_00f3f4 = 3;
    }
    for (; DAT_00f3f4 < DAT_00f3f6; DAT_00f3f6 = DAT_00f3f6 - 1) {
      misf_test_fuel_cut_set(DAT_00f3f6);
    }
    misf_test_fuel_cut_set(DAT_00f3f4);
    DAT_00f3f6 = DAT_00f3f4;
    uVar1 = v_ign_angle_cyl_int;
    uVar2 = DAT_00e14a;
    uVar6 = lib_max_u16(uVar1,uVar2);
    uVar1 = DAT_00e14b;
    uVar6 = lib_max_u16(uVar6,uVar1);
    uVar1 = DAT_00e14c;
    sVar7 = lib_max_u16(uVar6,uVar1);
    DAT_00f3f5 = 3;
    uVar4 = v_ign_dwell_ticks;
    uVar6 = v_rpm_u16;
    sVar8 = lib_muldiv_u16_rnd_sat(uVar4,uVar6,0x5b70);
    if (sVar8 + sVar7 + -0x3f < 0xf0) {
      DAT_00f3f5 = DAT_00f3f5 + 1;
    }
    for (; DAT_00f3f5 < DAT_00f3f7; DAT_00f3f7 = DAT_00f3f7 - 1) {
      misf_test_ign_cut_set(DAT_00f3f7);
    }
    misf_test_ign_cut_set(DAT_00f3f5);
    DAT_00f3f7 = DAT_00f3f5;
  }
  cVar5 = DAT_00e2c3;
  DAT_00f3f3 = cVar5 + 1;
  if (3 < DAT_00f3f3) {
    DAT_00f3f3 = cVar5 - 3;
  }
  return;
}


/* ---- disassembly ----
0cb64e  mov [-r0],r9
0cb650  movb RL4,0x229d
0cb654  cmpb RL4,#0x0
0cb656  jmpa cc_EQ,0x0cb88a
0cb65a  movb RL5,0xf3f3
0cb65e  cmpb RL5,0xe2c3
0cb662  jmpa cc_NE,0x0cb88a
0cb666  movb RL3,0xe2c3
0cb66a  addb RL3,#0x1
0cb66c  movb 0xf3f3,RL3
0cb670  cmpb RL3,#0x4
0cb672  jmpr cc_C,0x0cb67a
0cb674  subb RL3,#0x4
0cb676  movb 0xf3f3,RL3
0cb67a  LAB_0cb67a: jb 0xfd54.0xc,0x0cb71c
0cb67e  movb RL4,0xf3f3
0cb682  cmpb RL4,0x1dd1
0cb686  jmpr cc_NE,0x0cb71c
0cb688  bset 0xfd54.0xc
0cb68a  movb 0xf3f4,0xff1c
0cb68e  movb RL5,0xf553
0cb692  cmpb RL5,#0xf
0cb696  jmpr cc_ULE,0x0cb69e
0cb698  movb RL5,#0x1
0cb69a  movb 0xf3f4,RL5
0cb69e  LAB_0cb69e: movb RL4,0xf553
0cb6a2  cmpb RL4,#0x2d
0cb6a6  jmpr cc_ULE,0x0cb6ae
0cb6a8  movb RL4,#0x2
0cb6aa  movb 0xf3f4,RL4
0cb6ae  LAB_0cb6ae: movb RL4,0xf553
0cb6b2  cmpb RL4,#0x4b
0cb6b6  jmpr cc_ULE,0x0cb6be
0cb6b8  movb RL4,#0x3
0cb6ba  movb 0xf3f4,RL4
0cb6be  LAB_0cb6be: movb RL4,0xf3f4
0cb6c2  movb 0xf3f6,RL4
0cb6c6  movbz r12,0xe149
0cb6ca  movbz r13,0xe14a
0cb6ce  calls 0x098a34
0cb6d2  mov r9,r4
0cb6d4  mov r12,r9
0cb6d6  movbz r13,0xe14b
0cb6da  calls 0x098a34
0cb6de  mov r9,r4
0cb6e0  mov r12,r9
0cb6e2  movbz r13,0xe14c
0cb6e6  calls 0x098a34
0cb6ea  mov r9,r4
0cb6ec  movb RL4,#0x3
0cb6ee  movb 0xf3f5,RL4
0cb6f2  mov r12,0xf888
0cb6f6  mov r13,0xd198
0cb6fa  mov r14,#0x5b70
0cb6fe  calls 0x098794
0cb702  mov r5,r9
0cb704  sub r5,#0x3f
0cb708  add r4,r5
0cb70a  cmp r4,#0xf0
0cb70e  jmpr cc_SGE,0x0cb714
0cb710  subb 0xf3f5,0xff1e
0cb714  LAB_0cb714: movb RL4,0xf3f5
0cb718  movb 0xf3f7,RL4
0cb71c  LAB_0cb71c: jnb 0xfd54.0xc,0x0cb774
0cb720  movb RL4,0x2294
0cb724  cmpb RL4,#0x0
0cb726  jmpr cc_EQ,0x0cb74e
0cb728  movb RL5,0xf3f2
0cb72c  cmpb RL5,#0x0
0cb72e  jmpr cc_ULE,0x0cb734
0cb730  bclr 0xfd54.0xd
0cb732  jmpr cc_UC,0x0cb73e
0cb734  LAB_0cb734: bset 0xfd54.0xd
0cb736  movb RL4,0x1c15
0cb73a  movb 0xf3f2,RL4
0cb73e  LAB_0cb73e: movb RL4,0xf3f2
0cb742  cmpb RL4,#0x0
0cb744  jmpr cc_ULE,0x0cb77a
0cb746  subb RL4,#0x1
0cb748  movb 0xf3f2,RL4
0cb74c  jmpr cc_UC,0x0cb77a
0cb74e  LAB_0cb74e: movbz r9,0xf3f2
0cb752  and r9,#0xf
0cb756  mov r12,#0x7568
0cb75a  movbz r13,0xf3f2
0cb75e  mov r14,r9
0cb760  calls 0x0983a4
0cb764  cmpb RL4,#0x0
0cb766  jmpr cc_NE,0x0cb76c
0cb768  bset 0xfd54.0xd
0cb76a  jmpr cc_UC,0x0cb76e
0cb76c  LAB_0cb76c: bclr 0xfd54.0xd
0cb76e  LAB_0cb76e: subb 0xf3f2,0xff1e
0cb772  jmpr cc_UC,0x0cb77a
0cb774  LAB_0cb774: bclr 0xfd54.0xd
0cb776  movb 0xf3f2,0xff1c
0cb77a  LAB_0cb77a: mov r4,0xf6d0
0cb77e  shl r4,#0x1
0cb780  mov 0xf6d0,r4
0cb784  jnb 0xfd54.0xd,0x0cb790
0cb788  or r4,#0x1
0cb78a  mov 0xf6d0,r4
0cb78e  jmpr cc_UC,0x0cb798
0cb790  LAB_0cb790: mov r4,#0xfffe
0cb794  and 0xf6d0,r4
0cb798  LAB_0cb798: bclr 0xfd54.0xb
0cb79a  movb RL4,0x227c
0cb79e  cmpb RL4,#0x0
0cb7a0  jmpr cc_NE,0x0cb7aa
0cb7a2  movb RL5,0x226d
0cb7a6  cmpb RL5,#0x0
0cb7a8  jmpr cc_EQ,0x0cb7b6
0cb7aa  LAB_0cb7aa: mov r4,0xf6d0
0cb7ae  and r4,#0x2
0cb7b0  cmp r4,#0x0
0cb7b2  jmpr cc_EQ,0x0cb7b6
0cb7b4  bset 0xfd54.0xb
0cb7b6  LAB_0cb7b6: movb 0xf3f4,0xff1c
0cb7ba  movb RL4,0xf553
0cb7be  cmpb RL4,#0xf
0cb7c2  jmpr cc_ULE,0x0cb7ca
0cb7c4  movb RL4,#0x1
0cb7c6  movb 0xf3f4,RL4
0cb7ca  LAB_0cb7ca: movb RL4,0xf553
0cb7ce  cmpb RL4,#0x2d
0cb7d2  jmpr cc_ULE,0x0cb7da
0cb7d4  movb RL4,#0x2
0cb7d6  movb 0xf3f4,RL4
0cb7da  LAB_0cb7da: movb RL4,0xf553
0cb7de  cmpb RL4,#0x4b
0cb7e2  jmpr cc_ULE,0x0cb7f8
0cb7e4  movb RL4,#0x3
0cb7e6  movb 0xf3f4,RL4
0cb7ea  jmpr cc_UC,0x0cb7f8
0cb7ec  LAB_0cb7ec: movbz r12,0xf3f6
0cb7f0  calls 0x0cb90c
0cb7f4  addb 0xf3f6,0xff1e
0cb7f8  LAB_0cb7f8: movb RL4,0xf3f6
0cb7fc  cmpb RL4,0xf3f4
0cb800  jmpr cc_UGT,0x0cb7ec
0cb802  movbz r12,0xf3f4
0cb806  calls 0x0cb90c
0cb80a  movb RL4,0xf3f4
0cb80e  movb 0xf3f6,RL4
0cb812  movbz r12,0xe149
0cb816  movbz r13,0xe14a
0cb81a  calls 0x098a34
0cb81e  mov r9,r4
0cb820  mov r12,r9
0cb822  movbz r13,0xe14b
0cb826  calls 0x098a34
0cb82a  mov r9,r4
0cb82c  mov r12,r9
0cb82e  movbz r13,0xe14c
0cb832  calls 0x098a34
0cb836  mov r9,r4
0cb838  movb RL4,#0x3
0cb83a  movb 0xf3f5,RL4
0cb83e  mov r12,0xf888
0cb842  mov r13,0xd198
0cb846  mov r14,#0x5b70
0cb84a  calls 0x098794
0cb84e  mov r5,r9
0cb850  sub r5,#0x3f
0cb854  add r4,r5
0cb856  cmp r4,#0xf0
0cb85a  jmpr cc_SGE,0x0cb86e
0cb85c  subb 0xf3f5,0xff1e
0cb860  jmpr cc_UC,0x0cb86e
0cb862  LAB_0cb862: movbz r12,0xf3f7
0cb866  calls 0x0cb952
0cb86a  addb 0xf3f7,0xff1e
0cb86e  LAB_0cb86e: movb RL4,0xf3f7
0cb872  cmpb RL4,0xf3f5
0cb876  jmpr cc_UGT,0x0cb862
0cb878  movbz r12,0xf3f5
0cb87c  calls 0x0cb952
0cb880  movb RL4,0xf3f5
0cb884  movb 0xf3f7,RL4
0cb888  jmpr cc_UC,0x0cb8c0
0cb88a  LAB_0cb88a: bclr 0xfd54.0xc
0cb88c  movb 0xf3f2,0xff1c
0cb890  bclr 0xfd54.0xd
0cb892  bclr 0xfd54.0xb
0cb894  mov 0xf6d0,0xff1c
0cb898  mov r4,0xf6ce
0cb89c  cmp r4,#0x0
0cb89e  jmpr cc_EQ,0x0cb8b4
0cb8a0  mov 0xf6ce,0xff1c
0cb8a4  mov 0xf6cc,0xff1c
0cb8a8  mov r4,0xfdcc
0cb8ac  and r4,#0xff
0cb8b0  mov 0xfdcc,r4
0cb8b4  LAB_0cb8b4: mov r4,0xf6ca
0cb8b8  cmp r4,#0x0
0cb8ba  jmpr cc_EQ,0x0cb8c0
0cb8bc  mov 0xf6ca,0xff1c
0cb8c0  LAB_0cb8c0: movb RL4,0xe2c3
0cb8c4  addb RL4,#0x1
0cb8c6  movb 0xf3f3,RL4
0cb8ca  cmpb RL4,#0x4
0cb8cc  jmpr cc_C,0x0cb8d4
0cb8ce  subb RL4,#0x4
0cb8d0  movb 0xf3f3,RL4
0cb8d4  LAB_0cb8d4: mov r9,[r0+]
0cb8d6  rets
*/
