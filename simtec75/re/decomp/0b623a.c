// cool_fan_ctrl @ 0b623a  (918 bytes)

/* task 0x51 (100 ms): fan stage request 0xC808 from coolant (maps 0x90E2C/E3C), A/C pressure 0xC74D
   (0x90E34/E44), thermostat error (0x90E58/E64), afterrun 0xD1D6; device control bit 10 */

void cool_fan_ctrl(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined4 uVar5;
  
  if (v_fan_ectdiff_h < v_ect_diff) {
    cVar1 = lib_sub_s8_u8_sat_s8((short)v_ect_diff,c_fan_ectdiff_hyst);
    if (cVar1 < v_fan_ectdiff_h) {
      cVar1 = v_fan_ectdiff_h;
    }
  }
  else {
    v_fan_ectdiff_h = v_ect_diff;
    cVar1 = v_fan_ectdiff_h;
  }
  v_fan_ectdiff_h = cVar1;
  if (v_fan_thsterr_h < v_thst_err) {
    cVar1 = lib_sub_s8_u8_sat_s8((short)v_thst_err,c_fan_thsterr_hyst);
    if (cVar1 < v_fan_thsterr_h) {
      cVar1 = v_fan_thsterr_h;
    }
  }
  else {
    v_fan_thsterr_h = v_thst_err;
    cVar1 = v_fan_thsterr_h;
  }
  v_fan_thsterr_h = cVar1;
  if (((DAT_00fd76 & 0x100) == 0) && ((DAT_00fd76 & 1) == 0)) {
    v_fan_stage_req = 0;
    v_fan_afterrun = 0;
    v_fan_afterrun_min = 0;
    DAT_00fd46 = DAT_00fd46 & 0xfffb;
    return;
  }
  if ((DAT_00fd76 & 1) != 0) {
    if ((v_pwr_flags & 0x800) == 0) {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xefff;
      if ((c_fan_hot_soak_ect < v_ect) || ((DAT_00fd46 & 4) != 0)) {
        v_obd_mon_inhibit = v_obd_mon_inhibit | 0x2000;
      }
      else {
        bVar4 = lib_sub_sat_u8(c_fan_hot_soak_ect,c_fan_hot_ect_hyst);
        if ((v_ect < bVar4) && ((DAT_00fd46 & 4) == 0)) {
          v_obd_mon_inhibit = v_obd_mon_inhibit & 0xdfff;
        }
      }
    }
    else {
      v_obd_mon_inhibit = v_obd_mon_inhibit & 0xdfff;
      if (c_thst_overheat_open_ect < v_ect) {
        v_obd_mon_inhibit = v_obd_mon_inhibit | 0x1000;
      }
      else {
        bVar4 = lib_sub_sat_u8(c_thst_overheat_open_ect,c_fan_hot_ect_hyst);
        if (v_ect < bVar4) {
          v_obd_mon_inhibit = v_obd_mon_inhibit & 0xefff;
        }
      }
    }
  }
  if ((DAT_00fd76 & 1) == 0) {
LAB_0b634e:
    v_fan_req_thst = 0;
  }
  else if (c_fan_thst_req_ect < v_ect) {
    uVar2 = lib_step2d_u8_x8y8(0x8e58,v_fan_ectdiff_h + -0x80,v_thst_target);
    uVar3 = lib_step2d_u8_x8y8(0x8e64,v_fan_thsterr_h + -0x80,v_thst_target);
    v_fan_req_thst = lib_min_u16(uVar3,uVar2);
  }
  else {
    bVar4 = lib_sub_sat_u8(c_fan_thst_req_ect,c_fan_thst_req_ect_hyst);
    if (v_ect < bVar4) goto LAB_0b634e;
  }
  v_fan_req_ect = lib_step1d_u8_x16(0x8e2c,v_ect_q2);
  if (v_fan_req_ect < v_fan_req_ect_old) {
    v_fan_req_ect = lib_step1d_u8_x16(0x8e3c,v_ect_q2);
  }
  v_fan_req_ect_old = v_fan_req_ect;
  if ((c_fan_ac_press_force < v_ac_pressure) || (v_ac_state == '\x01')) {
    v_fan_req_ac = lib_step1d_u8_x8(0x8e34,v_ac_pressure);
    if (v_fan_req_ac < v_fan_req_ac_old) {
      v_fan_req_ac = lib_step1d_u8_x8(0x8e44,v_ac_pressure);
    }
  }
  else {
    v_fan_req_ac = 0;
  }
  v_fan_req_ac_old = v_fan_req_ac;
  v_fan_stage_req = v_fan_req_ect;
  if (v_fan_req_ect < v_fan_req_ac) {
    v_fan_stage_req = v_fan_req_ac;
  }
  if (v_fan_stage_req < v_fan_req_thst) {
    v_fan_stage_req = v_fan_req_thst;
  }
  if (v_fan_stage_max < v_fan_stage_req) {
    v_fan_stage_req = v_fan_stage_max;
  }
  if ((((v_pwr_flags & 0x800) == 0) || ((v_eng_flags & 1) != 0)) || ((v_eng_flags & 2) != 0)) {
    if ((c_fan_afterrun_on_ect < v_ect) && (v_fan_afterrun_min != 0)) {
      DAT_00fd46 = DAT_00fd46 | 4;
    }
    if ((v_ect < c_fan_afterrun_off_ect) || (v_fan_afterrun_min == 0)) {
      DAT_00fd46 = DAT_00fd46 & 0xfffb;
      v_fan_afterrun_min = 0;
    }
    else if (v_fan_afterrun_min != 0) {
      v_fan_afterrun_min = v_fan_afterrun_min + -1;
    }
    if ((v_ect < c_fan_afterrun_ect_stop) && (v_oil_temp < c_fan_afterrun_oil_stop)) {
      v_fan_afterrun = 0;
    }
    else if (v_fan_afterrun != 0) {
      v_fan_afterrun = v_fan_afterrun + -1;
    }
    if (((v_flt_present_bits & 0x80) == 0) &&
       (((DAT_00fda0 & 0x10) == 0 || ((DAT_00fda4 & 1) == 0)))) {
      if ((v_fan_afterrun == 0) || ((DAT_00fd46 & 4) == 0)) {
        if (v_fan_afterrun == 0) {
          if ((DAT_00fd46 & 4) == 0) {
            v_fan_stage_req = 0;
            goto LAB_0b64f8;
          }
          v_fan_stage_req = v_fan_stage_max + 1;
        }
        else {
          v_fan_stage_req = v_fan_stage_max + 2;
        }
      }
      else {
        v_fan_stage_req = v_fan_stage_max + 3;
      }
      if ((&DAT_00e681)[(uint3)v_fan_stage_req * 2] == '\0') goto LAB_0b64f8;
    }
    v_fan_stage_req = 1;
  }
  else {
    if (((v_flt_present_bits & 0x80) != 0) ||
       (((DAT_00fda0 & 0x10) != 0 && ((DAT_00fda4 & 1) != 0)))) {
      v_fan_stage_req = v_fan_stage_max;
    }
    v_fan_afterrun = lib_step2d_u16_x8y8(0x8e4c,v_ect,v_oil_temp);
    v_fan_afterrun_min = c_fan_afterrun_max_time;
    DAT_00fd46 = DAT_00fd46 & 0xfffb;
  }
LAB_0b64f8:
  uVar5 = lib_bitset_u32(0,0,10);
  DAT_00d0f8 = (ushort)((uint)uVar5 >> 0x10);
  DAT_00d0f6 = (ushort)uVar5;
  if ((DAT_00d0f6 & DAT_00d352) != 0 || (DAT_00d0f8 & DAT_00d354) != 0) {
    if ((bRam09189f & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      uVar5 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
    }
    else {
      v_fan_stage_req = DAT_00c8fd;
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar5 >> 0x10);
  DAT_00d0f6 = (ushort)uVar5;
  cool_fan_fault_mask();
  if ((&DAT_00e681)[(uint3)v_fan_stage_req * 2] == '\0') {
    DAT_00fd46 = DAT_00fd46 | 2;
  }
  else {
    DAT_00fd46 = DAT_00fd46 & 0xfffd;
    if (v_fan_stage_req <= v_fan_stage_max) {
      bVar4 = v_fan_stage_req;
      if (v_fan_stage_req < v_fan_stage_max) {
        do {
          if (v_fan_stage_max < bVar4) break;
          if ((&DAT_00e681)[(uint3)bVar4 * 2] == '\0') {
            DAT_00fd46 = DAT_00fd46 | 2;
            v_fan_stage_req = bVar4;
          }
          else {
            bVar4 = bVar4 + 1;
          }
        } while ((DAT_00fd46 & 2) == 0);
      }
      else {
        do {
          if (bVar4 == 0) break;
          if ((&DAT_00e681)[(uint3)bVar4 * 2] == '\0') {
            DAT_00fd46 = DAT_00fd46 | 2;
            v_fan_stage_req = bVar4;
          }
          else {
            bVar4 = bVar4 - 1;
          }
        } while ((DAT_00fd46 & 2) == 0);
      }
    }
  }
  cool_fan_output();
  if (DAT_00c80f == '\0') {
    v_obd_mon_inhibit = v_obd_mon_inhibit | 0x4000;
  }
  else {
    DAT_00c80f = DAT_00c80f + -1;
    v_obd_mon_inhibit = v_obd_mon_inhibit & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0b623a  mov [-r0],r6
0b623c  movb RL1,0xcb5f
0b6240  cmpb RL1,0xc810
0b6244  jmpr cc_SGT,0x0b624c
0b6246  movb 0xc810,RL1
0b624a  jmpr cc_UC,0x0b6264
0b624c  LAB_0b624c: movbs r12,0xcb5f
0b6250  movbz r13,0x369
0b6254  calls 0x0a4dec
0b6258  movb RL6,RL4
0b625a  cmpb RL6,0xc810
0b625e  jmpr cc_SLT,0x0b6264
0b6260  movb 0xc810,RL6
0b6264  LAB_0b6264: movb RL6,0xc7f9
0b6268  cmpb RL6,0xc811
0b626c  jmpr cc_SGT,0x0b6274
0b626e  movb 0xc811,RL6
0b6272  jmpr cc_UC,0x0b628c
0b6274  LAB_0b6274: movbs r12,0xc7f9
0b6278  movbz r13,0x367
0b627c  calls 0x0a4dec
0b6280  movb RL6,RL4
0b6282  cmpb RL6,0xc811
0b6286  jmpr cc_SLT,0x0b628c
0b6288  movb 0xc811,RL6
0b628c  LAB_0b628c: jb 0xfd76.0x8,0x0b6298
0b6290  jb 0xfd76.0x0,0x0b6298
0b6294  jmpa cc_UC,0x0b65be
0b6298  LAB_0b6298: jnb 0xfd76.0x0,0x0b62f2
0b629c  jb 0xfd8a.0xb,0x0b62ce
0b62a0  bclr 0xfd44.0xc
0b62a2  movb RL6,0xcb55
0b62a6  cmpb RL6,0x38a
0b62aa  jmpr cc_UGT,0x0b62b0
0b62ac  jnb 0xfd46.0x2,0x0b62b4
0b62b0  LAB_0b62b0: bset 0xfd44.0xd
0b62b2  jmpr cc_UC,0x0b62f2
0b62b4  LAB_0b62b4: movbz r12,0x38a
0b62b8  movbz r13,0x36c
0b62bc  calls 0x0a4e94
0b62c0  cmpb RL4,0xcb55
0b62c4  jmpr cc_ULE,0x0b62f2
0b62c6  jb 0xfd46.0x2,0x0b62f2
0b62ca  bclr 0xfd44.0xd
0b62cc  jmpr cc_UC,0x0b62f2
0b62ce  LAB_0b62ce: bclr 0xfd44.0xd
0b62d0  movb RL6,0xcb55
0b62d4  cmpb RL6,0x36b
0b62d8  jmpr cc_ULE,0x0b62de
0b62da  bset 0xfd44.0xc
0b62dc  jmpr cc_UC,0x0b62f2
0b62de  LAB_0b62de: movbz r12,0x36b
0b62e2  movbz r13,0x36c
0b62e6  calls 0x0a4e94
0b62ea  cmpb RL4,0xcb55
0b62ee  jmpr cc_ULE,0x0b62f2
0b62f0  bclr 0xfd44.0xc
0b62f2  LAB_0b62f2: jnb 0xfd76.0x0,0x0b634e
0b62f6  movb RL6,0xcb55
0b62fa  cmpb RL6,0x37d
0b62fe  jmpr cc_ULE,0x0b633c
0b6300  mov r12,#0x8e58
0b6304  movb RL1,0xc810
0b6308  addb RL1,#0x80
0b630c  movbz r13,RL1
0b630e  movbz r14,0xc7fa
0b6312  calls 0x0a4084
0b6316  movbz r6,RL4
0b6318  mov r12,#0x8e64
0b631c  movb RL1,0xc811
0b6320  addb RL1,#0x80
0b6324  movbz r13,RL1
0b6326  movbz r14,0xc7fa
0b632a  calls 0x0a4084
0b632e  movbz r12,RL4
0b6330  mov r13,r6
0b6332  calls 0x0a4824
0b6336  movb 0xc80b,RL4
0b633a  jmpr cc_UC,0x0b6352
0b633c  LAB_0b633c: movbz r12,0x37d
0b6340  movbz r13,0x37e
0b6344  calls 0x0a4e94
0b6348  cmpb RL4,0xcb55
0b634c  jmpr cc_ULE,0x0b6352
0b634e  LAB_0b634e: movb 0xc80b,0xff1c
0b6352  LAB_0b6352: mov r12,#0x8e2c
0b6356  mov r13,0xe46e
0b635a  calls 0x0a4014
0b635e  movb 0xc80a,RL4
0b6362  movb RL6,0xc80d
0b6366  cmpb RL6,0xc80a
0b636a  jmpr cc_ULE,0x0b637c
0b636c  mov r12,#0x8e3c
0b6370  mov r13,0xe46e
0b6374  calls 0x0a4014
0b6378  movb 0xc80a,RL4
0b637c  LAB_0b637c: movb RL6,0xc80a
0b6380  movb 0xc80d,RL6
0b6384  movb RL1,0xc74d
0b6388  cmpb RL1,0xe0
0b638c  jmpr cc_UGT,0x0b63a0
0b638e  movb RL2,0xc741
0b6392  cmpb RL2,#0x1
0b6394  jmpr cc_EQ,0x0b63a0
0b6396  movb 0xc80e,0xff1c
0b639a  movb 0xc809,0xff1c
0b639e  jmpr cc_UC,0x0b63ca
0b63a0  LAB_0b63a0: mov r12,#0x8e34
0b63a4  movbz r13,0xc74d
0b63a8  calls 0x0a3fdc
0b63ac  movb 0xc809,RL4
0b63b0  movb RL6,0xc80e
0b63b4  cmpb RL6,0xc809
0b63b8  jmpr cc_ULE,0x0b63ca
0b63ba  mov r12,#0x8e44
0b63be  movbz r13,0xc74d
0b63c2  calls 0x0a3fdc
0b63c6  movb 0xc809,RL4
0b63ca  LAB_0b63ca: movb RL6,0xc809
0b63ce  movb 0xc80e,RL6
0b63d2  movb RL1,0xc80a
0b63d6  movb 0xc808,RL1
0b63da  cmpb RL6,0xc808
0b63de  jmpr cc_ULE,0x0b63e4
0b63e0  movb 0xc808,RL6
0b63e4  LAB_0b63e4: movb RL6,0xc80b
0b63e8  cmpb RL6,0xc808
0b63ec  jmpr cc_ULE,0x0b63f2
0b63ee  movb 0xc808,RL6
0b63f2  LAB_0b63f2: movb RL6,0xc808
0b63f6  cmpb RL6,0xcbc1
0b63fa  jmpr cc_ULE,0x0b6404
0b63fc  movb RL1,0xcbc1
0b6400  movb 0xc808,RL1
0b6404  LAB_0b6404: jnb 0xfd8a.0xb,0x0b6446
0b6408  jb 0xfdbe.0x0,0x0b6446
0b640c  jb 0xfdbe.0x1,0x0b6446
0b6410  jb 0xfd9e.0x7,0x0b641c
0b6414  jnb 0xfda0.0x4,0x0b6424
0b6418  jnb 0xfda4.0x0,0x0b6424
0b641c  LAB_0b641c: movb RL6,0xcbc1
0b6420  movb 0xc808,RL6
0b6424  LAB_0b6424: mov r12,#0x8e4c
0b6428  movbz r13,0xcb55
0b642c  movbz r14,0xcb19
0b6430  calls 0x0a415c
0b6434  mov 0xd1d6,r4
0b6438  mov r6,0x6fe
0b643c  mov 0xd1d8,r6
0b6440  bclr 0xfd46.0x2
0b6442  jmpa cc_UC,0x0b64f8
0b6446  LAB_0b6446: movb RL6,0xcb55
0b644a  cmpb RL6,0x362
0b644e  jmpr cc_ULE,0x0b6458
0b6450  mov r12,0xd1d8
0b6454  jmpr cc_EQ,0x0b6458
0b6456  bset 0xfd46.0x2
0b6458  LAB_0b6458: movb RL6,0xcb55
0b645c  cmpb RL6,0x361
0b6460  jmpr cc_C,0x0b6468
0b6462  mov r12,0xd1d8
0b6466  jmpr cc_NE,0x0b6470
0b6468  LAB_0b6468: bclr 0xfd46.0x2
0b646a  mov 0xd1d8,0xff1c
0b646e  jmpr cc_UC,0x0b647a
0b6470  LAB_0b6470: mov r6,0xd1d8
0b6474  jmpr cc_EQ,0x0b647a
0b6476  add 0xd1d8,0xff1e
0b647a  LAB_0b647a: movb RL6,0xcb55
0b647e  cmpb RL6,0x38b
0b6482  jmpr cc_NC,0x0b6494
0b6484  movb RL1,0xcb19
0b6488  cmpb RL1,0x3d1
0b648c  jmpr cc_NC,0x0b6494
0b648e  mov 0xd1d6,0xff1c
0b6492  jmpr cc_UC,0x0b649e
0b6494  LAB_0b6494: mov r6,0xd1d6
0b6498  jmpr cc_EQ,0x0b649e
0b649a  add 0xd1d6,0xff1e
0b649e  LAB_0b649e: jb 0xfd9e.0x7,0x0b64ec
0b64a2  jnb 0xfda0.0x4,0x0b64aa
0b64a6  jb 0xfda4.0x0,0x0b64ec
0b64aa  LAB_0b64aa: mov r6,0xd1d6
0b64ae  jmpr cc_EQ,0x0b64c0
0b64b0  jnb 0xfd46.0x2,0x0b64c0
0b64b4  movb RL1,0xcbc1
0b64b8  addb RL1,#0x3
0b64ba  movb 0xc808,RL1
0b64be  jmpr cc_UC,0x0b64e0
0b64c0  LAB_0b64c0: mov r6,0xd1d6
0b64c4  jmpr cc_EQ,0x0b64d2
0b64c6  movb RL1,0xcbc1
0b64ca  addb RL1,#0x2
0b64cc  movb 0xc808,RL1
0b64d0  jmpr cc_UC,0x0b64e0
0b64d2  LAB_0b64d2: jnb 0xfd46.0x2,0x0b64f4
0b64d6  movb RL6,0xcbc1
0b64da  addb RL6,#0x1
0b64dc  movb 0xc808,RL6
0b64e0  LAB_0b64e0: movbz r6,0xc808
0b64e4  shl r6,#0x1
0b64e6  movb RL1,[r6+#0xe681]
0b64ea  jmpr cc_EQ,0x0b64f8
0b64ec  LAB_0b64ec: movb RL6,#0x1
0b64ee  movb 0xc808,RL6
0b64f2  jmpr cc_UC,0x0b64f8
0b64f4  LAB_0b64f4: movb 0xc808,0xff1c
0b64f8  LAB_0b64f8: mov r12,#0x0
0b64fa  mov r13,#0x0
0b64fc  mov r14,#0xa
0b64fe  calls 0x0ae07a
0b6502  mov 0xd0f6,r4
0b6506  mov 0xd0f8,r5
0b650a  and r4,0xd352
0b650e  and r5,0xd354
0b6512  or r4,r5
0b6514  jmpr cc_EQ,0x0b6538
0b6516  movbz r6,0x989f
0b651a  and r6,0xfdbe
0b651e  jmpr cc_EQ,0x0b652a
0b6520  movb RL6,0xc8fd
0b6524  movb 0xc808,RL6
0b6528  jmpr cc_UC,0x0b6538
0b652a  LAB_0b652a: movb RL6,#0x3
0b652c  movb 0xd0cd,RL6
0b6530  movb 0xd0ce,0xff1c
0b6534  calls 0x0ae094
0b6538  LAB_0b6538: calls 0x0b65d8
0b653c  movbz r6,0xc808
0b6540  shl r6,#0x1
0b6542  movb RL1,[r6+#0xe681]
0b6546  jmpr cc_EQ,0x0b65a6
0b6548  movb RL1,0xc808
0b654c  bclr 0xfd46.0x1
0b654e  movb RL6,0xc808
0b6552  cmpb RL6,0xcbc1
0b6556  jmpr cc_UGT,0x0b65a8
0b6558  cmpb RL6,0xcbc1
0b655c  jmpr cc_NC,0x0b6584
0b655e  cmpb RL1,0xcbc1
0b6562  jmpr cc_UGT,0x0b65a8
0b6564  LAB_0b6564: movbz r6,RL1
0b6566  shl r6,#0x1
0b6568  movb RL2,[r6+#0xe681]
0b656c  jmpr cc_EQ,0x0b6572
0b656e  addb RL1,#0x1
0b6570  jmpr cc_UC,0x0b6578
0b6572  LAB_0b6572: bset 0xfd46.0x1
0b6574  movb 0xc808,RL1
0b6578  LAB_0b6578: jb 0xfd46.0x1,0x0b65a8
0b657c  cmpb RL1,0xcbc1
0b6580  jmpr cc_ULE,0x0b6564
0b6582  jmpr cc_UC,0x0b65a8
0b6584  LAB_0b6584: cmpb RL1,#0x0
0b6586  jmpr cc_EQ,0x0b65a8
0b6588  LAB_0b6588: movbz r6,RL1
0b658a  shl r6,#0x1
0b658c  movb RL2,[r6+#0xe681]
0b6590  jmpr cc_EQ,0x0b6596
0b6592  subb RL1,#0x1
0b6594  jmpr cc_UC,0x0b659c
0b6596  LAB_0b6596: bset 0xfd46.0x1
0b6598  movb 0xc808,RL1
0b659c  LAB_0b659c: jb 0xfd46.0x1,0x0b65a8
0b65a0  cmpb RL1,#0x0
0b65a2  jmpr cc_NE,0x0b6588
0b65a4  jmpr cc_UC,0x0b65a8
0b65a6  LAB_0b65a6: bset 0xfd46.0x1
0b65a8  LAB_0b65a8: calls 0x0b663c
0b65ac  movb RL6,0xc80f
0b65b0  jmpr cc_EQ,0x0b65ba
0b65b2  addb 0xc80f,0xff1e
0b65b6  bclr 0xfd44.0xe
0b65b8  jmpr cc_UC,0x0b65cc
0b65ba  LAB_0b65ba: bset 0xfd44.0xe
0b65bc  jmpr cc_UC,0x0b65cc
0b65be  LAB_0b65be: movb 0xc808,0xff1c
0b65c2  mov 0xd1d6,0xff1c
0b65c6  bclr 0xfd46.0x2
0b65c8  mov 0xd1d8,0xff1c
0b65cc  LAB_0b65cc: mov r6,[r0+]
0b65ce  rets
*/
