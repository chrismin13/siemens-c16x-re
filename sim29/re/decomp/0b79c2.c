// idle_ctrl_enable_state @ 0b79c2  (402 bytes)

/* Called by 0b7212: evaluate fault inhibit 0xFD3C.15 and idle entry/exit state machine 0xE184
   (0=off, 1=post-crank, 2=active -> 0xFD3C.14) */

void idle_ctrl_enable_state(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  char cVar5;
  byte bVar6;
  ushort uVar7;
  
  uVar1 = DAT_00fd78;
  if ((((((uVar1 & 2) == 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0)) &&
       (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0)) &&
      ((uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0 &&
       (uVar1 = v_ign_flags_b, (uVar1 & 0x100) == 0)))) &&
     ((((uVar1 = v_vss_tc_flags, (uVar1 & 0x10) == 0 &&
        ((uVar1 = v_mon_state_flags, (uVar1 & 0x100) == 0 &&
         (uVar1 = v_fan_evap_flags_fd28, (uVar1 & 1) == 0)))) &&
       (uVar1 = v_fan_evap_flags_fd28, (uVar1 & 2) == 0)) &&
      (uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) == 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar7 = PSW;
  uVar1 = v_idle_flags;
  v_idle_flags = uVar1 & 0x7fff | ((uVar7 & 0x40) >> 6) << 0xf;
  cVar5 = v_idle_ctrl_state;
  if (cVar5 == '\0') {
    DAT_00cb50 = DAT_0f1cb8;
    v_idle_ctrl_state = 0;
    uVar1 = v_idle_flags;
    v_idle_flags = uVar1 & 0xbfff;
    DAT_00cb48 = 0;
    uVar1 = v_inj_cut_flags;
    v_inj_cut_flags = uVar1 & 0xfffe;
    DAT_00cb4a = 0;
    DAT_00cb4c = 0;
    DAT_00e185 = 0;
    uVar1 = v_eng_state_flags;
    if ((((uVar1 & 0x200) == 0) && (uVar1 = v_inj_cut_flags, (uVar1 & 2) != 0)) &&
       ((uVar1 = v_eng_state_flags, (uVar1 & 0x400) != 0 ||
        (uVar1 = v_eng_state_flags, (uVar1 & 0x1000) != 0)))) {
      v_idle_ctrl_state = 1;
    }
    else {
      uVar1 = v_eng_state_flags;
      if (((uVar1 & 0x400) != 0) ||
         ((uVar1 = v_eng_state_flags, (uVar1 & 0x1000) != 0 &&
          (uVar1 = v_baro_hist_flags, (uVar1 & 0x1000) == 0)))) {
        v_idle_ctrl_state = 2;
        uVar4 = v_rpm_u16;
        DAT_00cb4e = uVar4;
      }
    }
    uVar4 = v_inj_cut_flags;
    uVar1 = v_eng_state_flags;
    uVar7 = v_inj_cut_flags;
    v_inj_cut_flags = uVar7 & 0xfffd | ((uVar1 & 0x200) >> 9) << 1;
    return;
  }
  if (cVar5 == '\x01') {
    uVar1 = v_eng_state_flags;
    if (((uVar1 & 0x400) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x1000) == 0)) {
      v_idle_ctrl_state = 0;
      uVar1 = v_idle_flags;
      v_idle_flags = uVar1 & 0xbfff;
      return;
    }
    sVar2 = v_idle_rpm_err_eff;
    if ((sVar2 < 1) || (cVar5 = v_rpm_accel_s8, cVar5 < '\0')) {
      uVar1 = v_idle_flags;
      v_idle_flags = uVar1 | 0x4000;
      return;
    }
  }
  else if (cVar5 == '\x02') {
    uVar1 = v_eng_state_flags;
    if (((uVar1 & 0x400) == 0) &&
       ((uVar1 = v_eng_state_flags, (uVar1 & 0x1000) == 0 ||
        (uVar1 = v_baro_hist_flags, (uVar1 & 0x1000) != 0)))) {
      v_idle_ctrl_state = 0;
      uVar1 = v_idle_flags;
      v_idle_flags = uVar1 & 0xbfff;
      return;
    }
    uVar1 = v_idle_flags;
    if ((uVar1 & 0x4000) == 0) {
      sVar2 = v_idle_rpm_err_eff;
      if (-1 < sVar2) {
        uVar1 = v_idle_flags;
        v_idle_flags = uVar1 | 0x4000;
        return;
      }
      uVar1 = v_inj_cut_flags;
      if ((uVar1 & 1) == 0) {
        if (DAT_0f1eae == 0) {
          DAT_00cb48 = 0;
        }
        else {
          cVar5 = DAT_00e185;
          DAT_00e185 = cVar5 + '\x01';
          bVar6 = DAT_00e185;
          if (DAT_0f1eae <= bVar6) {
            sVar2 = DAT_00cb4e;
            sVar3 = v_rpm_u16;
            DAT_00cb48 = sVar2 - sVar3;
            if (sVar2 - sVar3 < 1) {
              DAT_00e185 = 0;
              uVar4 = v_rpm_u16;
              DAT_00cb4e = uVar4;
            }
            else {
              uVar1 = v_inj_cut_flags;
              v_inj_cut_flags = uVar1 | 1;
            }
          }
        }
      }
      uVar1 = v_inj_cut_flags;
      if ((uVar1 & 1) != 0) {
        uVar1 = v_inj_cut_flags;
        if ((uVar1 & 4) == 0) {
          uVar4 = v_rpm_u16;
          DAT_00cb4e = uVar4;
          uVar1 = v_inj_cut_flags;
          v_inj_cut_flags = uVar1 | 4;
        }
        uVar1 = DAT_00cb4a;
        sVar2 = DAT_00cb4a;
        DAT_00cb4a = sVar2 + 1;
        if (DAT_0f1eac <= uVar1) {
          sVar2 = DAT_00cb4e;
          sVar3 = v_rpm_u16;
          DAT_00cb50 = sVar2 - sVar3;
          DAT_00cb4a = 0;
          uVar1 = v_inj_cut_flags;
          v_inj_cut_flags = uVar1 & 0xfffb;
          sVar2 = DAT_00cb50;
          sVar3 = DAT_00cb50;
          if (DAT_0f1cb8 != sVar3 && DAT_0f1cb8 - sVar3 < 0 == SBORROW2(DAT_0f1cb8,sVar2)) {
            uVar1 = v_idle_flags;
            v_idle_flags = uVar1 | 0x4000;
          }
        }
      }
      sVar2 = DAT_00cb4c;
      DAT_00cb4c = sVar2 + 1;
      uVar1 = DAT_00cb4c;
      if (DAT_0f1e96 < uVar1) {
        uVar1 = v_idle_flags;
        v_idle_flags = uVar1 | 0x4000;
        return;
      }
    }
  }
  else {
    v_idle_ctrl_state = 0;
    uVar1 = v_idle_flags;
    v_idle_flags = uVar1 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0b79c2  jb 0xfd78.0x1,0x0b79fe
0b79c6  jmpr cc_UC,0x0b79c8
0b79c8  LAB_0b79c8: jb 0xfd72.0x8,0x0b79fe
0b79cc  jmpr cc_UC,0x0b79ce
0b79ce  LAB_0b79ce: jb 0xfd52.0x4,0x0b79fe
0b79d2  jmpr cc_UC,0x0b79d4
0b79d4  LAB_0b79d4: jb 0xfd50.0x8,0x0b79fe
0b79d8  jmpr cc_UC,0x0b79da
0b79da  LAB_0b79da: jb 0xfd3a.0x8,0x0b79fe
0b79de  jmpr cc_UC,0x0b79e0
0b79e0  LAB_0b79e0: jb 0xfd8c.0x4,0x0b79fe
0b79e4  jmpr cc_UC,0x0b79e6
0b79e6  LAB_0b79e6: jb 0xfd5a.0x8,0x0b79fe
0b79ea  jmpr cc_UC,0x0b79ec
0b79ec  LAB_0b79ec: jb 0xfd28.0x0,0x0b79fe
0b79f0  jmpr cc_UC,0x0b79f2
0b79f2  LAB_0b79f2: jb 0xfd28.0x1,0x0b79fe
0b79f6  jmpr cc_UC,0x0b79f8
0b79f8  LAB_0b79f8: jb 0xfdf4.0x8,0x0b79fe
0b79fc  jmpr cc_UC,0x0b7a02
0b79fe  LAB_0b79fe: bset 0xff10.0x6
0b7a00  jmpr cc_UC,0x0b7a04
0b7a02  LAB_0b7a02: bclr 0xff10.0x6
0b7a04  LAB_0b7a04: bmov 0xfd3c.0xf,0xff10.0x6
0b7a08  movb RL4,0xe184
0b7a0c  cmpb RL4,#0x0
0b7a0e  jmpr cc_EQ,0x0b7a1c
0b7a10  cmpb RL4,#0x1
0b7a12  jmpr cc_EQ,0x0b7a74
0b7a14  cmpb RL4,#0x2
0b7a16  jmpr cc_EQ,0x0b7a98
0b7a18  jmpa cc_UC,0x0b7b4c
0b7a1c  LAB_0b7a1c: mov r4,0x1cb8
0b7a20  mov 0xcb50,r4
0b7a24  movb 0xe184,0xff1c
0b7a28  bclr 0xfd3c.0xe
0b7a2a  mov 0xcb48,0xff1c
0b7a2e  bclr 0xfd3e.0x0
0b7a30  mov 0xcb4a,0xff1c
0b7a34  mov 0xcb4c,0xff1c
0b7a38  movb 0xe185,0xff1c
0b7a3c  jb 0xfd30.0x9,0x0b7a54
0b7a40  jnb 0xfd3e.0x1,0x0b7a54
0b7a44  jb 0xfd30.0xa,0x0b7a4c
0b7a48  jnb 0xfd30.0xc,0x0b7a54
0b7a4c  LAB_0b7a4c: movb RL4,#0x1
0b7a4e  movb 0xe184,RL4
0b7a52  jmpr cc_UC,0x0b7a6e
0b7a54  LAB_0b7a54: jb 0xfd30.0xa,0x0b7a60
0b7a58  jnb 0xfd30.0xc,0x0b7a6e
0b7a5c  jb 0xfd1c.0xc,0x0b7a6e
0b7a60  LAB_0b7a60: movb RL4,#0x2
0b7a62  movb 0xe184,RL4
0b7a66  mov r4,0xd198
0b7a6a  mov 0xcb4e,r4
0b7a6e  LAB_0b7a6e: bmov 0xfd3e.0x1,0xfd30.0x9
0b7a72  rets
0b7a74  LAB_0b7a74: jb 0xfd30.0xa,0x0b7a84
0b7a78  jb 0xfd30.0xc,0x0b7a84
0b7a7c  movb 0xe184,0xff1c
0b7a80  bclr 0xfd3c.0xe
0b7a82  rets
0b7a84  LAB_0b7a84: mov r4,0xd1b2
0b7a88  cmp r4,#0x0
0b7a8a  jmpr cc_SLE,0x0b7a94
0b7a8c  movb RL4,0xe2c1
0b7a90  cmpb RL4,#0x0
0b7a92  jmpr cc_SGE,0x0b7b52
0b7a94  LAB_0b7a94: bset 0xfd3c.0xe
0b7a96  rets
0b7a98  LAB_0b7a98: jb 0xfd30.0xa,0x0b7aac
0b7a9c  jnb 0xfd30.0xc,0x0b7aa4
0b7aa0  jnb 0xfd1c.0xc,0x0b7aac
0b7aa4  LAB_0b7aa4: movb 0xe184,0xff1c
0b7aa8  bclr 0xfd3c.0xe
0b7aaa  rets
0b7aac  LAB_0b7aac: jb 0xfd3c.0xe,0x0b7b52
0b7ab0  mov r4,0xd1b2
0b7ab4  cmp r4,#0x0
0b7ab6  jmpr cc_SLT,0x0b7abc
0b7ab8  bset 0xfd3c.0xe
0b7aba  rets
0b7abc  LAB_0b7abc: jb 0xfd3e.0x0,0x0b7afc
0b7ac0  movb RL4,0x1eae
0b7ac4  cmpb RL4,#0x0
0b7ac6  jmpr cc_EQ,0x0b7af8
0b7ac8  subb 0xe185,0xff1e
0b7acc  movb RL5,0xe185
0b7ad0  cmpb RL5,0x1eae
0b7ad4  jmpr cc_C,0x0b7afc
0b7ad6  mov r4,0xcb4e
0b7ada  sub r4,0xd198
0b7ade  mov 0xcb48,r4
0b7ae2  cmp r4,#0x0
0b7ae4  jmpr cc_SLE,0x0b7aea
0b7ae6  bset 0xfd3e.0x0
0b7ae8  jmpr cc_UC,0x0b7afc
0b7aea  LAB_0b7aea: movb 0xe185,0xff1c
0b7aee  mov r4,0xd198
0b7af2  mov 0xcb4e,r4
0b7af6  jmpr cc_UC,0x0b7afc
0b7af8  LAB_0b7af8: mov 0xcb48,0xff1c
0b7afc  LAB_0b7afc: jnb 0xfd3e.0x0,0x0b7b3a
0b7b00  jb 0xfd3e.0x2,0x0b7b0e
0b7b04  mov r4,0xd198
0b7b08  mov 0xcb4e,r4
0b7b0c  bset 0xfd3e.0x2
0b7b0e  LAB_0b7b0e: mov r4,0xcb4a
0b7b12  sub 0xcb4a,0xff1e
0b7b16  cmp r4,0x1eac
0b7b1a  jmpr cc_C,0x0b7b3a
0b7b1c  mov r4,0xcb4e
0b7b20  sub r4,0xd198
0b7b24  mov 0xcb50,r4
0b7b28  mov 0xcb4a,0xff1c
0b7b2c  bclr 0xfd3e.0x2
0b7b2e  mov r5,0x1cb8
0b7b32  cmp r5,0xcb50
0b7b36  jmpr cc_SLE,0x0b7b3a
0b7b38  bset 0xfd3c.0xe
0b7b3a  LAB_0b7b3a: sub 0xcb4c,0xff1e
0b7b3e  mov r4,0xcb4c
0b7b42  cmp r4,0x1e96
0b7b46  jmpr cc_ULE,0x0b7b52
0b7b48  bset 0xfd3c.0xe
0b7b4a  rets
0b7b4c  LAB_0b7b4c: movb 0xe184,0xff1c
0b7b50  bclr 0xfd3c.0xe
0b7b52  LAB_0b7b52: rets
*/
