// cam_diag_enable_cond @ 0bf472  (434 bytes)

/* compute park-dwell timers (D4FA/D62E), diag inhibit flags (D4F4/D629/D62A) and active-test enable
   FD50.6/.7 */

byte cam_diag_enable_cond(void)

{
  bool bVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar3 = lib_step1d_u16_x8(0x9c72,v_rpm32);
  uVar4 = lib_mul_u16_u8_shr8(uVar3,v_cam_diag_temp_fac);
  bVar2 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_diag_park_tol);
  if (v_cam_in_pos_filt < bVar2) {
    DAT_00d4f2 = 0;
LAB_0bf4d8:
    DAT_00d4fa = 0;
LAB_0bf4dc:
    DAT_00d4f3 = 0;
  }
  else {
    bVar2 = lib_sub_sat_u8(c_cam_in_park,c_cam_in_diag_park_tol);
    if (bVar2 <= v_cam_in_tgt) goto LAB_0bf4d8;
    if (uVar4 <= DAT_00d4fa) {
      DAT_00d4f2 = 1;
      goto LAB_0bf4dc;
    }
    if (DAT_00d4fa != 0xffff) {
      DAT_00d4fa = DAT_00d4fa + 1;
    }
    DAT_00d4f3 = 1;
  }
  bVar2 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_diag_park_tol);
  if (bVar2 < v_cam_ex_pos_filt) {
    bVar2 = lib_sub_sat_u8(c_cam_ex_park,c_cam_ex_diag_park_tol);
    if (bVar2 < v_cam_ex_tgt) goto LAB_0bf52c;
    if (uVar4 <= DAT_00d62e) {
      DAT_00d626 = 1;
      goto LAB_0bf530;
    }
    if (DAT_00d62e != 0xffff) {
      DAT_00d62e = DAT_00d62e + 1;
    }
    DAT_00d627 = 1;
    bVar1 = true;
  }
  else {
    DAT_00d626 = 0;
LAB_0bf52c:
    DAT_00d62e = 0;
LAB_0bf530:
    DAT_00d627 = 0;
    bVar1 = false;
  }
  if ((((((v_cam_flags & 2) == 0) && (v_cam_diag_rpm_min <= v_rpm32)) &&
       (v_rpm32 <= v_cam_diag_rpm_max)) &&
      ((c_cam_diag_oil_min <= v_oil_temp && (v_oil_temp <= c_cam_diag_oil_max)))) &&
     ((v_diag_ign_flags & 8) == 0)) {
    if ((DAT_00d4e4 == '\0') && (bVar2 = DAT_00d4f3, DAT_00d4f3 == 0)) {
      DAT_00d4f4 = 0;
    }
    else {
      DAT_00d4f4 = 1;
    }
    if ((DAT_00d618 == '\0') && (!bVar1)) {
      if ((DAT_00d614 == '\0') || (c_cam_ex_flt_park_en_a == '\0')) {
        DAT_00d629 = 0;
      }
      else {
        DAT_00d629 = 1;
      }
      if ((DAT_00d615 == '\0') || (c_cam_ex_flt_park_en_b == '\0')) {
        DAT_00d62a = 0;
      }
      else {
        DAT_00d62a = 1;
      }
      goto LAB_0bf5c6;
    }
  }
  else {
    DAT_00d4f4 = 1;
  }
  DAT_00d629 = 1;
  DAT_00d62a = 1;
LAB_0bf5c6:
  if ((((((v_cam_ctrl_state == 2) && (c_cam_diag_rpm_min <= v_rpm32)) &&
        (v_rpm32 <= c_cam_diag_rpm_max)) &&
       (((c_cam_diag_oil_3d0 <= v_oil_temp && (v_oil_temp <= c_cam_diag_oil_160)) &&
        (((DAT_00fda0 & 0x400) == 0 && (((DAT_00fda0 & 0x800) == 0 && ((DAT_00fda0 & 0x1000) == 0)))
         ))))) && ((DAT_00fda0 & 0x2000) == 0)) &&
     (((v_mon_faults_c & 0x40) == 0 && ((v_mon_faults_a & 0x800) == 0)))) {
    v_cam_flags = v_cam_flags & 0xffbf;
  }
  else {
    v_cam_flags = v_cam_flags | 0x40;
  }
  if (((v_cam_flags & 0x40) == 0) && (((v_diag_ign_flags & 4) != 0 || (c_cam_act_test_en != '\0'))))
  {
    v_cam_flags = v_cam_flags | 0x80;
  }
  else {
    v_cam_flags = v_cam_flags & 0xff7f;
  }
  return bVar2;
}


