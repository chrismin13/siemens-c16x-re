// cru_switch_decode @ 0b4600  (1514 bytes)

/* 10 ms stalk decoder (table 0x90D4A): packs FD32.0..3 -> 0xC7DD (gated by !FD34.3 & c_cru_config
   bits 13..15); faults 0x0C..0x11 (0x0C/0x0D gated by bit 6 = 0 here); press timing 0xC7E1 vs
   0x702E7/0x70316/0x7033F -> cmd 0xC7DC and tap count 0xC7DE; c_cru_config.1=0 maps A=SET/+/ACCEL,
   B=RES/-/DECEL */

void cru_switch_decode(void)

{
  byte bVar1;
  bool bVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = lib_sub_sat_u8(v_vmax_kmh,c_cru_vset_max_margin);
  uVar3 = (uVar3 & 0xff) * 0x80;
  uVar4 = c_cru_vset_max;
  if (uVar3 <= c_cru_vset_max) {
    uVar4 = uVar3;
  }
  if ((c_cru_vset_min < v_veh_speed_f) && (v_veh_speed_f < uVar4)) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  v_cru_switch_bits = 0;
  if ((DAT_00fd34 & 8) == 0) {
    if (((c_cru_config & 0x4000) != 0) && ((DAT_00fd32 & 1) != 0)) {
      v_cru_switch_bits = 1;
    }
    if (((c_cru_config & 0x2000) != 0) && ((DAT_00fd32 & 2) != 0)) {
      v_cru_switch_bits = v_cru_switch_bits | 2;
    }
    if ((c_cru_config & 0x8000) != 0) {
      if ((DAT_00fd32 & 4) == 0) {
        v_cru_switch_bits = v_cru_switch_bits | 0x20;
      }
      else if ((DAT_00fd32 & 8) != 0) {
        v_cru_switch_bits = v_cru_switch_bits | 0x10;
      }
    }
  }
  if (((v_pwr_flags & 0x800) != 0) && (c_cru_vmin < v_veh_speed_f)) {
    if ((c_cru_config & 0xe000) != 0) {
      if ((v_cru_switch_bits & 3) == 3) {
        obd_fault_report_deb(0x11,4);
      }
      else {
        obd_fault_report_deb(0x11,0);
      }
      DAT_00fda0 = DAT_00fda0 & 0xfffd | v_flt_status_tmp & 2;
      if ((v_cru_switch_bits & 3) != 0) {
        if ((v_cru_switch_bits & v_cru_cancel_flt_mask) == 0) {
          obd_fault_report_deb(0x10,0);
        }
        else {
          obd_fault_report_deb(0x10,3);
        }
        DAT_00fda0 = DAT_00fda0 & 0xfffe | (v_flt_status_tmp & 2) >> 1;
      }
      if ((v_cru_switch_bits & 1) != 0) {
        if (((v_drv_flags & 0x100) == 0) || ((v_drv_flags & 0x200) == 0)) {
          obd_fault_report_deb(0xe,0);
        }
        else {
          obd_fault_report_deb(0xe,1);
        }
        v_flt_present_bits = v_flt_present_bits & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
      }
      if ((v_cru_switch_bits & 2) != 0) {
        if (((v_drv_flags & 0x100) == 0) || ((v_drv_flags & 0x200) == 0)) {
          obd_fault_report_deb(0xf,0);
        }
        else {
          obd_fault_report_deb(0xf,2);
        }
        v_flt_present_bits = v_flt_present_bits & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
      }
    }
    if ((c_cru_config & 0x40) != 0) {
      if (((((v_cru_flags & 0x4000) != 0) && ((v_drv_flags & 0x100) == 0)) &&
          ((v_drv_flags & 0x200) == 0)) && ((DAT_00fd34 & 0x20) == 0)) {
        if (v_veh_accel < c_cru_flt_decel_min) {
          obd_fault_report_deb(0xd,5);
        }
        else {
          obd_fault_report_deb(0xd,0);
        }
        v_flt_present_bits = v_flt_present_bits & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
      }
      if (c_cru_flt_accel_max < v_veh_accel) {
        if (v_cru_status != '\x01') goto LAB_0b47a2;
        obd_fault_report_deb(0xc,6);
      }
      else {
        obd_fault_report_deb(0xc,0);
      }
      v_flt_present_bits = v_flt_present_bits & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
    }
  }
LAB_0b47a2:
  switch(v_cru_switch_state) {
  case 0:
    if (v_cru_switch_bits == 0) {
      v_cru_switch_cmd = 0;
      return;
    }
    if ((v_cru_switch_bits == 0x20) || (v_cru_switch_bits == 0x10)) {
      v_cru_switch_state = 5;
      v_cru_switch_timer = 0;
      return;
    }
    if (v_cru_switch_bits == 2) {
      v_cru_switch_state = 3;
      v_cru_switch_timer = 0;
      return;
    }
    if (v_cru_switch_bits == 1) {
      v_cru_switch_state = 1;
      v_cru_switch_timer = 0;
      return;
    }
    v_cru_switch_cmd = 2;
    return;
  case 1:
    bVar1 = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == 1) {
      if (bVar1 <= c_cru_hold_time) {
        v_cru_switch_timer = bVar1;
        return;
      }
      v_cru_switch_state = 2;
      v_cru_switch_timer = bVar1;
      return;
    }
    if (bVar1 <= c_cru_press_deb) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    if ((v_cru_flags & 0x4000) != 0) {
      v_cru_switch_timer = bVar1;
      if ((c_cru_config & 2) == 0) {
        if (v_cru_state == '\x06') {
          if ((c_cru_config & 0x40) != 0) {
            v_cru_switch_state = 0;
            return;
          }
        }
        else if (((((c_cru_config & 0x40) != 0) || (v_cru_state != '\x01')) ||
                 (uVar3 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget),
                 uVar3 <= c_cru_tapdn_hold_diff)) && (v_cru_status != '\x02')) {
          if (v_veh_speed_f <= c_cru_vmin) {
            v_cru_switch_state = 0;
            return;
          }
          if (c_cru_vmax <= v_veh_speed_f) {
            v_cru_switch_state = 0;
            return;
          }
          goto LAB_0b4acc;
        }
      }
      else if ((v_cru_state != '\x06') && (v_cru_status != '\x02')) {
        if ((v_cru_state == '\x01') &&
           (uVar3 = lib_absdiff_u16(v_cru_vtarget,v_veh_speed_f), c_cru_tapdn_hold_diff < uVar3)) {
          v_cru_switch_state = 0;
          return;
        }
        if (v_veh_speed_f <= c_cru_vmin) {
          v_cru_switch_state = 0;
          return;
        }
        if (c_cru_vmax <= v_veh_speed_f) {
          v_cru_switch_state = 0;
          return;
        }
        goto LAB_0b4b30;
      }
      if (bVar2) {
        v_cru_switch_cmd = 7;
        v_cru_tap_count = 0;
        v_cru_switch_state = 0;
        return;
      }
      v_cru_switch_state = 0;
      return;
    }
    if (!bVar2) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    if (bVar1 < c_cru_set_hold_min) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    break;
  case 2:
    if (v_cru_switch_bits != 1) {
      if (((v_cru_flags & 0x4000) != 0) && (v_cru_status != '\x02')) {
        v_cru_switch_state = 0;
        return;
      }
      if (!bVar2) {
        v_cru_switch_state = 0;
        return;
      }
      if (v_cru_switch_cmd != '\0') {
        v_cru_switch_state = 0;
        return;
      }
      v_cru_switch_cmd = 7;
      v_cru_switch_state = 0;
      return;
    }
    if ((v_cru_flags & 0x4000) == 0) {
      return;
    }
    if (v_veh_speed_f <= c_cru_vmin) {
      return;
    }
    if (c_cru_vmax <= v_veh_speed_f) {
      return;
    }
    if (v_cru_status != '\x01') {
      return;
    }
    if ((c_cru_config & 0x40) != 0) {
      if (v_cru_state != '\x01') {
        return;
      }
      uVar3 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget);
      if (c_cru_tapdn_hold_diff < uVar3) {
        return;
      }
    }
    if ((c_cru_config & 2) == 0) {
      v_cru_switch_cmd = 6;
      return;
    }
    v_cru_switch_cmd = 8;
    return;
  case 3:
    bVar1 = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == 2) {
      if (bVar1 <= c_cru_hold_time) {
        v_cru_switch_timer = bVar1;
        return;
      }
      v_cru_switch_state = 4;
      v_cru_switch_timer = bVar1;
      return;
    }
    if (bVar1 <= c_cru_press_deb) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    if ((v_cru_flags & 0x4000) != 0) {
      if (v_cru_state == '\x06') {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar1;
        return;
      }
      if (v_veh_speed_f <= c_cru_vmin) {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar1;
        return;
      }
      if (c_cru_vmax <= v_veh_speed_f) {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar1;
        return;
      }
      if (v_cru_status != '\x01') {
        v_cru_switch_state = 0;
        v_cru_switch_timer = bVar1;
        return;
      }
      if ((c_cru_config & 2) != 0) {
        v_cru_switch_timer = bVar1;
        if ((v_cru_state == '\x01') &&
           (uVar3 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget), c_cru_tapdn_hold_diff < uVar3)) {
          if ((c_cru_config & 0x40) == 0) {
            v_cru_switch_cmd = 7;
            v_cru_tap_count = 0;
            v_cru_switch_state = 0;
            return;
          }
          v_cru_switch_state = 0;
          return;
        }
LAB_0b4acc:
        v_cru_switch_cmd = 3;
        v_cru_tap_count = v_cru_tap_count + '\x01';
        v_cru_switch_state = 0;
        return;
      }
      v_cru_switch_timer = bVar1;
      if ((v_cru_state == '\x01') &&
         (uVar3 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget), c_cru_tapdn_hold_diff < uVar3)) {
        v_cru_switch_state = 0;
        return;
      }
