// drv_brake_switch_pair @ 0af322  (490 bytes)

/* state machine 0xC755: one of light switch FD40.8 / test switch FD40.9 alone for 250 passes counts
   a disagreement by kind; 20-25 of a kind -> fault 8 or 9 */

void drv_brake_switch_pair(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (v_drv_flags & 0x100) >> 8;
  uVar2 = (v_drv_flags & 0x200) >> 9;
  if (c_brake_pair_en == '\0') goto LAB_0af506;
  switch(v_brake_pair_state) {
  case 0:
    DAT_00fd2c = DAT_00fd2c | 0x2000;
    if ((uVar1 == 0) && (uVar2 != 0)) {
      DAT_00d106 = c_brake_pair_tmr_a;
      v_brake_pair_state = 2;
      return;
    }
    if ((uVar1 != 0) && (uVar2 == 0)) {
      DAT_00d108 = c_brake_pair_tmr_b;
      v_brake_pair_state = 3;
      return;
    }
    if (uVar1 == 0) {
      return;
    }
    if (uVar2 == 0) {
      return;
    }
    v_brake_pair_state = 1;
    return;
  case 1:
    DAT_00fd2c = DAT_00fd2c & 0xdfff;
    if ((uVar1 == 0) && (uVar2 != 0)) {
      v_brake_pair_state = 2;
      DAT_00d106 = c_brake_pair_tmr_a;
      return;
    }
    if ((uVar1 != 0) && (uVar2 == 0)) {
      v_brake_pair_state = 3;
      DAT_00d108 = c_brake_pair_tmr_b;
      return;
    }
    if (uVar1 != 0) {
      return;
    }
    if (uVar2 != 0) {
      return;
    }
    break;
  case 2:
    if (DAT_00d106 != 0) {
      DAT_00d106 = DAT_00d106 + -1;
    }
    if ((uVar1 != 0) && (uVar2 != 0)) {
      if ((DAT_00fd2c & 0x2000) != 0) {
        DAT_00c74f = '\0';
      }
      v_brake_pair_state = 1;
      return;
    }
    if ((uVar1 != 0) || (uVar2 != 0)) {
      if (uVar1 != 0) {
        return;
      }
      if (uVar2 == 0) {
        return;
      }
      if (DAT_00d106 != 0) {
        return;
      }
      if ((DAT_00fd2c & 0x2000) == 0) {
        DAT_00c754 = DAT_00c754 + '\x01';
      }
      else {
        DAT_00c74f = DAT_00c74f + '\x01';
      }
      v_brake_pair_state = 4;
      return;
    }
    if ((DAT_00fd2c & 0x2000) == 0) {
      DAT_00c754 = '\0';
    }
    break;
  case 3:
    if (DAT_00d108 != 0) {
      DAT_00d108 = DAT_00d108 + -1;
    }
    if ((uVar1 != 0) || (uVar2 != 0)) {
      if ((uVar1 != 0) && (uVar2 != 0)) {
        if ((DAT_00fd2c & 0x2000) == 0) {
          v_brake_pair_state = 1;
          return;
        }
        DAT_00c750 = 0;
        v_brake_pair_state = 1;
        return;
      }
      if (uVar1 == 0) {
        return;
      }
      if (uVar2 != 0) {
        return;
      }
      if (DAT_00d108 != 0) {
        return;
      }
      if ((DAT_00fd2c & 0x2000) != 0) {
        DAT_00c750 = DAT_00c750 + '\x01';
        v_brake_pair_state = 4;
        return;
      }
      DAT_00c753 = DAT_00c753 + '\x01';
      v_brake_pair_state = 4;
      return;
    }
    if ((DAT_00fd2c & 0x2000) == 0) {
      DAT_00c753 = '\0';
    }
    break;
  case 4:
    if ((uVar1 != 0) || (uVar2 != 0)) {
      if ((uVar1 != 0) && (uVar2 != 0)) {
        v_brake_pair_state = 1;
        return;
      }
      if (DAT_00c74f == c_brake_pair_lim_f8s2) {
        v_brake_pair_state = 5;
        return;
      }
      if (DAT_00c753 != c_brake_pair_lim_f8s3) {
        if (DAT_00c750 == c_brake_pair_lim_f9s1) {
          v_brake_pair_state = 7;
          return;
        }
        if (DAT_00c754 != c_brake_pair_lim_f9s3) {
          return;
        }
        v_brake_pair_state = 8;
        return;
      }
      v_brake_pair_state = 6;
      return;
    }
    break;
  case 5:
    obd_fault_report(8,2);
    goto LAB_0af4d8;
  case 6:
    obd_fault_report(8,3);
LAB_0af4d8:
    v_flt_present_bits = v_flt_present_bits & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
    return;
  case 7:
    obd_fault_report(9,1);
    goto LAB_0af4f0;
  case 8:
    obd_fault_report(9,3);
LAB_0af4f0:
    v_flt_present_bits = v_flt_present_bits & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
    return;
  default:
    goto switchD_0af348_default;
  }
LAB_0af506:
  v_brake_pair_state = 0;
switchD_0af348_default:
  return;
}


