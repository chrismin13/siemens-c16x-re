// alt_idle_boost_100ms @ 09dc44  (374 bytes)

/* 100 ms Q3 (task 0x51 0d2a86) Smart Charge high-load & low-Ubatt idle-boost request: tracks
   battery-discharge timer 0xE412, high-duty flag 0xFD1A.6 (>0xF17CC/<0xF17CD), boost request
   0xFD1A.3 & load counter 0xE410 */

void alt_idle_boost_100ms(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  uVar3 = v_mon_flags_fd18;
  if ((uVar3 & 0x8000) == 0) {
    uVar3 = v_alt_ctrl_flags;
    v_alt_ctrl_flags = uVar3 & 0xfff7;
    DAT_00e412 = 0;
    goto LAB_09dd4c;
  }
  uVar3 = v_mon_flags_fd2c;
  if ((uVar3 & 0x2000) == 0) {
LAB_09dc98:
    bVar1 = v_ubatt;
    if (((DAT_0f17f8 < bVar1) && (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x40) == 0)) &&
       ((uVar3 = v_eng_state_flags, (uVar3 & 0x400) == 0 &&
        (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x200) == 0)))) {
      uVar3 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar3 & 0xfff7;
      uVar3 = DAT_00e418;
      if (((DAT_0f1d2a < uVar3) && (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x200) == 0)) &&
         (sVar2 = DAT_00e412, sVar2 != 0)) {
        DAT_00e412 = sVar2 + -1;
      }
    }
  }
  else {
    bVar1 = v_ubatt;
    if (DAT_0f17f9 <= bVar1) {
      uVar3 = v_alt_ctrl_flags;
      if ((uVar3 & 0x200) != 0) {
        uVar3 = v_eng_state_flags;
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf | ((uVar3 & 0x100) >> 8 ^ 1) << 6;
        uVar4 = PSW;
        uVar3 = v_alt_ctrl_flags;
        v_alt_ctrl_flags = uVar3 & 0xff7f | ((uVar4 & 0x40) >> 6) << 7;
        uVar3 = v_eng_state_flags;
        uVar4 = PSW;
        PSW = uVar4 & 0xffbf | ((uVar3 & 0x200) >> 9 ^ 1) << 6;
        uVar3 = PSW;
        if ((uVar3 & 2) != 0) goto LAB_09dc7c;
      }
      uVar3 = DAT_00e416;
      if (uVar3 <= DAT_0f1df6) goto LAB_09dc98;
    }
LAB_09dc7c:
    uVar3 = v_eng_state_flags;
    if ((((uVar3 & 0x200) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x100) == 0)) &&
       (sVar2 = DAT_00e412, sVar2 != -1)) {
      DAT_00e412 = sVar2 + 1;
    }
    uVar3 = v_alt_ctrl_flags;
    v_alt_ctrl_flags = uVar3 | 8;
  }
  bVar1 = v_vss_kmh;
  if (bVar1 < DAT_0f17fa) {
    uVar3 = v_alt_ctrl_flags;
    v_alt_ctrl_flags = uVar3 & 0xffef;
  }
  uVar3 = v_alt_ctrl_flags;
  if (((((uVar3 & 0x40) == 0) || (uVar3 = v_vss_tc_flags, (uVar3 & 0x10) != 0)) ||
      (bVar1 = v_vss_kmh, bVar1 < DAT_0f17fa)) || (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x10) != 0)) {
    bVar1 = v_vss_kmh;
    if (((DAT_0f17fa <= bVar1) && (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x40) == 0)) &&
       ((uVar3 = v_vss_tc_flags, (uVar3 & 0x10) == 0 &&
        (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x10) == 0)))) {
      uVar5 = v_alt_idle_boost_cnt;
      uVar5 = lib_sub_sat_u16(uVar5,DAT_0f17c6);
      v_alt_idle_boost_cnt = uVar5;
      uVar3 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar3 | 0x10;
    }
  }
  else {
    uVar3 = v_alt_ctrl_flags;
    v_alt_ctrl_flags = uVar3 | 8;
    uVar5 = v_alt_idle_boost_cnt;
    uVar5 = lib_add_sat_u16(uVar5,DAT_0f17c8);
    uVar4 = lib_min_u16(uVar5,DAT_0f17ca);
    v_alt_idle_boost_cnt = uVar4;
    uVar3 = v_alt_ctrl_flags;
    v_alt_ctrl_flags = uVar3 | 0x10;
    if (0x1fe0 < uVar4) {
      v_alt_idle_boost_cnt = 0x1fe0;
    }
  }
