// sys_starter_ctrl_task @ 0ce35c  (694 bytes)

/* task 0x70 (10 ms): starter relay (P7.7/0xFDE8.15) state machine: P/N delay, start delay map
   0x9206E (zeroed), cutoff rpm 0x77173/77175, max crank time 0x7D6E0 (30 s), re-crank lockout
   0xCB3F (0x7033D = 100 = 1.0 s), $AE devctl */

void sys_starter_ctrl_task(void)

{
  bool bVar1;
  byte bVar2;
  ushort uVar3;
  undefined4 uVar4;
  
  uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  if (v_starter_boot_tmr != '\0') {
    v_starter_boot_tmr = v_starter_boot_tmr + -1;
  }
  if ((DAT_00fd74 & 0x40) == 0) {
    uVar3 = v_ped_start_cat_flags & 0xfeff;
    if (v_starter_pn_delay < 2) {
      if (v_starter_pn_delay != 0) {
        v_starter_pn_delay = 0;
        if ((DAT_00d152 & 0x200) == 0) {
          uVar3 = v_ped_start_cat_flags & 0xfe7f;
        }
        else {
          uVar3 = uVar3 | 0x80;
        }
      }
      v_ped_start_cat_flags = uVar3;
      if ((v_ped_start_cat_flags & 0x80) == 0) {
        if (v_trans_mode == '\0') {
LAB_0ce3ac:
          v_ped_start_cat_flags = v_ped_start_cat_flags | 0x100;
        }
      }
      else if (((DAT_00fd30 & 0x20) == 0) && ((v_can_tcu_gear == '\n' || (v_can_tcu_gear == '\t'))))
      goto LAB_0ce3ac;
    }
    else {
      v_starter_pn_delay = v_starter_pn_delay - 1;
      v_ped_start_cat_flags = uVar3;
    }
  }
  if ((v_starter_boot_tmr != '\0') && ((DAT_00fd30 & 0x8000) == 0)) {
    v_ped_start_cat_flags = v_ped_start_cat_flags | 0x20;
    goto LAB_0ce600;
  }
  if (v_starter_boot_tmr != '\0') {
    v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffdf | ((DAT_00fd30 & 0x4000) >> 0xe) << 5;
    v_starter_boot_tmr = '\0';
  }
  if ((v_ped_start_cat_flags & 0x20) == 0) {
    if ((((((DAT_00fd30 & 0x4000) == 0) || ((v_pwr_flags & 0x800) == 0)) || ((v_eng_flags & 1) == 0)
         ) || ((DAT_00cb3f != '\0' || ((v_sys_mode & 2) != 0)))) ||
       (((v_ped_start_cat_flags & 0x100) == 0 &&
        (((DAT_00fd74 & 0x40) == 0 ||
         (((v_trans_mode != '\0' && ((v_trans_mode != '\x02' || ((DAT_00fd30 & 0x800) == 0)))) &&
          (((v_trans_mode != '\x01' && (v_trans_mode != '\x03')) ||
           ((DAT_00c780 != '\n' && (DAT_00c780 != '\t')))))))))))) {
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffbf;
      if (DAT_00cb3f != '\0') {
        DAT_00cb3f = DAT_00cb3f + -1;
      }
    }
    else {
      if ((v_ped_start_cat_flags & 0x40) == 0) {
        v_starter_delay_tmr = lib_map1d_u16_x8(0xa06e,v_ect_start);
        v_ped_start_cat_flags = v_ped_start_cat_flags | 0x40;
      }
      if (v_starter_delay_tmr == 0) {
        v_ped_start_cat_flags = v_ped_start_cat_flags | 0x20;
        v_starter_crank_tmr = 0;
      }
      else {
        v_starter_delay_tmr = v_starter_delay_tmr + -1;
        v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffdf;
      }
    }
  }
  else {
    lib_axis_set_a_u8(0xe22,0x1c,v_ect_start);
    bVar1 = false;
    if ((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) {
      bVar2 = lib_split1d_u8((short)&m_lam_dly_adapt_p_air_wt,0x1d);
      if (v_rpm32 < bVar2) {
        DAT_00cb40 = 0;
      }
      else if (v_seg_cyl_cur != DAT_00cb41) {
        if (DAT_00cb40 < 4) {
          DAT_00cb40 = DAT_00cb40 + 1;
        }
        else {
          bVar1 = true;
        }
      }
      DAT_00cb41 = v_seg_cyl_cur;
    }
    if (((((v_pwr_flags & 0x800) == 0) ||
         ((((((DAT_00fd30 & 0x4000) == 0 && (c_starter_keyoff_abort <= v_starter_crank_tmr)) ||
            (uVar3 = lib_split1d_u16(0x16e0,0x1f), uVar3 <= v_starter_crank_tmr)) ||
           ((bVar2 = lib_split1d_u8(0x3173,0x1d), bVar2 <= v_rpm32 || (bVar1)))) ||
          ((v_sys_mode & 2) != 0)))) || ((v_trans_mode == '\x02' && ((DAT_00fd30 & 0x800) == 0))))
       || (((DAT_00fd74 & 0x40) == 0 && ((v_ped_start_cat_flags & 0x100) == 0)))) {
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffdf;
      if ((v_eng_flags & 1) == 0) {
        DAT_00cb3f = c_starter_recrank_lockout;
      }
    }
    else {
      v_starter_crank_tmr = v_starter_crank_tmr + 1;
    }
  }
  uVar4 = lib_bitset_u32(0,0,0xb);
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  if ((DAT_00d0f6 & DAT_00d34a) != 0 || (DAT_00d0f8 & DAT_00d34c) != 0) {
    if (((((bRam091813 & (byte)v_eng_flags) == 0) || ((v_can_flags & 0x8000) == 0)) ||
        ((v_flt_active_50 & 0x10) != 0)) ||
       ((((v_trans_mode != '\0' &&
          (((v_trans_mode != '\x01' && (v_trans_mode != '\x02')) ||
           ((v_can_tcu_gear != '\n' && (v_can_tcu_gear != '\t')))))) &&
         ((v_trans_mode != '\x03' || ((DAT_00c780 != '\n' && (DAT_00c780 != '\t')))))) ||
        ((((DAT_00fd30 & 0x4000) != 0 ||
          ((((v_drv_flags & 0x200) == 0 || ((v_drv_flags & 0x100) == 0)) || (DAT_00e696 != 0)))) ||
         ((v_pwr_flags & 0x800) == 0)))))) {
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffdf;
      diag_devctl_abort_e3();
      uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      if ((v_sys_mode & 0x40) == 0) {
        v_sys_mode = v_sys_mode | 0x40;
      }
      else {
        uVar4 = lib_bitset_u32(0,0,0xb);
        if (((ushort)uVar4 & DAT_00d34e) != 0 || ((ushort)((uint)uVar4 >> 0x10) & DAT_00d350) != 0)
        {
          v_ped_start_cat_flags = v_ped_start_cat_flags | 0x20;
          goto LAB_0ce5e4;
        }
      }
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xffdf;
    }
  }
LAB_0ce5e4:
  if ((v_starter_aux_cnt != '\0') &&
     (v_starter_aux_cnt = v_starter_aux_cnt + -1, v_starter_aux_cnt == '\0')) {
    v_sys_mode = v_sys_mode & 0xbf;
  }
LAB_0ce600:
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  if ((v_ped_start_cat_flags & 0x20) == 0) {
    v_out_cmd_flags = v_out_cmd_flags & 0x7fff;
    P7 = P7 & 0xff7f;
  }
  else {
    v_out_cmd_flags = v_out_cmd_flags | 0x8000;
    P7 = P7 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0ce35c  mov [-r0],r8
0ce35e  movb RL1,0xcb42
0ce362  jmpr cc_EQ,0x0ce368
0ce364  addb 0xcb42,0xff1e
0ce368  LAB_0ce368: jb 0xfd74.0x6,0x0ce3b4
0ce36c  bclr 0xfd66.0x8
0ce36e  movb RL1,0xcb43
0ce372  cmpb RL1,#0x1
0ce374  jmpr cc_UGT,0x0ce3b0
0ce376  cmpb RL1,#0x0
0ce378  jmpr cc_EQ,0x0ce38c
0ce37a  movb 0xcb43,0xff1c
0ce37e  mov r8,0xd152
0ce382  jnb r8.0x9,0x0ce38a
0ce386  bset 0xfd66.0x7
0ce388  jmpr cc_UC,0x0ce38c
0ce38a  LAB_0ce38a: bclr 0xfd66.0x7
0ce38c  LAB_0ce38c: jnb 0xfd66.0x7,0x0ce3a6
0ce390  jb 0xfd30.0x5,0x0ce3b4
0ce394  movb RL1,0xc77f
0ce398  cmpb RL1,#0xa
0ce39c  jmpr cc_EQ,0x0ce3ac
0ce39e  cmpb RL1,#0x9
0ce3a2  jmpr cc_NE,0x0ce3b4
0ce3a4  jmpr cc_UC,0x0ce3ac
0ce3a6  LAB_0ce3a6: movb RL1,0xcbba
0ce3aa  jmpr cc_NE,0x0ce3b4
0ce3ac  LAB_0ce3ac: bset 0xfd66.0x8
0ce3ae  jmpr cc_UC,0x0ce3b4
0ce3b0  LAB_0ce3b0: addb 0xcb43,0xff1e
0ce3b4  LAB_0ce3b4: movb RL1,0xcb42
0ce3b8  jmpr cc_EQ,0x0ce3c2
0ce3ba  jb 0xfd30.0xf,0x0ce3c2
0ce3be  jmpa cc_UC,0x0ce5fe
0ce3c2  LAB_0ce3c2: movb RL1,0xcb42
0ce3c6  cmpb RL1,#0x0
0ce3c8  jmpr cc_ULE,0x0ce3d2
0ce3ca  bmov 0xfd66.0x5,0xfd30.0xe
0ce3ce  movb 0xcb42,0xff1c
0ce3d2  LAB_0ce3d2: jb 0xfd66.0x5,0x0ce3da
0ce3d6  jmpa cc_UC,0x0ce4a2
0ce3da  LAB_0ce3da: mov r12,#0xe22
0ce3de  mov r13,#0x1c
0ce3e2  movbz r14,0xcb57
0ce3e6  calls 0x0a3002
0ce3ea  bclr r8.0xf
0ce3ec  movb RL1,0xcbba
0ce3f0  cmpb RL1,#0x1
0ce3f2  jmpr cc_EQ,0x0ce3f8
0ce3f4  cmpb RL1,#0x3
0ce3f6  jmpr cc_NE,0x0ce432
0ce3f8  LAB_0ce3f8: mov r12,#0x3175
0ce3fc  mov r13,#0x1d
0ce400  calls 0x0a3168
0ce404  cmpb RL4,0xcada
0ce408  jmpr cc_UGT,0x0ce426
0ce40a  movb RL1,0xcae0
0ce40e  cmpb RL1,0xcb41
0ce412  jmpr cc_EQ,0x0ce42a
0ce414  movb RL2,0xcb40
0ce418  cmpb RL2,#0x4
0ce41a  jmpr cc_NC,0x0ce422
0ce41c  subb 0xcb40,0xff1e
0ce420  jmpr cc_UC,0x0ce42a
0ce422  LAB_0ce422: bset r8.0xf
0ce424  jmpr cc_UC,0x0ce42a
0ce426  LAB_0ce426: movb 0xcb40,0xff1c
0ce42a  LAB_0ce42a: movb RL1,0xcae0
0ce42e  movb 0xcb41,RL1
0ce432  LAB_0ce432: jnb 0xfd8a.0xb,0x0ce488
0ce436  jb 0xfd30.0xe,0x0ce444
0ce43a  mov r12,0xe44e
0ce43e  cmp r12,0x75a
0ce442  jmpr cc_NC,0x0ce488
0ce444  LAB_0ce444: mov r12,#0x16e0
0ce448  mov r13,#0x1f
0ce44c  calls 0x0a31a0
0ce450  cmp r4,0xe44e
0ce454  jmpr cc_ULE,0x0ce488
0ce456  mov r12,#0x3173
0ce45a  mov r13,#0x1d
0ce45e  calls 0x0a3168
0ce462  cmpb RL4,0xcada
0ce466  jmpr cc_ULE,0x0ce488
0ce468  jb r8.0xf,0x0ce488
0ce46c  movb RL1,0xce0c
0ce470  jb r1.0x1,0x0ce488
0ce474  movb RL2,0xcbba
0ce478  cmpb RL2,#0x2
0ce47a  jmpr cc_NE,0x0ce480
0ce47c  jnb 0xfd30.0xb,0x0ce488
0ce480  LAB_0ce480: jb 0xfd74.0x6,0x0ce49a
0ce484  jb 0xfd66.0x8,0x0ce49a
0ce488  LAB_0ce488: bclr 0xfd66.0x5
0ce48a  jb 0xfdbe.0x0,0x0ce528
0ce48e  movb RL1,0x33d
0ce492  movb 0xcb3f,RL1
0ce496  jmpa cc_UC,0x0ce528
0ce49a  LAB_0ce49a: sub 0xe44e,0xff1e
0ce49e  jmpa cc_UC,0x0ce528
0ce4a2  LAB_0ce4a2: jnb 0xfd30.0xe,0x0ce51c
0ce4a6  jnb 0xfd8a.0xb,0x0ce51c
0ce4aa  jnb 0xfdbe.0x0,0x0ce51c
0ce4ae  movb RL1,0xcb3f
0ce4b2  jmpa cc_NE,0x0ce51c
0ce4b6  movb RL2,0xce0c
0ce4ba  jb r2.0x1,0x0ce51c
0ce4be  jb 0xfd66.0x8,0x0ce4f0
0ce4c2  jnb 0xfd74.0x6,0x0ce51c
0ce4c6  movb RL3,0xcbba
0ce4ca  jmpr cc_EQ,0x0ce4f0
0ce4cc  cmpb RL3,#0x2
0ce4ce  jmpr cc_NE,0x0ce4d4
0ce4d0  jb 0xfd30.0xb,0x0ce4f0
0ce4d4  LAB_0ce4d4: movb RL1,0xcbba
0ce4d8  cmpb RL1,#0x1
0ce4da  jmpr cc_EQ,0x0ce4e0
0ce4dc  cmpb RL1,#0x3
0ce4de  jmpr cc_NE,0x0ce51c
0ce4e0  LAB_0ce4e0: movb RL1,0xc780
0ce4e4  cmpb RL1,#0xa
0ce4e8  jmpr cc_EQ,0x0ce4f0
0ce4ea  cmpb RL1,#0x9
0ce4ee  jmpr cc_NE,0x0ce51c
0ce4f0  LAB_0ce4f0: jb 0xfd66.0x6,0x0ce506
0ce4f4  mov r12,#0xa06e
0ce4f8  movbz r13,0xcb57
0ce4fc  calls 0x0a35ae
0ce500  mov 0xe450,r4
0ce504  bset 0xfd66.0x6
0ce506  LAB_0ce506: mov r8,0xe450
0ce50a  jmpr cc_NE,0x0ce514
0ce50c  bset 0xfd66.0x5
0ce50e  mov 0xe44e,0xff1c
0ce512  jmpr cc_UC,0x0ce528
0ce514  LAB_0ce514: add 0xe450,0xff1e
0ce518  bclr 0xfd66.0x5
0ce51a  jmpr cc_UC,0x0ce528
0ce51c  LAB_0ce51c: bclr 0xfd66.0x6
0ce51e  movb RL1,0xcb3f
0ce522  jmpr cc_EQ,0x0ce528
0ce524  addb 0xcb3f,0xff1e
0ce528  LAB_0ce528: mov r12,#0x0
0ce52a  mov r13,#0x0
0ce52c  mov r14,#0xb
0ce52e  calls 0x0ae07a
0ce532  mov 0xd0f6,r4
0ce536  mov 0xd0f8,r5
0ce53a  and r4,0xd34a
0ce53e  and r5,0xd34c
0ce542  or r4,r5
0ce544  jmpa cc_EQ,0x0ce5e4
0ce548  movb RL1,0x9813
0ce54c  andb RL1,0xfdbe
0ce550  jmpa cc_EQ,0x0ce5de
0ce554  jnb 0xfd36.0xf,0x0ce5de
0ce558  jb 0xfda8.0x4,0x0ce5de
0ce55c  movb RL1,0xcbba
0ce560  jmpr cc_EQ,0x0ce592
0ce562  cmpb RL1,#0x1
0ce564  jmpr cc_EQ,0x0ce56a
0ce566  cmpb RL1,#0x2
0ce568  jmpr cc_NE,0x0ce57a
0ce56a  LAB_0ce56a: movb RL1,0xc77f
0ce56e  cmpb RL1,#0xa
0ce572  jmpr cc_EQ,0x0ce592
0ce574  cmpb RL1,#0x9
0ce578  jmpr cc_EQ,0x0ce592
0ce57a  LAB_0ce57a: movb RL1,0xcbba
0ce57e  cmpb RL1,#0x3
0ce580  jmpr cc_NE,0x0ce5de
0ce582  movb RL2,0xc780
0ce586  cmpb RL2,#0xa
0ce58a  jmpr cc_EQ,0x0ce592
0ce58c  cmpb RL2,#0x9
0ce590  jmpr cc_NE,0x0ce5de
0ce592  LAB_0ce592: jb 0xfd30.0xe,0x0ce5de
0ce596  jnb 0xfd40.0x9,0x0ce5de
0ce59a  jnb 0xfd40.0x8,0x0ce5de
0ce59e  mov r8,0xe696
0ce5a2  jmpr cc_NE,0x0ce5de
0ce5a4  jnb 0xfd8a.0xb,0x0ce5de
0ce5a8  movb RL1,0xce0c
0ce5ac  jnb r1.0x6,0x0ce5d2
0ce5b0  mov r12,#0x0
0ce5b2  mov r13,#0x0
0ce5b4  mov r14,#0xb
0ce5b6  calls 0x0ae07a
0ce5ba  mov 0xd0f6,r4
0ce5be  mov 0xd0f8,r5
0ce5c2  and r4,0xd34e
0ce5c6  and r5,0xd350
0ce5ca  or r4,r5
0ce5cc  jmpr cc_EQ,0x0ce5da
0ce5ce  bset 0xfd66.0x5
0ce5d0  jmpr cc_UC,0x0ce5e4
0ce5d2  LAB_0ce5d2: movb RL1,#0x40
0ce5d6  orb 0xce0c,RL1
0ce5da  LAB_0ce5da: bclr 0xfd66.0x5
0ce5dc  jmpr cc_UC,0x0ce5e4
0ce5de  LAB_0ce5de: bclr 0xfd66.0x5
0ce5e0  calls 0x0ae094
0ce5e4  LAB_0ce5e4: movb RL1,0xcb3e
0ce5e8  jmpr cc_EQ,0x0ce600
0ce5ea  addb 0xcb3e,0xff1e
0ce5ee  movb RL1,0xcb3e
0ce5f2  jmpr cc_NE,0x0ce600
0ce5f4  movb RL2,#0xbf
0ce5f8  andb 0xce0c,RL2
0ce5fc  jmpr cc_UC,0x0ce600
0ce5fe  LAB_0ce5fe: bset 0xfd66.0x5
0ce600  LAB_0ce600: jnb 0xfd66.0x5,0x0ce60a
0ce604  bset 0xfde8.0xf
0ce606  bset 0xffd0.0x7
0ce608  jmpr cc_UC,0x0ce60e
0ce60a  LAB_0ce60a: bclr 0xfde8.0xf
0ce60c  bclr 0xffd0.0x7
0ce60e  LAB_0ce60e: mov r8,[r0+]
0ce610  rets
*/
