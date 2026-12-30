// ac_wot_cutout_eval @ 09d232  (220 bytes)

/* Called by 09cc72: evaluates A/C WOT cutout when pedal/load 0xE2D7 > map 910c2(v_rpm_u8) up to cal
   0xF1907 consecutive cuts; manages cutout timers 0xC8E0 (0xF1948) & 0xC8E2 (0xF194A), returns
   allow in PSW.C */

void ac_wot_cutout_eval(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  undefined2 uVar6;
  
  uVar4 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar4 & 0xfdff;
  uVar4 = v_ac_ctrl_flags;
  v_ac_ctrl_flags = uVar4 & 0xfbff;
  uVar4 = v_mon_flags_fd18;
  if (((((uVar4 & 0x10) != 0) && (uVar4 = v_ac_ctrl_flags, (uVar4 & 0x20) != 0)) &&
      (uVar4 = DAT_00fd72, (uVar4 & 0x100) == 0)) &&
     ((uVar4 = v_mon_flags_fd18, (uVar4 & 0x20) != 0 &&
      (uVar4 = v_ac_ctrl_flags, (uVar4 & 0x80) != 0)))) {
    uVar3 = v_rpm_u8;
    bVar5 = lib_map1d_u8_x8(0x50c2,uVar3);
    bVar2 = v_pedal_u8;
    if ((((bVar5 < bVar2) &&
         ((uVar4 = v_pedal_flags_a, (uVar4 & 0x200) == 0 &&
          (uVar4 = v_eng_state_flags, (uVar4 & 0x20) != 0)))) && (sVar1 = DAT_00c8dc, sVar1 == 0))
       && (sVar1 = DAT_00c8e4, sVar1 == 0)) {
      uVar4 = v_ac_ctrl_flags;
      if ((uVar4 & 0x100) == 0) {
        uVar4 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar4 | 0x200;
        uVar4 = v_ac_ctrl_flags;
        v_ac_ctrl_flags = uVar4 | 0x100;
      }
      goto LAB_09d286;
    }
  }
  uVar4 = v_ac_ctrl_flags;
  if ((uVar4 & 0x100) != 0) {
    uVar4 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar4 | 0x400;
    uVar4 = v_ac_ctrl_flags;
    v_ac_ctrl_flags = uVar4 & 0xfeff;
  }
LAB_09d286:
  uVar4 = v_ac_ctrl_flags;
  if (((uVar4 & 0x200) == 0) || (bVar2 = v_ac_wot_cut_cnt, DAT_0f1907 <= bVar2)) {
    uVar4 = v_ac_ctrl_flags;
    if ((uVar4 & 0x400) == 0) {
      sVar1 = v_ac_wot_cut_tmr_a;
      if (sVar1 != 0) {
        uVar6 = lib_sub_sat_u16(sVar1,1);
        v_ac_wot_cut_tmr_a = uVar6;
      }
    }
    else {
      v_ac_wot_cut_tmr_a = 0;
    }
    sVar1 = v_ac_wot_cut_tmr_b;
    if (sVar1 != 0) {
      uVar6 = lib_sub_sat_u16(sVar1,1);
      v_ac_wot_cut_tmr_b = uVar6;
    }
  }
  else {
    v_ac_wot_cut_tmr_a = DAT_0f1948;
    sVar1 = v_ac_wot_cut_tmr_b;
    if (sVar1 == 0) {
      v_ac_wot_cut_tmr_b = DAT_0f194a;
    }
    else {
      uVar6 = lib_sub_sat_u16(sVar1,1);
      v_ac_wot_cut_tmr_b = uVar6;
    }
  }
  uVar4 = v_ac_ctrl_flags;
  if ((((uVar4 & 0x100) != 0) || (sVar1 = v_ac_wot_cut_tmr_b, sVar1 != 0)) &&
     ((uVar4 = v_ac_ctrl_flags, (uVar4 & 0x100) == 0 || (sVar1 = v_ac_wot_cut_tmr_a, sVar1 != 0))))
  {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
    return;
  }
  uVar4 = PSW;
  PSW = uVar4 | 0x40;
  return;
}