LAB_0b4b30:
      v_cru_switch_cmd = 4;
      v_cru_tap_count = v_cru_tap_count + -1;
      v_cru_switch_state = 0;
      return;
    }
    if (!bVar2) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    if (bVar1 < c_cru_set_hold_min) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    if (v_cru_vtarget != 0) {
      v_cru_switch_timer = bVar1;
      uVar3 = lib_sub_sat_u16(v_veh_speed_f,v_cru_vtarget);
      if (c_cru_res_win_hi < uVar3) {
        v_cru_switch_state = 0;
        return;
      }
      uVar3 = lib_sub_sat_u16(v_cru_vtarget,v_veh_speed_f);
      if (uVar3 <= c_cru_res_win_lo) {
        v_cru_switch_cmd = 5;
        v_cru_switch_state = 0;
        return;
      }
      v_cru_switch_state = 0;
      return;
    }
    if ((c_cru_config & 0x40) != 0) {
      v_cru_switch_state = 0;
      v_cru_switch_timer = bVar1;
      return;
    }
    break;
  case 4:
    if (v_cru_switch_bits == 2) {
      if ((v_cru_flags & 0x4000) == 0) {
        return;
      }
      if (v_veh_speed_f <= c_cru_vmin) {
        return;
      }
      if (c_cru_vmax <= v_veh_speed_f) {
        return;
      }
      if (v_cru_status != '\x01') {
        return;
      }
      if ((c_cru_config & 0x40) != 0) {
        if (v_cru_state != '\x01') {
          return;
        }
        uVar3 = lib_absdiff_u16(v_veh_speed_f,v_cru_vtarget);
        if (c_cru_tapdn_hold_diff < uVar3) {
          return;
        }
      }
      if ((c_cru_config & 2) != 0) {
        v_cru_switch_cmd = 6;
        return;
      }
      v_cru_switch_cmd = 8;
      return;
    }
    v_cru_switch_state = 0;
    if ((v_cru_flags & 0x4000) != 0) {
      v_cru_switch_state = 0;
      return;
    }
    if (!bVar2) {
      v_cru_switch_state = 0;
      return;
    }
    if (v_cru_vtarget == 0) {
      if ((c_cru_config & 0x40) != 0) {
        v_cru_switch_state = 0;
        return;
      }
      v_cru_switch_cmd = 7;
      v_cru_switch_state = 0;
      return;
    }
    uVar3 = lib_sub_sat_u16(v_veh_speed_f,v_cru_vtarget);
    if (uVar3 <= c_cru_res_win_hi) {
      uVar3 = lib_sub_sat_u16(v_cru_vtarget,v_veh_speed_f);
      if (c_cru_res_win_lo < uVar3) {
        return;
      }
      v_cru_switch_cmd = 5;
      return;
    }
    return;
  case 5:
    v_cru_switch_timer = v_cru_switch_timer + 1;
    if (v_cru_switch_bits == 0x20) {
      if (v_cru_switch_timer <= c_cru_press_deb) {
        return;
      }
      v_cru_flags = v_cru_flags | 0x40;
    }
    else {
      if (v_cru_switch_bits != 0x10) {
        v_cru_switch_state = 0;
        return;
      }
      if (v_cru_switch_timer <= c_cru_press_deb) {
        return;
      }
    }
    if ((c_cru_config & 0x8000) == 0) {
      v_cru_cancel_reason = v_cru_cancel_reason & 3 | 4;
      v_cru_switch_cmd = 1;
      v_cru_switch_state = 0;
      return;
    }
    v_cru_cancel_reason = v_cru_cancel_reason & 3 | 8;
    v_cru_switch_cmd = 1;
    v_cru_switch_state = 0;
    return;
  default:
    v_cru_switch_cmd = 1;
    v_cru_switch_state = 0;
    return;
  }
  v_cru_switch_timer = v_cru_switch_timer + '\x01';
  v_cru_switch_state = 0;
  v_cru_switch_cmd = 7;
  return;
}