LAB_09dd4c:
  uVar3 = v_eng_state_flags;
  if ((((uVar3 & 0x400) != 0) && (bVar1 = v_vss_kmh, bVar1 < 5)) &&
     (uVar3 = v_vss_tc_flags, (uVar3 & 0x10) == 0)) {
    bVar1 = v_alt_mon_duty_filt;
    if (DAT_0f17cc < bVar1) {
      uVar3 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar3 | 0x40;
    }
    else if (bVar1 < DAT_0f17cd) {
      uVar3 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar3 & 0xffbf;
    }
  }
  uVar3 = v_alt_ctrl_flags;
  if (((uVar3 & 0x40) == 0) ||
     ((bVar1 = v_vss_kmh, 5 < bVar1 && (bVar1 = v_alt_mon_duty_filt, bVar1 < DAT_0f17cd)))) {
    DAT_00e416 = 0;
  }
  else {
    sVar2 = DAT_00e416;
    if (sVar2 != -1) {
      DAT_00e416 = sVar2 + 1;
    }
  }
  uVar3 = v_mon_flags_fd2c;
  if ((uVar3 & 0x2000) != 0) {
    DAT_00e418 = 0;
    return;
  }
  sVar2 = DAT_00e418;
  if (sVar2 != -1) {
    DAT_00e418 = sVar2 + 1;
  }
  return;
}