/* ---- disassembly ----
09d232  bclr 0xfd16.0x9
09d234  bclr 0xfd16.0xa
09d236  jnb 0xfd18.0x4,0x09d27e
09d23a  jnb 0xfd16.0x5,0x09d27e
09d23e  jb 0xfd72.0x8,0x09d27e
09d242  jnb 0xfd18.0x5,0x09d27e
09d246  jnb 0xfd16.0x7,0x09d27e
09d24a  mov r12,#0x50c2
09d24e  movbz r13,0xe2c0
09d252  calls 0x0979ca
09d256  cmpb RL4,0xe2d7
09d25a  jmpr cc_NC,0x09d27e
09d25c  jb 0xfd60.0x9,0x09d27e
09d260  jnb 0xfd30.0x5,0x09d27e
09d264  mov r4,0xc8dc
09d268  cmp r4,#0x0
09d26a  jmpr cc_NE,0x09d27e
09d26c  mov r5,0xc8e4
09d270  cmp r5,#0x0
09d272  jmpr cc_NE,0x09d27e
09d274  jb 0xfd16.0x8,0x09d286
09d278  bset 0xfd16.0x9
09d27a  bset 0xfd16.0x8
09d27c  jmpr cc_UC,0x09d286
09d27e  LAB_09d27e: jnb 0xfd16.0x8,0x09d286
09d282  bset 0xfd16.0xa
09d284  bclr 0xfd16.0x8
09d286  LAB_09d286: jnb 0xfd16.0x9,0x09d2bc
09d28a  movb RL4,0xe015
09d28e  cmpb RL4,0x1907
09d292  jmpr cc_NC,0x09d2bc
09d294  mov r4,0x1948
09d298  mov 0xc8e0,r4
09d29c  mov r5,0xc8e2
09d2a0  cmp r5,#0x0
09d2a2  jmpr cc_ULE,0x09d2b2
09d2a4  mov r12,r5
09d2a6  mov r13,#0x1
09d2a8  calls 0x09909e
09d2ac  mov 0xc8e2,r4
09d2b0  jmpr cc_UC,0x09d2ee
09d2b2  LAB_09d2b2: mov r4,0x194a
09d2b6  mov 0xc8e2,r4
09d2ba  jmpr cc_UC,0x09d2ee
09d2bc  LAB_09d2bc: jnb 0xfd16.0xa,0x09d2c6
09d2c0  mov 0xc8e0,0xff1c
09d2c4  jmpr cc_UC,0x09d2da
09d2c6  LAB_09d2c6: mov r4,0xc8e0
09d2ca  cmp r4,#0x0
09d2cc  jmpr cc_ULE,0x09d2da
09d2ce  mov r12,r4
09d2d0  mov r13,#0x1
09d2d2  calls 0x09909e
09d2d6  mov 0xc8e0,r4
09d2da  LAB_09d2da: mov r4,0xc8e2
09d2de  cmp r4,#0x0
09d2e0  jmpr cc_ULE,0x09d2ee
09d2e2  mov r12,r4
09d2e4  mov r13,#0x1
09d2e6  calls 0x09909e
09d2ea  mov 0xc8e2,r4
09d2ee  LAB_09d2ee: jb 0xfd16.0x8,0x09d2fa
09d2f2  mov r4,0xc8e2
09d2f6  cmp r4,#0x0
09d2f8  jmpr cc_EQ,0x09d306
09d2fa  LAB_09d2fa: jnb 0xfd16.0x8,0x09d30a
09d2fe  mov r4,0xc8e0
09d302  cmp r4,#0x0
09d304  jmpr cc_NE,0x09d30a
09d306  LAB_09d306: bset 0xff10.0x6
09d308  rets
09d30a  LAB_09d30a: bclr 0xff10.0x6
09d30c  rets
*/