/* ---- disassembly ----
0bf472  mov [-r0],r8
0bf474  mov r12,#0x9c72
0bf478  movbz r13,0xcada
0bf47c  calls 0x0a404a
0bf480  mov r12,r4
0bf482  movbz r13,0xc952
0bf486  calls 0x0a4b1a
0bf48a  mov r8,r4
0bf48c  movbz r12,0x104
0bf490  movbz r13,0x113
0bf494  calls 0x0a4e94
0bf498  cmpb RL4,0xd41e
0bf49c  jmpr cc_UGT,0x0bf4d4
0bf49e  movbz r12,0x104
0bf4a2  movbz r13,0x113
0bf4a6  calls 0x0a4e94
0bf4aa  cmpb RL4,0xd508
0bf4ae  jmpr cc_ULE,0x0bf4d8
0bf4b0  cmp r8,0xd4fa
0bf4b4  jmpr cc_UGT,0x0bf4be
0bf4b6  movb RL1,#0x1
0bf4b8  movb 0xd4f2,RL1
0bf4bc  jmpr cc_UC,0x0bf4dc
0bf4be  LAB_0bf4be: mov r12,0xd4fa
0bf4c2  cmp r12,#0xffff
0bf4c6  jmpr cc_EQ,0x0bf4cc
0bf4c8  sub 0xd4fa,0xff1e
0bf4cc  LAB_0bf4cc: movb RL1,#0x1
0bf4ce  movb 0xd4f3,RL1
0bf4d2  jmpr cc_UC,0x0bf4e0
0bf4d4  LAB_0bf4d4: movb 0xd4f2,0xff1c
0bf4d8  LAB_0bf4d8: mov 0xd4fa,0xff1c
0bf4dc  LAB_0bf4dc: movb 0xd4f3,0xff1c
0bf4e0  LAB_0bf4e0: movbz r12,0x103
0bf4e4  movbz r13,0x112
0bf4e8  calls 0x0a4e94
0bf4ec  cmpb RL4,0xd552
0bf4f0  jmpr cc_NC,0x0bf528
0bf4f2  movbz r12,0x103
0bf4f6  movbz r13,0x112
0bf4fa  calls 0x0a4e94
0bf4fe  cmpb RL4,0xd63c
0bf502  jmpr cc_C,0x0bf52c
0bf504  cmp r8,0xd62e
0bf508  jmpr cc_UGT,0x0bf512
0bf50a  movb RL1,#0x1
0bf50c  movb 0xd626,RL1
0bf510  jmpr cc_UC,0x0bf530
0bf512  LAB_0bf512: mov r8,0xd62e
0bf516  cmp r8,#0xffff
0bf51a  jmpr cc_EQ,0x0bf520
0bf51c  sub 0xd62e,0xff1e
0bf520  LAB_0bf520: movb RL1,#0x1
0bf522  movb 0xd627,RL1
0bf526  jmpr cc_UC,0x0bf534
0bf528  LAB_0bf528: movb 0xd626,0xff1c
0bf52c  LAB_0bf52c: mov 0xd62e,0xff1c
0bf530  LAB_0bf530: movb 0xd627,0xff1c
0bf534  LAB_0bf534: jb 0xfd50.0x1,0x0bf5b6
0bf538  movb RL1,0xcada
0bf53c  cmpb RL1,0xc950
0bf540  jmpa cc_C,0x0bf5b6
0bf544  cmpb RL1,0xc951
0bf548  jmpa cc_UGT,0x0bf5b6
0bf54c  movb RL2,0xcb19
0bf550  cmpb RL2,0x3cb
0bf554  jmpr cc_C,0x0bf5b6
0bf556  cmpb RL2,0x3c4
0bf55a  jmpr cc_UGT,0x0bf5b6
0bf55c  jb 0xfd4a.0x3,0x0bf5b6
0bf560  movb RL3,0xd4e4
0bf564  jmpr cc_NE,0x0bf572
0bf566  movb RL4,0xd4f3
0bf56a  jmpr cc_NE,0x0bf572
0bf56c  movb 0xd4f4,0xff1c
0bf570  jmpr cc_UC,0x0bf578
0bf572  LAB_0bf572: movb RL1,#0x1
0bf574  movb 0xd4f4,RL1
0bf578  LAB_0bf578: movb RL1,0xd618
0bf57c  jmpr cc_NE,0x0bf5bc
0bf57e  movb RL2,0xd627
0bf582  jmpr cc_NE,0x0bf5bc
0bf584  movb RL3,0xd614
0bf588  cmpb RL3,#0x0
0bf58a  jmpr cc_EQ,0x0bf596
0bf58c  movb RL1,0x469
0bf590  jmpr cc_EQ,0x0bf596
0bf592  movb RL1,#0x1
0bf594  jmpr cc_UC,0x0bf598
0bf596  LAB_0bf596: movb RL1,#0x0
0bf598  LAB_0bf598: movb 0xd629,RL1
0bf59c  movb RL2,0xd615
0bf5a0  cmpb RL2,#0x0
0bf5a2  jmpr cc_EQ,0x0bf5ae
0bf5a4  movb RL1,0x46d
0bf5a8  jmpr cc_EQ,0x0bf5ae
0bf5aa  movb RL1,#0x1
0bf5ac  jmpr cc_UC,0x0bf5b0
0bf5ae  LAB_0bf5ae: movb RL1,#0x0
0bf5b0  LAB_0bf5b0: movb 0xd62a,RL1
0bf5b4  jmpr cc_UC,0x0bf5c6
0bf5b6  LAB_0bf5b6: movb RL1,#0x1
0bf5b8  movb 0xd4f4,RL1
0bf5bc  LAB_0bf5bc: movb RL1,#0x1
0bf5be  movb 0xd629,RL1
0bf5c2  movb 0xd62a,RL1
0bf5c6  LAB_0bf5c6: mov r8,0xd3ea
0bf5ca  cmp r8,#0x2
0bf5cc  jmpr cc_NE,0x0bf60a
0bf5ce  movb RL1,0xcada
0bf5d2  cmpb RL1,0x294
0bf5d6  jmpr cc_C,0x0bf60a
0bf5d8  cmpb RL1,0x283
0bf5dc  jmpr cc_UGT,0x0bf60a
0bf5de  movb RL2,0xcb19
0bf5e2  cmpb RL2,0x3d0
0bf5e6  jmpr cc_C,0x0bf60a
0bf5e8  cmpb RL2,0x3ca
0bf5ec  jmpr cc_UGT,0x0bf60a
0bf5ee  jb 0xfda0.0xa,0x0bf60a
0bf5f2  jb 0xfda0.0xb,0x0bf60a
0bf5f6  jb 0xfda0.0xc,0x0bf60a
0bf5fa  jb 0xfda0.0xd,0x0bf60a
0bf5fe  jb 0xfd28.0x6,0x0bf60a
0bf602  jb 0xfd20.0xb,0x0bf60a
0bf606  bclr 0xfd50.0x6
0bf608  jmpr cc_UC,0x0bf60c
0bf60a  LAB_0bf60a: bset 0xfd50.0x6
0bf60c  LAB_0bf60c: jb 0xfd50.0x6,0x0bf61e
0bf610  jb 0xfd4a.0x2,0x0bf61a
0bf614  movb RL1,0x47b
0bf618  jmpr cc_EQ,0x0bf61e
0bf61a  LAB_0bf61a: bset 0xfd50.0x7
0bf61c  jmpr cc_UC,0x0bf620
0bf61e  LAB_0bf61e: bclr 0xfd50.0x7
0bf620  LAB_0bf620: mov r8,[r0+]
0bf622  rets
*/
