// obd_freeze_frame_capture @ 0c9408  (344 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* captures 26-byte OBD-II Mode 02 freeze frame into 0xE1E0..E1F9 (DTC, fault id, fuel status
   0cb6e6, rpm, load, MAP, STFT/LTFT, speed, coolant) with misfire/fuel-sys priority */

byte obd_freeze_frame_capture(byte param_1,byte param_2)

{
  short *psVar1;
  ushort uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  byte bVar6;
  char cVar7;
  char cVar8;
  
  if (((DAT_00fd7a & 1) == 0) && (param_2 == 0)) {
    v_mil_distance_km = 0;
  }
  if ((param_1 == 0x51) && (_DAT_00d140 != 0)) {
    cVar7 = (char)((ushort)_DAT_00d140 >> 8);
    cVar8 = DAT_00d140;
  }
  else {
    psVar1 = (short *)((ushort)param_1 * 8 + 0x8e90);
    cVar7 = *(char *)((uint3)(*(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) & 0x3fff) +
                     0x70000);
    cVar8 = *(char *)((uint3)(*psVar1 + 1U & 0x3fff) + 0x70000) +
            *(char *)((uint3)((ushort)param_1 * 8) + 0x90e96);
  }
  bVar6 = obd_simcond_slot(param_1);
  bVar5 = false;
  bVar4 = bVar6 < 6;
  if (((v_obd_dc_flags & 0x10) == 0) &&
     ((((v_obd_dc_flags & 8) == 0 && ((v_obd_dc_flags & 4) == 0)) || (bVar4)))) {
    if (((v_obd_dc_flags & 4) != 0) && (bVar6 = param_2, param_2 != 0)) goto LAB_0c94c4;
    if (bVar4) {
      v_obd_dc_flags = v_obd_dc_flags & 0xfff3 | 0x10;
    }
    if ((v_obd_dc_flags & 8) != 0) goto LAB_0c94c4;
    bVar5 = true;
    bVar3 = param_2 != 0;
    param_2 = bVar6;
    bVar4 = true;
    if (bVar3) {
      v_obd_dc_flags = v_obd_dc_flags | 8;
      goto LAB_0c94c4;
    }
  }
  else {
    if (((v_obd_dc_flags & 4) != 0) || (bVar6 = param_2, param_2 != 0)) goto LAB_0c94c4;
    if ((cVar7 != v_obd_ff_buf) || (bVar4 = bVar5, cVar8 != DAT_00e1e1)) {
      uVar2 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar2 << 6;
      v_obd_dc_flags = v_obd_dc_flags & 0xffe7 | uVar2 << 4;
      bVar4 = true;
    }
  }
  bVar5 = bVar4;
  v_obd_dc_flags = v_obd_dc_flags | 4;
  bVar6 = param_2;
LAB_0c94c4:
  if (bVar5) {
    v_obd_ff_buf = cVar7;
    DAT_00e1e1 = cVar8;
    DAT_00e1e2 = param_1;
    bVar6 = obd_fuel_sys_status_a();
    DAT_00e1ea = v_lam_stft;
    DAT_00e1ee = v_lam_ltft_mul;
    DAT_00e1f8 = DAT_00cc27;
    DAT_00e1e4 = v_rpm;
    DAT_00e1f2 = v_ect_raw;
    DAT_00e1f1 = v_vehicle_speed;
    DAT_00e1f9 = v_iat_raw;
    if ((v_lam_obj & 1) == 0) {
      DAT_00e1f0 = 0;
    }
    else {
      DAT_00e1f0 = 0xff;
    }
    if (c_air_maf_en == '\0') {
      DAT_00e1f6 = v_air_charge_pred;
    }
    else {
      DAT_00e1e6 = v_air_charge_sens;
    }
    DAT_00e1e3 = bVar6;
    if (c_air_map_en == '\0') {
      DAT_00e1e8 = v_air_p_man;
    }
    else {
      DAT_00e1f4 = v_map_pres;
    }
  }
  return bVar6;
}


