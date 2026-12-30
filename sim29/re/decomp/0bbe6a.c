// cam_diag_enable_cond @ 0bbe6a  (264 bytes)

/* Evaluates cam tracking & active-test diagnostic enable conditions (settle count 0xF192C, oil
   0xF2027..0xF2021, rpm 0xE1A5..0xE1A6; S75 twin 0bf472) */

void cam_diag_enable_cond(void)

{
  bool bVar1;
  bool bVar2;
  short sVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  ushort uVar8;
  
  cVar4 = DAT_00cc79;
  if (cVar4 == '\0') {
    DAT_00e1a7 = 0;
    bVar1 = false;
  }
  else {
    bVar5 = DAT_00e1a7;
    if (bVar5 < c_cam_diag_settle_cnt) {
      cVar4 = DAT_00e1a7;
      DAT_00e1a7 = cVar4 + '\x01';
      bVar1 = false;
    }
    else {
      bVar1 = true;
    }
  }
  cVar4 = DAT_00cd8f;
  if (cVar4 == '\0') {
    DAT_00e1a8 = 0;
    bVar2 = false;
  }
  else {
    bVar5 = DAT_00e1a8;
    if (bVar5 < c_cam_diag_settle_cnt) {
      cVar4 = DAT_00e1a8;
      DAT_00e1a8 = cVar4 + '\x01';
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
  }
  uVar8 = v_cam_flags_a;
  if ((uVar8 & 0x4000) == 0) {
    bVar7 = v_rpm_u8;
    bVar5 = v_cam_diag_rpm_min;
    if (bVar5 <= bVar7) {
      bVar5 = v_cam_diag_rpm_max;
      bVar6 = v_cam_diag_rpm_max;
      if (((bVar7 == bVar6 || bVar7 < bVar5) && (bVar5 = DAT_00e2d4, c_cam_diag_oil_min <= bVar5))
         && (bVar5 <= c_cam_diag_oil_max)) {
        cVar4 = DAT_00cc64;
        if (((cVar4 == '\0') && (cVar4 = DAT_00cc36, cVar4 != '\0')) && (bVar1)) {
          DAT_00cc66 = 0;
        }
        else {
          DAT_00cc66 = 1;
        }
        cVar4 = DAT_00cd7a;
        if (((cVar4 == '\0') && (cVar4 = DAT_00cd4c, cVar4 != '\0')) && (bVar2)) {
          DAT_00cd7c = 0;
        }
        else {
          DAT_00cd7c = 1;
        }
        goto LAB_0bbf24;
      }
    }
  }
  DAT_00cc66 = 1;
  DAT_00cd7c = 1;
LAB_0bbf24:
  sVar3 = v_cam_ctrl_state;
  if (((((sVar3 == 2) && (bVar5 = v_rpm_u8, DAT_0f1d04 <= bVar5)) && (bVar5 <= DAT_0f1cf5)) &&
      ((bVar5 = DAT_00e2d4, DAT_0f202a <= bVar5 && (bVar5 <= DAT_0f2025)))) &&
     ((uVar8 = v_inj_cut_flags, (uVar8 & 0x1000) == 0 &&
      ((uVar8 = v_mon_state_flags, (uVar8 & 0x100) == 0 &&
       (uVar8 = v_mon_reaction_flags, (uVar8 & 0x200) == 0)))))) {
    uVar8 = v_cam_flags_b;
    v_cam_flags_b = uVar8 & 0xfff7;
  }
  else {
    uVar8 = v_cam_flags_b;
    v_cam_flags_b = uVar8 | 8;
  }
  uVar8 = v_cam_flags_b;
  if (((uVar8 & 8) == 0) && (c_cam_active_test_en != '\0')) {
    uVar8 = v_cam_flags_b;
    v_cam_flags_b = uVar8 | 0x10;
    return;
  }
  uVar8 = v_cam_flags_b;
  v_cam_flags_b = uVar8 & 0xffef;
  return;
}


/* ---- disassembly ----
0bbe6a  movb RL4,0xcc79
0bbe6e  cmpb RL4,#0x0
0bbe70  jmpr cc_EQ,0x0bbe88
0bbe72  movb RL5,0xe1a7
0bbe76  cmpb RL5,0x192c
0bbe7a  jmpr cc_C,0x0bbe80
0bbe7c  mov r13,#0x1
0bbe7e  jmpr cc_UC,0x0bbe8e
0bbe80  LAB_0bbe80: subb 0xe1a7,0xff1e
0bbe84  mov r13,#0x0
0bbe86  jmpr cc_UC,0x0bbe8e
0bbe88  LAB_0bbe88: movb 0xe1a7,0xff1c
0bbe8c  mov r13,#0x0
0bbe8e  LAB_0bbe8e: movb RL4,0xcd8f
0bbe92  cmpb RL4,#0x0
0bbe94  jmpr cc_EQ,0x0bbeac
0bbe96  movb RL5,0xe1a8
0bbe9a  cmpb RL5,0x192c
0bbe9e  jmpr cc_C,0x0bbea4
0bbea0  mov r12,#0x1
0bbea2  jmpr cc_UC,0x0bbeb2
0bbea4  LAB_0bbea4: subb 0xe1a8,0xff1e
0bbea8  mov r12,#0x0
0bbeaa  jmpr cc_UC,0x0bbeb2
0bbeac  LAB_0bbeac: movb 0xe1a8,0xff1c
0bbeb0  mov r12,#0x0
0bbeb2  LAB_0bbeb2: jb 0xfd40.0xe,0x0bbf18
0bbeb6  movb RL4,0xe2c0
0bbeba  cmpb RL4,0xe1a5
0bbebe  jmpr cc_C,0x0bbf18
0bbec0  cmpb RL4,0xe1a6
0bbec4  jmpr cc_UGT,0x0bbf18
0bbec6  movb RL5,0xe2d4
0bbeca  cmpb RL5,0x2027
0bbece  jmpr cc_C,0x0bbf18
0bbed0  cmpb RL5,0x2021
0bbed4  jmpr cc_UGT,0x0bbf18
0bbed6  movb RL3,0xcc64
0bbeda  cmpb RL3,#0x0
0bbedc  jmpr cc_NE,0x0bbef0
0bbede  movb RL2,0xcc36
0bbee2  cmpb RL2,#0x0
0bbee4  jmpr cc_EQ,0x0bbef0
0bbee6  cmp r13,#0x0
0bbee8  jmpr cc_EQ,0x0bbef0
0bbeea  movb 0xcc66,0xff1c
0bbeee  jmpr cc_UC,0x0bbef6
0bbef0  LAB_0bbef0: movb RL4,#0x1
0bbef2  movb 0xcc66,RL4
0bbef6  LAB_0bbef6: movb RL4,0xcd7a
0bbefa  cmpb RL4,#0x0
0bbefc  jmpr cc_NE,0x0bbf10
0bbefe  movb RL5,0xcd4c
0bbf02  cmpb RL5,#0x0
0bbf04  jmpr cc_EQ,0x0bbf10
0bbf06  cmp r12,#0x0
0bbf08  jmpr cc_EQ,0x0bbf10
0bbf0a  movb 0xcd7c,0xff1c
0bbf0e  jmpr cc_UC,0x0bbf24
0bbf10  LAB_0bbf10: movb RL4,#0x1
0bbf12  movb 0xcd7c,RL4
0bbf16  jmpr cc_UC,0x0bbf24
0bbf18  LAB_0bbf18: movb RL4,#0x1
0bbf1a  movb 0xcc66,RL4
0bbf1e  movb RL5,#0x1
0bbf20  movb 0xcd7c,RL5
0bbf24  LAB_0bbf24: mov r4,0xcb58
0bbf28  cmp r4,#0x2
0bbf2a  jmpr cc_NE,0x0bbf5c
0bbf2c  movb RL4,0xe2c0
0bbf30  cmpb RL4,0x1d04
0bbf34  jmpr cc_C,0x0bbf5c
0bbf36  cmpb RL4,0x1cf5
0bbf3a  jmpr cc_UGT,0x0bbf5c
0bbf3c  movb RL5,0xe2d4
0bbf40  cmpb RL5,0x202a
0bbf44  jmpr cc_C,0x0bbf5c
0bbf46  cmpb RL5,0x2025
0bbf4a  jmpr cc_UGT,0x0bbf5c
0bbf4c  jb 0xfd3e.0xc,0x0bbf5c
0bbf50  jb 0xfd5a.0x8,0x0bbf5c
0bbf54  jb 0xfd34.0x9,0x0bbf5c
0bbf58  bclr 0xfd42.0x3
0bbf5a  jmpr cc_UC,0x0bbf5e
0bbf5c  LAB_0bbf5c: bset 0xfd42.0x3
0bbf5e  LAB_0bbf5e: jb 0xfd42.0x3,0x0bbf6e
0bbf62  movb RL4,0x224c
0bbf66  cmpb RL4,#0x0
0bbf68  jmpr cc_EQ,0x0bbf6e
0bbf6a  bset 0xfd42.0x4
0bbf6c  rets
0bbf6e  LAB_0bbf6e: bclr 0xfd42.0x4
0bbf70  rets
*/
