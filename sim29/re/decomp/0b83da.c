// cam_ctrl_state @ 0b83da  (518 bytes)

/* VVT coordinator (0bd1ea): dual Ti-VCT enable state machine 0xCB58 (0=wait, 1=parked/oil-hot,
   2=active, 3=fault, 4=hold) checking oil temp 0x92E86 & Ubatt [98..157] (homolog S75 0bc236) */

void cam_ctrl_state(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  undefined1 uVar6;
  byte bVar7;
  
  sVar1 = v_cam_ctrl_state;
  if (sVar1 == 0) {
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 0x4000) != 0) {
      v_cam_ctrl_state = 3;
      v_cam_ctrl_substate = 10;
      return;
    }
    uVar4 = v_cam_flags_a;
    if ((((uVar4 & 1) != 0) && (cVar2 = v_cam_start_rev_cnt, cVar2 == '\0')) &&
       ((bVar3 = DAT_00e2d4, c_cam_oil_temp_min <= bVar3 &&
        ((((bVar3 = v_ubatt, c_cam_ubatt_min <= bVar3 && (bVar3 <= c_cam_ubatt_max)) &&
          (uVar4 = v_cam_flags_b, (uVar4 & 0x800) == 0)) &&
         (uVar4 = v_cam_flags_a, (uVar4 & 0x200) == 0)))))) {
      v_cam_ctrl_state = 1;
      v_cam_ctrl_substate = 9;
      return;
    }
    cVar2 = v_cam_start_rev_cnt;
    if (cVar2 != '\0') {
      v_cam_start_rev_cnt = cVar2 + -1;
      return;
    }
  }
  else if (sVar1 == 1) {
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 0x4000) != 0) {
      v_cam_ctrl_state = 3;
      v_cam_ctrl_substate = 0xd;
      return;
    }
    bVar5 = lib_sub_sat_u8(c_cam_oil_temp_min,c_cam_oil_temp_hyst);
    bVar3 = DAT_00e2d4;
    bVar7 = DAT_00e2d4;
    if ((((bVar5 != bVar7 && bVar3 <= bVar5) || (bVar3 = v_ubatt, bVar3 < c_cam_ubatt_min)) ||
        (c_cam_ubatt_max < bVar3)) ||
       ((uVar4 = v_cam_flags_b, (uVar4 & 0x800) != 0 ||
        (uVar4 = v_cam_flags_a, (uVar4 & 0x200) != 0)))) {
      v_cam_ctrl_state = 0;
      v_cam_ctrl_substate = 0xe;
      return;
    }
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 4) == 0) {
      v_cam_ctrl_state = 4;
      v_cam_ctrl_substate = 0xc;
      return;
    }
    uVar6 = v_rpm_u8;
    uVar6 = lib_map1d_u8_x8(0x6e86,uVar6);
    bVar5 = lib_sub_sat_u8(uVar6,c_cam_oil_temp_hyst);
    bVar3 = DAT_00e2d4;
    bVar7 = DAT_00e2d4;
    if (bVar5 != bVar7 && bVar3 <= bVar5) {
      v_cam_ctrl_state = 2;
      v_cam_ctrl_substate = 0xb;
      return;
    }
  }
  else if (sVar1 == 4) {
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 0x4000) != 0) {
      v_cam_ctrl_state = 3;
      v_cam_ctrl_substate = 4;
      return;
    }
    bVar5 = lib_sub_sat_u8(c_cam_oil_temp_min,c_cam_oil_temp_hyst);
    bVar3 = DAT_00e2d4;
    bVar7 = DAT_00e2d4;
    if (((bVar5 != bVar7 && bVar3 <= bVar5) || (bVar3 = v_ubatt, bVar3 < c_cam_ubatt_min)) ||
       ((c_cam_ubatt_max < bVar3 ||
        ((uVar4 = v_cam_flags_b, (uVar4 & 0x800) != 0 ||
         (uVar4 = v_cam_flags_a, (uVar4 & 0x200) != 0)))))) {
      v_cam_ctrl_state = 0;
      v_cam_ctrl_substate = 1;
      return;
    }
    uVar4 = v_cam_flags_a;
    if (((uVar4 & 4) != 0) && (sVar1 = v_cam_ctrl_substate, sVar1 == 0xc)) {
      v_cam_ctrl_state = 1;
      v_cam_ctrl_substate = 2;
      return;
    }
    sVar1 = v_cam_ctrl_substate;
    if ((sVar1 == 5) &&
       ((uVar4 = v_cam_flags_a, (uVar4 & 0x10) != 0 || (uVar4 = v_cam_flags_a, (uVar4 & 8) == 0))))
    {
      v_cam_ctrl_state = 2;
      v_cam_ctrl_substate = 3;
      return;
    }
  }
  else if (sVar1 == 2) {
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 0x4000) != 0) {
      v_cam_ctrl_state = 3;
      v_cam_ctrl_substate = 6;
      return;
    }
    bVar5 = lib_sub_sat_u8(c_cam_oil_temp_min,c_cam_oil_temp_hyst);
    bVar3 = DAT_00e2d4;
    bVar7 = DAT_00e2d4;
    if ((((bVar5 != bVar7 && bVar3 <= bVar5) || (bVar3 = v_ubatt, c_cam_ubatt_max < bVar3)) ||
        (bVar3 < c_cam_ubatt_min)) ||
       ((uVar4 = v_cam_flags_b, (uVar4 & 0x800) != 0 ||
        (uVar4 = v_cam_flags_a, (uVar4 & 0x200) != 0)))) {
      v_cam_ctrl_state = 0;
      v_cam_ctrl_substate = 7;
      return;
    }
    uVar6 = v_rpm_u8;
    bVar7 = lib_map1d_u8_x8(0x6e86,uVar6);
    bVar3 = DAT_00e2d4;
    if (bVar7 < bVar3) {
      v_cam_ctrl_state = 1;
      v_cam_ctrl_substate = 8;
      return;
    }
    uVar4 = v_cam_flags_a;
    if ((uVar4 & 8) != 0) {
      v_cam_ctrl_state = 4;
      v_cam_ctrl_substate = 5;
      return;
    }
  }
  else {
    v_cam_ctrl_state = 3;
  }
  return;
}