/* ---- disassembly ----
0af322  bmov r12.0xf,0xfd40.0x8
0af326  bmov r12.0xe,0xfd40.0x9
0af32a  movb RL1,0x467
0af32e  jmpa cc_EQ,0x0af506
0af332  movb RL2,0xc755
0af336  cmpb RL2,#0x8
0af33a  jmpa cc_UGT,0x0af50a
0af33e  movbz r13,RL2
0af340  shl r13,#0x1
0af342  add r13,#0x8bc4
0af346  mov r13,[r13]
0af348  switchD: jmpi cc_UC,[r13]
0af34a  caseD_0: bset 0xfd2c.0xd
0af34c  jb r12.0xf,0x0af354
0af350  jb r12.0xe,0x0af37a
0af354  LAB_0af354: jnb r12.0xf,0x0af35c
0af358  jnb r12.0xe,0x0af392
0af35c  LAB_0af35c: jb r12.0xf,0x0af364
0af360  jmpa cc_UC,0x0af50a
0af364  LAB_0af364: jb r12.0xe,0x0af36c
0af368  jmpa cc_UC,0x0af50a
0af36c  LAB_0af36c: jmpa cc_UC,0x0af4fa
0af370  caseD_1: bclr 0xfd2c.0xd
0af372  jb r12.0xf,0x0af38a
0af376  jnb r12.0xe,0x0af38a
0af37a  LAB_0af37a: mov r12,0x700
0af37e  mov 0xd106,r12
0af382  movb RL1,#0x2
0af384  movb 0xc755,RL1
0af388  rets
0af38a  LAB_0af38a: jnb r12.0xf,0x0af3a2
0af38e  jb r12.0xe,0x0af3a2
0af392  LAB_0af392: mov r12,0x706
0af396  mov 0xd108,r12
0af39a  movb RL1,#0x3
0af39c  movb 0xc755,RL1
0af3a0  rets
0af3a2  LAB_0af3a2: jnb r12.0xf,0x0af3aa
0af3a6  jmpa cc_UC,0x0af50a
0af3aa  LAB_0af3aa: jnb r12.0xe,0x0af3b2
0af3ae  jmpa cc_UC,0x0af50a
0af3b2  LAB_0af3b2: jmpa cc_UC,0x0af506
0af3b6  caseD_2: mov r13,0xd106
0af3ba  jmpr cc_EQ,0x0af3c0
0af3bc  add 0xd106,0xff1e
0af3c0  LAB_0af3c0: jnb r12.0xf,0x0af3d4
0af3c4  jnb r12.0xe,0x0af3d4
0af3c8  jb 0xfd2c.0xd,0x0af3d0
0af3cc  jmpa cc_UC,0x0af4fa
0af3d0  LAB_0af3d0: jmpa cc_UC,0x0af4f6
0af3d4  LAB_0af3d4: jb r12.0xf,0x0af3e8
0af3d8  jb r12.0xe,0x0af3e8
0af3dc  jnb 0xfd2c.0xd,0x0af3e4
0af3e0  jmpa cc_UC,0x0af506
0af3e4  LAB_0af3e4: jmpa cc_UC,0x0af502
0af3e8  LAB_0af3e8: jnb r12.0xf,0x0af3f0
0af3ec  jmpa cc_UC,0x0af50a
0af3f0  LAB_0af3f0: jb r12.0xe,0x0af3f8
0af3f4  jmpa cc_UC,0x0af50a
0af3f8  LAB_0af3f8: mov r12,0xd106
0af3fc  jmpa cc_NE,0x0af50a
0af400  jb 0xfd2c.0xd,0x0af40c
0af404  subb 0xc754,0xff1e
0af408  jmpa cc_UC,0x0af466
0af40c  LAB_0af40c: subb 0xc74f,0xff1e
0af410  jmpr cc_UC,0x0af466
0af412  caseD_3: mov r13,0xd108
0af416  jmpr cc_EQ,0x0af41c
0af418  add 0xd108,0xff1e
0af41c  caseD_63: jb r12.0xf,0x0af434
0af420  jb r12.0xe,0x0af434
0af424  jnb 0xfd2c.0xd,0x0af42c
0af428  jmpa cc_UC,0x0af506
0af42c  LAB_0af42c: movb 0xc753,0xff1c
0af430  jmpa cc_UC,0x0af506
0af434  LAB_0af434: jnb r12.0xf,0x0af448
0af438  jnb r12.0xe,0x0af448
0af43c  jnb 0xfd2c.0xd,0x0af4fa
0af440  movb 0xc750,0xff1c
0af444  jmpa cc_UC,0x0af4fa
0af448  LAB_0af448: jnb r12.0xf,0x0af50a
0af44c  jb r12.0xe,0x0af50a
0af450  mov r12,0xd108
0af454  jmpa cc_NE,0x0af50a
0af458  jb 0xfd2c.0xd,0x0af462
0af45c  subb 0xc753,0xff1e
0af460  jmpr cc_UC,0x0af466
0af462  LAB_0af462: subb 0xc750,0xff1e
0af466  LAB_0af466: movb RL1,#0x4
0af468  movb 0xc755,RL1
0af46c  rets
0af46e  caseD_4: jb r12.0xf,0x0af476
0af472  jnb r12.0xe,0x0af506
0af476  LAB_0af476: jnb r12.0xf,0x0af47e
0af47a  jb r12.0xe,0x0af4fa
0af47e  LAB_0af47e: movb RL1,0xc74f
0af482  cmpb RL1,0x145
0af486  jmpr cc_NE,0x0af490
0af488  movb RL2,#0x5
0af48a  movb 0xc755,RL2
0af48e  rets
0af490  LAB_0af490: movb RL1,0xc753
0af494  cmpb RL1,0x143
0af498  jmpr cc_NE,0x0af4a2
0af49a  movb RL2,#0x6
0af49c  movb 0xc755,RL2
0af4a0  rets
0af4a2  LAB_0af4a2: movb RL1,0xc750
0af4a6  cmpb RL1,0x148
0af4aa  jmpr cc_NE,0x0af4b4
0af4ac  movb RL2,#0x7
0af4ae  movb 0xc755,RL2
0af4b2  rets
0af4b4  LAB_0af4b4: movb RL1,0xc754
0af4b8  cmpb RL1,0x146
0af4bc  jmpr cc_NE,0x0af50a
0af4be  movb RL2,#0x8
0af4c0  movb 0xc755,RL2
0af4c4  rets
0af4c6  caseD_5: mov r12,#0x8
0af4c8  mov r13,#0x2
0af4ca  calls 0x0b6f98
0af4ce  jmpr cc_UC,0x0af4d8
0af4d0  caseD_6: mov r12,#0x8
0af4d2  mov r13,#0x3
0af4d4  calls 0x0b6f98
0af4d8  LAB_0af4d8: bmov 0xfd9e.0x8,0xfd9c.0x1
0af4dc  rets
0af4de  caseD_7: mov r12,#0x9
0af4e0  mov r13,#0x1
0af4e2  calls 0x0b6f98
0af4e6  jmpr cc_UC,0x0af4f0
0af4e8  caseD_8: mov r12,#0x9
0af4ea  mov r13,#0x3
0af4ec  calls 0x0b6f98
0af4f0  LAB_0af4f0: bmov 0xfd9e.0x9,0xfd9c.0x1
0af4f4  rets
0af4f6  LAB_0af4f6: movb 0xc74f,0xff1c
0af4fa  LAB_0af4fa: movb RL1,#0x1
0af4fc  movb 0xc755,RL1
0af500  rets
0af502  LAB_0af502: movb 0xc754,0xff1c
0af506  LAB_0af506: movb 0xc755,0xff1c
0af50a  default: rets
*/