/* ---- disassembly ----
0c9408  mov [-r0],r7
0c940a  mov [-r0],r6
0c940c  mov [-r0],r13
0c940e  mov r3,r12
0c9410  movb RL7,#0x0
0c9412  movb RL1,#0x0
0c9414  jb 0xfd7a.0x0,0x0c9420
0c9418  movb RL2,[r0]
0c941a  jmpr cc_NE,0x0c9420
0c941c  mov 0xe6aa,0xff1c
0c9420  LAB_0c9420: cmpb RL3,#0x51
0c9424  jmpr cc_NE,0x0c942c
0c9426  mov r6,0xd140
0c942a  jmpr cc_NE,0x0c9448
0c942c  LAB_0c942c: mov r13,#0x8e90
0c9430  movbz r12,RL3
0c9432  shl r12,#0x3
0c9434  add r13,r12
0c9436  mov r6,[r13]
0c9438  movb RL2,[r6]
0c943a  mov r13,[r13]
0c943c  movb RL6,[r13+#0x1]
0c9440  movb RL4,[r12+#0x8e96]
0c9444  addb RL6,RL4
0c9446  jmpr cc_UC,0x0c9454
0c9448  LAB_0c9448: mov r6,0xd140
0c944c  shr r6,#0x8
0c944e  movb RL2,RL6
0c9450  movb RL6,0xd140
0c9454  LAB_0c9454: mov [-r0],r2
0c9456  mov [-r0],r3
0c9458  mov [-r0],r1
0c945a  movbz r12,RL3
0c945c  calls 0x0c8e24
0c9460  movbz r12,RL4
0c9462  mov r1,[r0+]
0c9464  mov r3,[r0+]
0c9466  mov r2,[r0+]
0c9468  cmp r12,#0x6
0c946a  jmpr cc_SGE,0x0c946e
0c946c  movb RL7,#0x1
0c946e  LAB_0c946e: jb 0xfd60.0x4,0x0c947e
0c9472  jb 0xfd60.0x3,0x0c947a
0c9476  jnb 0xfd60.0x2,0x0c9494
0c947a  LAB_0c947a: cmpb RL7,#0x0
0c947c  jmpr cc_NE,0x0c9494
0c947e  LAB_0c947e: jb 0xfd60.0x2,0x0c94c4
0c9482  movb RL4,[r0]
0c9484  jmpr cc_NE,0x0c94c4
0c9486  cmpb RL2,0xe1e0
0c948a  jmpr cc_NE,0x0c94b4
0c948c  cmpb RL6,0xe1e1
0c9490  jmpr cc_EQ,0x0c94c2
0c9492  jmpr cc_UC,0x0c94b4
0c9494  LAB_0c9494: jnb 0xfd60.0x2,0x0c949c
0c9498  movb RL4,[r0]
0c949a  jmpr cc_NE,0x0c94c4
0c949c  LAB_0c949c: cmpb RL7,#0x0
0c949e  jmpr cc_EQ,0x0c94a6
0c94a0  bset 0xfd60.0x4
0c94a2  bclr 0xfd60.0x2
0c94a4  bclr 0xfd60.0x3
0c94a6  LAB_0c94a6: jb 0xfd60.0x3,0x0c94c4
0c94aa  movb RL1,#0x1
0c94ac  movb RL7,[r0]
0c94ae  jmpr cc_EQ,0x0c94c2
0c94b0  bset 0xfd60.0x3
0c94b2  jmpr cc_UC,0x0c94c4
0c94b4  LAB_0c94b4: bclr 0xfd60.0x3
0c94b6  cmpb RL7,#0x0
0c94b8  bmovn 0xff10.0x6,0xff10.0x3
0c94bc  bmov 0xfd60.0x4,0xff10.0x6
0c94c0  movb RL1,#0x1
0c94c2  LAB_0c94c2: bset 0xfd60.0x2
0c94c4  LAB_0c94c4: cmpb RL1,#0x0
0c94c6  jmpa cc_EQ,0x0c9558
0c94ca  movb 0xe1e0,RL2
0c94ce  movb 0xe1e1,RL6
0c94d2  movb 0xe1e2,RL3
0c94d6  calls 0x0cb6e6
0c94da  movb 0xe1e3,RL4
0c94de  mov r6,0xf464
0c94e2  mov 0xe1ea,r6
0c94e6  mov r7,0xf470
0c94ea  mov 0xe1ee,r7
0c94ee  movb RL1,0xcc27
0c94f2  movb 0xe1f8,RL1
0c94f6  mov r12,0xe15a
0c94fa  mov 0xe1e4,r12
0c94fe  movb RL2,0xcb53
0c9502  movb 0xe1f2,RL2
0c9506  movb RL3,0xcbc6
0c950a  movb 0xe1f1,RL3
0c950e  movb RL5,0xcb50
0c9512  movb 0xe1f9,RL5
0c9516  mov r13,0xf460
0c951a  jnb r13.0x0,0x0c9524
0c951e  movb 0xe1f0,0xff1e
0c9522  jmpr cc_UC,0x0c9528
0c9524  LAB_0c9524: movb 0xe1f0,0xff1c
0c9528  LAB_0c9528: movb RL6,0x4a5
0c952c  jmpr cc_EQ,0x0c9538
0c952e  mov r7,0xd6d2
0c9532  mov 0xe1e6,r7
0c9536  jmpr cc_UC,0x0c9540
0c9538  LAB_0c9538: mov r6,0xd6de
0c953c  mov 0xe1f6,r6
0c9540  LAB_0c9540: movb RL6,0x4a7
0c9544  jmpr cc_EQ,0x0c9550
0c9546  mov r7,0xe0da
0c954a  mov 0xe1f4,r7
0c954e  jmpr cc_UC,0x0c9558
0c9550  LAB_0c9550: mov r6,0xd702
0c9554  mov 0xe1e8,r6
0c9558  LAB_0c9558: add r0,#0x2
0c955a  mov r6,[r0+]
0c955c  mov r7,[r0+]
0c955e  ret
*/