/* ---- disassembly ----
0b83da  mov r4,0xcb58
0b83de  cmp r4,#0x0
0b83e0  jmpr cc_EQ,0x0b83f6
0b83e2  cmp r4,#0x1
0b83e4  jmpr cc_EQ,0x0b8456
0b83e6  cmp r4,#0x4
0b83e8  jmpa cc_EQ,0x0b84dc
0b83ec  cmp r4,#0x2
0b83ee  jmpa cc_EQ,0x0b855e
0b83f2  jmpa cc_UC,0x0b85d8
0b83f6  LAB_0b83f6: jnb 0xfd40.0xe,0x0b8408
0b83fa  mov r4,#0x3
0b83fc  mov 0xcb58,r4
0b8400  mov r5,#0xa
0b8402  mov 0xcb5a,r5
0b8406  rets
0b8408  LAB_0b8408: jnb 0xfd40.0x0,0x0b8444
0b840c  movb RL4,0xe197
0b8410  cmpb RL4,#0x0
0b8412  jmpr cc_NE,0x0b8444
0b8414  movb RL5,0xe2d4
0b8418  cmpb RL5,0x2029
0b841c  jmpr cc_C,0x0b8444
0b841e  movb RL3,0xe382
0b8422  cmpb RL3,0x2152
0b8426  jmpr cc_C,0x0b8444
0b8428  cmpb RL3,0x2149
0b842c  jmpr cc_UGT,0x0b8444
0b842e  jb 0xfd42.0xb,0x0b8444
0b8432  jb 0xfd40.0x9,0x0b8444
0b8436  mov r4,#0x1
0b8438  mov 0xcb58,r4
0b843c  mov r5,#0x9
0b843e  mov 0xcb5a,r5
0b8442  rets
0b8444  LAB_0b8444: movb RL4,0xe197
0b8448  cmpb RL4,#0x0
0b844a  jmpa cc_ULE,0x0b85de
0b844e  subb RL4,#0x1
0b8450  movb 0xe197,RL4
0b8454  rets
0b8456  LAB_0b8456: jnb 0xfd40.0xe,0x0b8468
0b845a  mov r4,#0x3
0b845c  mov 0xcb58,r4
0b8460  mov r5,#0xd
0b8462  mov 0xcb5a,r5
0b8466  rets
0b8468  LAB_0b8468: movbz r12,0x2029
0b846c  movbz r13,0x2020
0b8470  calls 0x099064
0b8474  cmpb RL4,0xe2d4
0b8478  jmpr cc_UGT,0x0b8492
0b847a  movb RL4,0xe382
0b847e  cmpb RL4,0x2152
0b8482  jmpr cc_C,0x0b8492
0b8484  cmpb RL4,0x2149
0b8488  jmpr cc_UGT,0x0b8492
0b848a  jb 0xfd42.0xb,0x0b8492
0b848e  jnb 0xfd40.0x9,0x0b849e
0b8492  LAB_0b8492: mov 0xcb58,0xff1c
0b8496  mov r4,#0xe
0b8498  mov 0xcb5a,r4
0b849c  rets
0b849e  LAB_0b849e: jb 0xfd40.0x2,0x0b84b0
0b84a2  mov r4,#0x4
0b84a4  mov 0xcb58,r4
0b84a8  mov r5,#0xc
0b84aa  mov 0xcb5a,r5
0b84ae  rets
0b84b0  LAB_0b84b0: mov r12,#0x6e86
0b84b4  movbz r13,0xe2c0
0b84b8  calls 0x0979ca
0b84bc  movbz r12,RL4
0b84be  movbz r13,0x2020
0b84c2  calls 0x099064
0b84c6  cmpb RL4,0xe2d4
0b84ca  jmpa cc_ULE,0x0b85de
0b84ce  mov r4,#0x2
0b84d0  mov 0xcb58,r4
0b84d4  mov r5,#0xb
0b84d6  mov 0xcb5a,r5
0b84da  rets
0b84dc  LAB_0b84dc: jnb 0xfd40.0xe,0x0b84ee
0b84e0  mov r4,#0x3
0b84e2  mov 0xcb58,r4
0b84e6  mov r5,#0x4
0b84e8  mov 0xcb5a,r5
0b84ec  rets
0b84ee  LAB_0b84ee: movbz r12,0x2029
0b84f2  movbz r13,0x2020
0b84f6  calls 0x099064
0b84fa  cmpb RL4,0xe2d4
0b84fe  jmpr cc_UGT,0x0b8518
0b8500  movb RL4,0xe382
0b8504  cmpb RL4,0x2152
0b8508  jmpr cc_C,0x0b8518
0b850a  cmpb RL4,0x2149
0b850e  jmpr cc_UGT,0x0b8518
0b8510  jb 0xfd42.0xb,0x0b8518
0b8514  jnb 0xfd40.0x9,0x0b8524
0b8518  LAB_0b8518: mov 0xcb58,0xff1c
0b851c  mov r4,#0x1
0b851e  mov 0xcb5a,r4
0b8522  rets
0b8524  LAB_0b8524: jnb 0xfd40.0x2,0x0b8540
0b8528  mov r4,0xcb5a
0b852c  cmp r4,#0xc
0b8530  jmpr cc_NE,0x0b8540
0b8532  mov r5,#0x1
0b8534  mov 0xcb58,r5
0b8538  mov r2,#0x2
0b853a  mov 0xcb5a,r2
0b853e  rets
0b8540  LAB_0b8540: mov r4,0xcb5a
0b8544  cmp r4,#0x5
0b8546  jmpr cc_NE,0x0b85de
0b8548  jb 0xfd40.0x4,0x0b8550
0b854c  jb 0xfd40.0x3,0x0b85de
0b8550  LAB_0b8550: mov r4,#0x2
0b8552  mov 0xcb58,r4
0b8556  mov r5,#0x3
0b8558  mov 0xcb5a,r5
0b855c  rets
0b855e  LAB_0b855e: jnb 0xfd40.0xe,0x0b8570
0b8562  mov r4,#0x3
0b8564  mov 0xcb58,r4
0b8568  mov r5,#0x6
0b856a  mov 0xcb5a,r5
0b856e  rets
0b8570  LAB_0b8570: movbz r12,0x2029
0b8574  movbz r13,0x2020
0b8578  calls 0x099064
0b857c  cmpb RL4,0xe2d4
0b8580  jmpr cc_UGT,0x0b859a
0b8582  movb RL4,0xe382
0b8586  cmpb RL4,0x2149
0b858a  jmpr cc_UGT,0x0b859a
0b858c  cmpb RL4,0x2152
0b8590  jmpr cc_C,0x0b859a
0b8592  jb 0xfd42.0xb,0x0b859a
0b8596  jnb 0xfd40.0x9,0x0b85a6
0b859a  LAB_0b859a: mov 0xcb58,0xff1c
0b859e  mov r4,#0x7
0b85a0  mov 0xcb5a,r4
0b85a4  rets
0b85a6  LAB_0b85a6: mov r12,#0x6e86
0b85aa  movbz r13,0xe2c0
0b85ae  calls 0x0979ca
0b85b2  cmpb RL4,0xe2d4
0b85b6  jmpr cc_NC,0x0b85c6
0b85b8  mov r4,#0x1
0b85ba  mov 0xcb58,r4
0b85be  mov r5,#0x8
0b85c0  mov 0xcb5a,r5
0b85c4  rets
0b85c6  LAB_0b85c6: jnb 0xfd40.0x3,0x0b85de
0b85ca  mov r4,#0x4
0b85cc  mov 0xcb58,r4
0b85d0  mov r5,#0x5
0b85d2  mov 0xcb5a,r5
0b85d6  rets
0b85d8  LAB_0b85d8: mov r4,#0x3
0b85da  mov 0xcb58,r4
0b85de  LAB_0b85de: rets
*/