/* ---- disassembly ----
09dc44  jb 0xfd18.0xf,0x09dc4c
09dc48  jmpa cc_UC,0x09dd46
09dc4c  LAB_09dc4c: jnb 0xfd2c.0xd,0x09dc98
09dc50  movb RL4,0xe382
09dc54  cmpb RL4,0x17f9
09dc58  jmpr cc_C,0x09dc7c
09dc5a  jnb 0xfd1a.0x9,0x09dc72
09dc5e  bmovn 0xff10.0x6,0xfd30.0x8
09dc62  bmov 0xfd1a.0x7,0xff10.0x6
09dc66  bmovn 0xff10.0x6,0xfd30.0x9
09dc6a  bcmp 0xfd1a.0x7,0xff10.0x6
09dc6e  jb 0xff10.0x1,0x09dc7c
09dc72  LAB_09dc72: mov r4,0xe416
09dc76  cmp r4,0x1df6
09dc7a  jmpr cc_ULE,0x09dc98
09dc7c  LAB_09dc7c: jb 0xfd30.0x9,0x09dc94
09dc80  jb 0xfd30.0x8,0x09dc94
09dc84  mov r4,0xe412
09dc88  cmp r4,#0xffff
09dc8c  jmpr cc_NC,0x09dc94
09dc8e  add r4,#0x1
09dc90  mov 0xe412,r4
09dc94  LAB_09dc94: bset 0xfd1a.0x3
09dc96  jmpr cc_UC,0x09dccc
09dc98  LAB_09dc98: movb RL4,0xe382
09dc9c  cmpb RL4,0x17f8
09dca0  jmpr cc_ULE,0x09dccc
09dca2  jb 0xfd1a.0x6,0x09dccc
09dca6  jb 0xfd30.0xa,0x09dccc
09dcaa  jb 0xfd1a.0x9,0x09dccc
09dcae  bclr 0xfd1a.0x3
09dcb0  mov r4,0xe418
09dcb4  cmp r4,0x1d2a
09dcb8  jmpr cc_ULE,0x09dccc
09dcba  jb 0xfd1a.0x9,0x09dccc
09dcbe  mov r5,0xe412
09dcc2  cmp r5,#0x0
09dcc4  jmpr cc_ULE,0x09dccc
09dcc6  sub r5,#0x1
09dcc8  mov 0xe412,r5
09dccc  LAB_09dccc: movb RL4,0xe39e
09dcd0  cmpb RL4,0x17fa
09dcd4  jmpr cc_NC,0x09dcd8
09dcd6  bclr 0xfd1a.0x4
09dcd8  LAB_09dcd8: jnb 0xfd1a.0x6,0x09dd1c
09dcdc  jb 0xfd8c.0x4,0x09dd1c
09dce0  movb RL4,0xe39e
09dce4  cmpb RL4,0x17fa
09dce8  jmpr cc_C,0x09dd1c
09dcea  jb 0xfd1a.0x4,0x09dd1c
09dcee  bset 0xfd1a.0x3
09dcf0  mov r12,0xe410
09dcf4  mov r13,0x17c8
09dcf8  calls 0x09854e
09dcfc  mov r12,r4
09dcfe  mov r13,0x17ca
09dd02  calls 0x0989c6
09dd06  mov 0xe410,r4
09dd0a  bset 0xfd1a.0x4
09dd0c  cmp r4,#0x1fe0
09dd10  jmpr cc_ULE,0x09dd4c
09dd12  mov r5,#0x1fe0
09dd16  mov 0xe410,r5
09dd1a  jmpr cc_UC,0x09dd4c
09dd1c  LAB_09dd1c: movb RL4,0xe39e
09dd20  cmpb RL4,0x17fa
09dd24  jmpr cc_C,0x09dd4c
09dd26  jb 0xfd1a.0x6,0x09dd4c
09dd2a  jb 0xfd8c.0x4,0x09dd4c
09dd2e  jb 0xfd1a.0x4,0x09dd4c
09dd32  mov r12,0xe410
09dd36  mov r13,0x17c6
09dd3a  calls 0x09909e
09dd3e  mov 0xe410,r4
09dd42  bset 0xfd1a.0x4
09dd44  jmpr cc_UC,0x09dd4c
09dd46  LAB_09dd46: bclr 0xfd1a.0x3
09dd48  mov 0xe412,0xff1c
09dd4c  LAB_09dd4c: jnb 0xfd30.0xa,0x09dd72
09dd50  movb RL4,0xe39e
09dd54  cmpb RL4,#0x5
09dd56  jmpr cc_NC,0x09dd72
09dd58  jb 0xfd8c.0x4,0x09dd72
09dd5c  movb RL5,0xe027
09dd60  cmpb RL5,0x17cc
09dd64  jmpr cc_UGT,0x09dd70
09dd66  cmpb RL5,0x17cd
09dd6a  jmpr cc_NC,0x09dd72
09dd6c  bclr 0xfd1a.0x6
09dd6e  jmpr cc_UC,0x09dd72
09dd70  LAB_09dd70: bset 0xfd1a.0x6
09dd72  LAB_09dd72: jnb 0xfd1a.0x6,0x09dd88
09dd76  movb RL4,0xe39e
09dd7a  cmpb RL4,#0x5
09dd7c  jmpr cc_ULE,0x09dd8e
09dd7e  movb RL5,0xe027
09dd82  cmpb RL5,0x17cd
09dd86  jmpr cc_NC,0x09dd8e
09dd88  LAB_09dd88: mov 0xe416,0xff1c
09dd8c  jmpr cc_UC,0x09dd9e
09dd8e  LAB_09dd8e: mov r4,0xe416
09dd92  cmp r4,#0xffff
09dd96  jmpr cc_NC,0x09dd9e
09dd98  add r4,#0x1
09dd9a  mov 0xe416,r4
09dd9e  LAB_09dd9e: jnb 0xfd2c.0xd,0x09dda8
09dda2  mov 0xe418,0xff1c
09dda6  rets
09dda8  LAB_09dda8: mov r4,0xe418
09ddac  cmp r4,#0xffff
09ddb0  jmpr cc_NC,0x09ddb8
09ddb2  add r4,#0x1
09ddb4  mov 0xe418,r4
09ddb8  LAB_09ddb8: rets
*/