/* ---- disassembly ----
0b4600  mov [-r0],r8
0b4602  movbz r12,0xc8b6
0b4606  movbz r13,0x43f
0b460a  calls 0x0a4e94
0b460e  movbz r8,RL4
0b4610  shl r8,#0x7
0b4612  mov r12,r8
0b4614  cmp r12,0x8ae
0b4618  jmpr cc_ULE,0x0b461e
0b461a  mov r12,0x8ae
0b461e  LAB_0b461e: mov r8,0xd1ac
0b4622  cmp r8,0x8b0
0b4626  jmpr cc_ULE,0x0b4632
0b4628  cmp r12,0xd1ac
0b462c  jmpr cc_ULE,0x0b4632
0b462e  bset r8.0xf
0b4630  jmpr cc_UC,0x0b4634
0b4632  LAB_0b4632: bclr r8.0xf
0b4634  LAB_0b4634: movb 0xc7dd,0xff1c
0b4638  jb 0xfd34.0x3,0x0b4682
0b463c  mov r12,0x530
0b4640  jnb r12.0xe,0x0b464e
0b4644  jnb 0xfd32.0x0,0x0b464e
0b4648  movb RL1,#0x1
0b464a  movb 0xc7dd,RL1
0b464e  LAB_0b464e: mov r12,0x530
0b4652  jnb r12.0xd,0x0b4660
0b4656  jnb 0xfd32.0x1,0x0b4660
0b465a  movb RL1,#0x2
0b465c  orb 0xc7dd,RL1
0b4660  LAB_0b4660: mov r12,0x530
0b4664  jnb r12.0xf,0x0b4682
0b4668  jb 0xfd32.0x2,0x0b4676
0b466c  movb RL1,#0x20
0b4670  orb 0xc7dd,RL1
0b4674  jmpr cc_UC,0x0b4682
0b4676  LAB_0b4676: jnb 0xfd32.0x3,0x0b4682
0b467a  movb RL1,#0x10
0b467e  orb 0xc7dd,RL1
0b4682  LAB_0b4682: jb 0xfd8a.0xb,0x0b468a
0b4686  jmpa cc_UC,0x0b47a2
0b468a  LAB_0b468a: mov r12,0xd1ac
0b468e  cmp r12,0x88c
0b4692  jmpa cc_ULE,0x0b47a2
0b4696  mov r13,0x530
0b469a  and r13,#0xe000
0b469e  jmpa cc_EQ,0x0b4740
0b46a2  movb RL1,0xc7dd
0b46a6  and r1,#0x3
0b46a8  cmp r1,#0x3
0b46aa  jmpr cc_NE,0x0b46b8
0b46ac  mov r12,#0x11
0b46b0  mov r13,#0x4
0b46b2  calls 0x0b6b68
0b46b6  jmpr cc_UC,0x0b46c2
0b46b8  LAB_0b46b8: mov r12,#0x11
0b46bc  mov r13,#0x0
0b46be  calls 0x0b6b68
0b46c2  LAB_0b46c2: bmov 0xfda0.0x1,0xfd9c.0x1
0b46c6  movb RL1,0xc7dd
0b46ca  and r1,#0x3
0b46cc  jmpr cc_EQ,0x0b46f4
0b46ce  movbz r12,0xc7dd
0b46d2  movbz r13,0xc7df
0b46d6  and r12,r13
0b46d8  jmpr cc_EQ,0x0b46e6
0b46da  mov r12,#0x10
0b46de  mov r13,#0x3
0b46e0  calls 0x0b6b68
0b46e4  jmpr cc_UC,0x0b46f0
0b46e6  LAB_0b46e6: mov r12,#0x10
0b46ea  mov r13,#0x0
0b46ec  calls 0x0b6b68
0b46f0  LAB_0b46f0: bmov 0xfda0.0x0,0xfd9c.0x1
0b46f4  LAB_0b46f4: movb RL1,0xc7dd
0b46f8  jnb r1.0x0,0x0b471a
0b46fc  jnb 0xfd40.0x8,0x0b470e
0b4700  jnb 0xfd40.0x9,0x0b470e
0b4704  mov r12,#0xe
0b4706  mov r13,#0x1
0b4708  calls 0x0b6b68
0b470c  jmpr cc_UC,0x0b4716
0b470e  LAB_0b470e: mov r12,#0xe
0b4710  mov r13,#0x0
0b4712  calls 0x0b6b68
0b4716  LAB_0b4716: bmov 0xfd9e.0xe,0xfd9c.0x1
0b471a  LAB_0b471a: movb RL1,0xc7dd
0b471e  jnb r1.0x1,0x0b4740
0b4722  jnb 0xfd40.0x8,0x0b472a
0b4726  jb 0xfd40.0x9,0x0b4734
0b472a  LAB_0b472a: mov r12,#0xf
0b472c  mov r13,#0x0
0b472e  calls 0x0b6b68
0b4732  jmpr cc_UC,0x0b473c
0b4734  LAB_0b4734: mov r12,#0xf
0b4736  mov r13,#0x2
0b4738  calls 0x0b6b68
0b473c  LAB_0b473c: bmov 0xfd9e.0xf,0xfd9c.0x1
0b4740  LAB_0b4740: mov r12,0x530
0b4744  jnb r12.0x6,0x0b47a2
0b4748  jnb 0xfd3c.0xe,0x0b4778
0b474c  jb 0xfd40.0x8,0x0b4778
0b4750  jb 0xfd40.0x9,0x0b4778
0b4754  jb 0xfd34.0x5,0x0b4778
0b4758  mov r13,0xd180
0b475c  cmp r13,0x8b8
0b4760  jmpr cc_SGE,0x0b476c
0b4762  mov r12,#0xd
0b4764  mov r13,#0x5
0b4766  calls 0x0b6b68
0b476a  jmpr cc_UC,0x0b4774
0b476c  LAB_0b476c: mov r12,#0xd
0b476e  mov r13,#0x0
0b4770  calls 0x0b6b68
0b4774  LAB_0b4774: bmov 0xfd9e.0xd,0xfd9c.0x1
0b4778  LAB_0b4778: mov r12,0xd180
0b477c  cmp r12,0x8bc
0b4780  jmpr cc_SLE,0x0b478c
0b4782  movb RL1,0xcb7f
0b4786  cmpb RL1,#0x1
0b4788  jmpr cc_NE,0x0b47a2
0b478a  jmpr cc_UC,0x0b4796
0b478c  LAB_0b478c: mov r12,#0xc
0b478e  mov r13,#0x0
0b4790  calls 0x0b6b68
0b4794  jmpr cc_UC,0x0b479e
0b4796  LAB_0b4796: mov r12,#0xc
0b4798  mov r13,#0x6
0b479a  calls 0x0b6b68
0b479e  LAB_0b479e: bmov 0xfd9e.0xc,0xfd9c.0x1
0b47a2  LAB_0b47a2: movb RL1,0xc7e0
0b47a6  cmpb RL1,#0x5
0b47a8  default: jmpa cc_UGT,0x0b4bdc
0b47ac  movbz r12,RL1
0b47ae  shl r12,#0x1
0b47b0  add r12,#0x8d4a
0b47b4  mov r12,[r12]
0b47b6  switchD: jmpi cc_UC,[r12]
0b47b8  caseD_0: movb RL1,0xc7dd
0b47bc  jmpr cc_EQ,0x0b47d4
0b47be  cmpb RL1,#0x20
0b47c2  jmpr cc_EQ,0x0b47dc
0b47c4  cmpb RL1,#0x10
0b47c8  jmpr cc_EQ,0x0b47dc
0b47ca  cmpb RL1,#0x2
0b47cc  jmpr cc_EQ,0x0b47ea
0b47ce  cmpb RL1,#0x1
0b47d0  jmpr cc_EQ,0x0b47f8
0b47d2  jmpr cc_UC,0x0b4806
0b47d4  LAB_0b47d4: movb 0xc7dc,0xff1c
0b47d8  jmpa cc_UC,0x0b4be6
0b47dc  LAB_0b47dc: movb 0xc7e1,0xff1c
0b47e0  movb RL1,#0x5
0b47e2  movb 0xc7e0,RL1
0b47e6  jmpa cc_UC,0x0b4be6
0b47ea  LAB_0b47ea: movb 0xc7e1,0xff1c
0b47ee  movb RL1,#0x3
0b47f0  movb 0xc7e0,RL1
0b47f4  jmpa cc_UC,0x0b4be6
0b47f8  LAB_0b47f8: movb 0xc7e1,0xff1c
0b47fc  movb RL1,#0x1
0b47fe  movb 0xc7e0,RL1
0b4802  jmpa cc_UC,0x0b4be6
0b4806  LAB_0b4806: movb RL1,#0x2
0b4808  movb 0xc7dc,RL1
0b480c  jmpa cc_UC,0x0b4be6
0b4810  caseD_5: subb 0xc7e1,0xff1e
0b4814  movb RL1,0xc7dd
0b4818  cmpb RL1,#0x20
0b481c  jmpr cc_NE,0x0b4838
0b481e  movb RL2,0xc7e1
0b4822  cmpb RL2,0x33f
0b4826  jmpa cc_ULE,0x0b4be6
0b482a  movb 0xc7e0,0xff1c
0b482e  movb RL3,#0x1
0b4830  movb 0xc7dc,RL3
0b4834  bset 0xfd3c.0x6
0b4836  jmpr cc_UC,0x0b485a
0b4838  LAB_0b4838: movb RL1,0xc7dd
0b483c  cmpb RL1,#0x10
0b4840  jmpa cc_NE,0x0b4be2
0b4844  movb RL2,0xc7e1
0b4848  cmpb RL2,0x33f
0b484c  jmpa cc_ULE,0x0b4be6
0b4850  movb 0xc7e0,0xff1c
0b4854  movb RL3,#0x1
0b4856  movb 0xc7dc,RL3
0b485a  LAB_0b485a: movb RL1,#0x3
0b485c  andb 0xc7c2,RL1
0b4860  mov r8,0x530
0b4864  jnb r8.0xf,0x0b4872
0b4868  movb RL2,#0x8
0b486a  orb 0xc7c2,RL2
0b486e  jmpa cc_UC,0x0b4be6
0b4872  LAB_0b4872: movb RL1,#0x4
0b4874  orb 0xc7c2,RL1
0b4878  jmpa cc_UC,0x0b4be6
0b487c  caseD_3: subb 0xc7e1,0xff1e
0b4880  movb RL1,0xc7dd
0b4884  cmpb RL1,#0x2
0b4886  jmpr cc_NE,0x0b489e
0b4888  movb RL2,0xc7e1
0b488c  cmpb RL2,0x316
0b4890  jmpa cc_ULE,0x0b4be6
0b4894  movb RL3,#0x4
0b4896  movb 0xc7e0,RL3
0b489a  jmpa cc_UC,0x0b4be6
0b489e  LAB_0b489e: movb RL1,0xc7e1
0b48a2  cmpb RL1,0x33f
0b48a6  jmpa cc_ULE,0x0b4be2
0b48aa  jnb 0xfd3c.0xe,0x0b4928
0b48ae  movb RL2,0xc7d8
0b48b2  cmpb RL2,#0x6
0b48b4  jmpa cc_EQ,0x0b4be2
0b48b8  mov r8,0xd1ac
0b48bc  cmp r8,0x88c
0b48c0  jmpa cc_ULE,0x0b4be2
0b48c4  cmp r8,0x88a
0b48c8  jmpa cc_NC,0x0b4be2
0b48cc  movb RL3,0xcb7f
0b48d0  cmpb RL3,#0x1
0b48d2  jmpa cc_NE,0x0b4be2
0b48d6  mov r12,0x530
0b48da  jb r12.0x1,0x0b48fa
0b48de  cmpb RL2,#0x1
0b48e0  jmpa cc_NE,0x0b4b30
0b48e4  mov r12,r8
0b48e6  mov r13,0xd19c
0b48ea  calls 0x0a4ea8
0b48ee  cmp r4,0x89c
0b48f2  jmpa cc_UGT,0x0b4be2
0b48f6  jmpa cc_UC,0x0b4b30
0b48fa  LAB_0b48fa: movb RL1,0xc7d8
0b48fe  cmpb RL1,#0x1
0b4900  jmpa cc_NE,0x0b4acc
0b4904  mov r12,0xd1ac
0b4908  mov r13,0xd19c
0b490c  calls 0x0a4ea8
0b4910  cmp r4,0x89c
0b4914  jmpa cc_ULE,0x0b4acc
0b4918  mov r8,0x530
0b491c  jnb r8.0x6,0x0b4924
0b4920  jmpa cc_UC,0x0b4be2
0b4924  LAB_0b4924: jmpa cc_UC,0x0b4af2
0b4928  LAB_0b4928: jb r8.0xf,0x0b4930
0b492c  jmpa cc_UC,0x0b4be2
0b4930  LAB_0b4930: movb RL1,0xc7e1
0b4934  cmpb RL1,0x2e7
0b4938  jmpa cc_C,0x0b4be2
0b493c  mov r8,0xd19c
0b4940  jmpr cc_NE,0x0b4952
0b4942  mov r12,0x530
0b4946  jnb r12.0x6,0x0b494e
0b494a  jmpa cc_UC,0x0b4be2
0b494e  LAB_0b494e: jmpa cc_UC,0x0b4b4e
0b4952  LAB_0b4952: mov r12,0xd1ac
0b4956  mov r13,0xd19c
0b495a  calls 0x0a4eb2
0b495e  cmp r4,0x896
0b4962  jmpa cc_UGT,0x0b4be2
0b4966  mov r12,0xd19c
0b496a  mov r13,0xd1ac
0b496e  calls 0x0a4eb2
0b4972  cmp r4,0x89e
0b4976  jmpa cc_UGT,0x0b4be2
0b497a  movb RL1,#0x5
0b497c  movb 0xc7dc,RL1
0b4980  jmpa cc_UC,0x0b4be2
0b4984  caseD_4: movb RL1,0xc7dd
0b4988  cmpb RL1,#0x2
0b498a  jmpr cc_NE,0x0b49e6
0b498c  jb 0xfd3c.0xe,0x0b4994
0b4990  jmpa cc_UC,0x0b4be6
0b4994  LAB_0b4994: mov r8,0xd1ac
0b4998  cmp r8,0x88c
0b499c  jmpa cc_ULE,0x0b4be6
0b49a0  cmp r8,0x88a
0b49a4  jmpa cc_NC,0x0b4be6
0b49a8  movb RL2,0xcb7f
0b49ac  cmpb RL2,#0x1
0b49ae  jmpa cc_NE,0x0b4be6
0b49b2  mov r12,0x530
0b49b6  jnb r12.0x6,0x0b49d6
0b49ba  movb RL3,0xc7d8
0b49be  cmpb RL3,#0x1
0b49c0  jmpa cc_NE,0x0b4be6
0b49c4  mov r12,r8
0b49c6  mov r13,0xd19c
0b49ca  calls 0x0a4ea8
0b49ce  cmp r4,0x89c
0b49d2  jmpa cc_UGT,0x0b4be6
0b49d6  LAB_0b49d6: mov r8,0x530
0b49da  jnb r8.0x1,0x0b49e2
0b49de  jmpa cc_UC,0x0b4baa
0b49e2  LAB_0b49e2: jmpa cc_UC,0x0b4bb2
0b49e6  LAB_0b49e6: movb 0xc7e0,0xff1c
0b49ea  jnb 0xfd3c.0xe,0x0b49f2
0b49ee  jmpa cc_UC,0x0b4be6
0b49f2  LAB_0b49f2: jb r8.0xf,0x0b49fa
0b49f6  jmpa cc_UC,0x0b4be6
0b49fa  LAB_0b49fa: mov r8,0xd19c
0b49fe  jmpr cc_NE,0x0b4a10
0b4a00  mov r12,0x530
0b4a04  jnb r12.0x6,0x0b4a0c
0b4a08  jmpa cc_UC,0x0b4be6
0b4a0c  LAB_0b4a0c: jmpa cc_UC,0x0b4bd4
0b4a10  LAB_0b4a10: mov r12,0xd1ac
0b4a14  mov r13,0xd19c
0b4a18  calls 0x0a4eb2
0b4a1c  cmp r4,0x896
0b4a20  jmpa cc_UGT,0x0b4be6
0b4a24  mov r12,0xd19c
0b4a28  mov r13,0xd1ac
0b4a2c  calls 0x0a4eb2
0b4a30  cmp r4,0x89e
0b4a34  jmpa cc_UGT,0x0b4be6
0b4a38  movb RL1,#0x5
0b4a3a  movb 0xc7dc,RL1
0b4a3e  jmpa cc_UC,0x0b4be6
0b4a42  caseD_1: subb 0xc7e1,0xff1e
0b4a46  movb RL1,0xc7dd
0b4a4a  cmpb RL1,#0x1
0b4a4c  jmpr cc_NE,0x0b4a64
0b4a4e  movb RL2,0xc7e1
0b4a52  cmpb RL2,0x316
0b4a56  jmpa cc_ULE,0x0b4be6
0b4a5a  movb RL3,#0x2
0b4a5c  movb 0xc7e0,RL3
0b4a60  jmpa cc_UC,0x0b4be6
0b4a64  LAB_0b4a64: movb RL1,0xc7e1
0b4a68  cmpb RL1,0x33f
0b4a6c  jmpa cc_ULE,0x0b4be2
0b4a70  jnb 0xfd3c.0xe,0x0b4b3e
0b4a74  mov r12,0x530
0b4a78  jb r12.0x1,0x0b4ada
0b4a7c  movb RL2,0xc7d8
0b4a80  cmpb RL2,#0x6
0b4a82  jmpr cc_NE,0x0b4a8e
0b4a84  jnb r12.0x6,0x0b4a8c
0b4a88  jmpa cc_UC,0x0b4be2
0b4a8c  LAB_0b4a8c: jmpr cc_UC,0x0b4aea
0b4a8e  LAB_0b4a8e: mov r12,0x530
0b4a92  jb r12.0x6,0x0b4ab0
0b4a96  movb RL1,0xc7d8
0b4a9a  cmpb RL1,#0x1
0b4a9c  jmpr cc_NE,0x0b4ab0
0b4a9e  mov r12,0xd1ac
0b4aa2  mov r13,0xd19c
0b4aa6  calls 0x0a4ea8
0b4aaa  cmp r4,0x89c
0b4aae  jmpr cc_UGT,0x0b4aea
0b4ab0  LAB_0b4ab0: movb RL1,0xcb7f
0b4ab4  cmpb RL1,#0x2
0b4ab6  jmpr cc_EQ,0x0b4aea
0b4ab8  mov r8,0xd1ac
0b4abc  cmp r8,0x88c
0b4ac0  jmpa cc_ULE,0x0b4be2
0b4ac4  cmp r8,0x88a
0b4ac8  jmpa cc_NC,0x0b4be2
0b4acc  LAB_0b4acc: movb RL1,#0x3
0b4ace  movb 0xc7dc,RL1
0b4ad2  subb 0xc7de,0xff1e
0b4ad6  jmpa cc_UC,0x0b4be2
0b4ada  LAB_0b4ada: movb RL1,0xc7d8
0b4ade  cmpb RL1,#0x6
0b4ae0  jmpr cc_EQ,0x0b4aea
0b4ae2  movb RL2,0xcb7f
0b4ae6  cmpb RL2,#0x2
0b4ae8  jmpr cc_NE,0x0b4b00
0b4aea  LAB_0b4aea: jb r8.0xf,0x0b4af2
0b4aee  jmpa cc_UC,0x0b4be2
0b4af2  LAB_0b4af2: movb RL1,#0x7
0b4af4  movb 0xc7dc,RL1
0b4af8  movb 0xc7de,0xff1c
0b4afc  jmpa cc_UC,0x0b4be2
0b4b00  LAB_0b4b00: movb RL1,0xc7d8
0b4b04  cmpb RL1,#0x1
0b4b06  jmpr cc_NE,0x0b4b1c
0b4b08  mov r12,0xd19c
0b4b0c  mov r13,0xd1ac
0b4b10  calls 0x0a4ea8
0b4b14  cmp r4,0x89c
0b4b18  jmpa cc_UGT,0x0b4be2
0b4b1c  LAB_0b4b1c: mov r8,0xd1ac
0b4b20  cmp r8,0x88c
0b4b24  jmpa cc_ULE,0x0b4be2
0b4b28  cmp r8,0x88a
0b4b2c  jmpa cc_NC,0x0b4be2
0b4b30  LAB_0b4b30: movb RL1,#0x4
0b4b32  movb 0xc7dc,RL1
0b4b36  addb 0xc7de,0xff1e
0b4b3a  jmpa cc_UC,0x0b4be2
0b4b3e  LAB_0b4b3e: jnb r8.0xf,0x0b4be2
0b4b42  movb RL1,0xc7e1
0b4b46  cmpb RL1,0x2e7
0b4b4a  jmpa cc_C,0x0b4be2
0b4b4e  LAB_0b4b4e: movb RL1,#0x7
0b4b50  movb 0xc7dc,RL1
0b4b54  jmpa cc_UC,0x0b4be2
0b4b58  caseD_2: movb RL1,0xc7dd
0b4b5c  cmpb RL1,#0x1
0b4b5e  jmpr cc_NE,0x0b4bba
0b4b60  jnb 0xfd3c.0xe,0x0b4be6
0b4b64  mov r8,0xd1ac
0b4b68  cmp r8,0x88c
0b4b6c  jmpa cc_ULE,0x0b4be6
0b4b70  cmp r8,0x88a
0b4b74  jmpa cc_NC,0x0b4be6
0b4b78  movb RL2,0xcb7f
0b4b7c  cmpb RL2,#0x1
0b4b7e  jmpa cc_NE,0x0b4be6
0b4b82  mov r12,0x530
0b4b86  jnb r12.0x6,0x0b4ba2
0b4b8a  movb RL3,0xc7d8
0b4b8e  cmpb RL3,#0x1
0b4b90  jmpr cc_NE,0x0b4be6
0b4b92  mov r12,r8
0b4b94  mov r13,0xd19c
0b4b98  calls 0x0a4ea8
0b4b9c  cmp r4,0x89c
0b4ba0  jmpr cc_UGT,0x0b4be6
0b4ba2  LAB_0b4ba2: mov r8,0x530
0b4ba6  jb r8.0x1,0x0b4bb2
0b4baa  LAB_0b4baa: movb RL1,#0x6
0b4bac  movb 0xc7dc,RL1
0b4bb0  jmpr cc_UC,0x0b4be6
0b4bb2  LAB_0b4bb2: movb RL1,#0x8
0b4bb4  movb 0xc7dc,RL1
0b4bb8  jmpr cc_UC,0x0b4be6
0b4bba  LAB_0b4bba: movb 0xc7e0,0xff1c
0b4bbe  jnb 0xfd3c.0xe,0x0b4bca
0b4bc2  movb RL1,0xcb7f
0b4bc6  cmpb RL1,#0x2
0b4bc8  jmpr cc_NE,0x0b4be6
0b4bca  LAB_0b4bca: jnb r8.0xf,0x0b4be6
0b4bce  movb RL1,0xc7dc
0b4bd2  jmpr cc_NE,0x0b4be6
0b4bd4  LAB_0b4bd4: movb RL1,#0x7
0b4bd6  movb 0xc7dc,RL1
0b4bda  jmpr cc_UC,0x0b4be6
0b4bdc  LAB_0b4bdc: movb RL1,#0x1
0b4bde  movb 0xc7dc,RL1
0b4be2  LAB_0b4be2: movb 0xc7e0,0xff1c
0b4be6  LAB_0b4be6: mov r8,[r0+]
0b4be8  rets
*/
