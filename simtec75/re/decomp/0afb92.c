// drv_brake_decel_eval @ 0afb92  (898 bytes)

/* When the ECU saves its data at switch-off (from 0df7d4): works out where the estimated
   brake-booster pressure would end up if the brake were released now and saves it as 0xD110. The
   saved value is only used at the next start if 0x702C9 is 3 or more, so it has no effect in stock
   (1) */

void drv_brake_decel_eval(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if (v_brake_event_state == '\0') {
    v_booster_p_event = v_booster_p;
    goto LAB_0afef8;
  }
  if (v_brake_event_state == '\x01') {
    if (DAT_00c757 < c_booster_speed_min) {
      uVar1 = lib_mul_sat_u16(c_booster_air_k,c_booster_use_min_a);
      v_booster_p_event = lib_lerp_u16(v_booster_p,v_air_p_amb,uVar1);
      goto LAB_0afef8;
    }
    lib_div_s32(1);
    uVar4 = lib_div_s32();
    uVar1 = lib_s32_to_s16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
    uVar2 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
    uVar4 = lib_add_sat_u32(c_booster_decel_ref,0,uVar2,0);
    lib_sub_sat_u32((short)uVar4,(short)((uint)uVar4 >> 0x10),0x8000,0);
    uVar5 = lib_div_u32();
    uVar2 = lib_u32_to_u16_sat((short)(uVar5 >> 8),(short)((uVar5 >> 8) >> 0x10));
    uVar3 = lib_sub_u16_s16_sat_u16(uVar2,uVar1);
    if (c_booster_use_min_a < uVar3) {
      lib_div_s32(1);
      uVar4 = lib_div_s32();
      uVar1 = lib_s32_to_s16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
      uVar2 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
      uVar4 = lib_add_sat_u32(c_booster_decel_ref,0,uVar2,0);
      lib_sub_sat_u32((short)uVar4,(short)((uint)uVar4 >> 0x10),0x8000,0);
      uVar5 = lib_div_u32();
      uVar2 = lib_u32_to_u16_sat((short)(uVar5 >> 8),(short)((uVar5 >> 8) >> 0x10));
      uVar3 = lib_sub_u16_s16_sat_u16(uVar2,uVar1);
    }
    else {
      uVar3 = (ushort)c_booster_use_min_a;
    }
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
  }
  else {
    if (v_brake_event_state != '\x02') goto LAB_0afef8;
    if ((DAT_00c757 < c_booster_speed_min) || (c_booster_tq_thr < DAT_00d11c)) {
      v_booster_p_event =
           lib_lerp_u16(v_booster_p,v_air_p_amb,
                        (0xff - (ushort)DAT_00c758) * (ushort)c_booster_air_k);
      goto LAB_0afef8;
    }
    lib_div_s32(1);
    uVar4 = lib_div_s32();
    uVar1 = lib_s32_to_s16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
    uVar2 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
    uVar4 = lib_add_sat_u32(c_booster_decel_ref,0,uVar2,0);
    lib_sub_sat_u32((short)uVar4,(short)((uint)uVar4 >> 0x10),0x8000,0);
    uVar5 = lib_div_u32();
    uVar2 = lib_u32_to_u16_sat((short)(uVar5 >> 8),(short)((uVar5 >> 8) >> 0x10));
    uVar3 = lib_sub_u16_s16_sat_u16(uVar2,uVar1);
    if (c_booster_use_min_b < uVar3) {
      lib_div_s32(1);
      uVar4 = lib_div_s32();
      uVar1 = lib_s32_to_s16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10));
      uVar2 = lib_add_u16_s16_sat_u16(0x8000,v_road_resid,v_brake_decel_peak,0);
      uVar4 = lib_add_sat_u32(c_booster_decel_ref,0,uVar2,0);
      lib_sub_sat_u32((short)uVar4,(short)((uint)uVar4 >> 0x10),0x8000,0);
      uVar5 = lib_div_u32();
      uVar2 = lib_u32_to_u16_sat((short)(uVar5 >> 8),(short)((uVar5 >> 8) >> 0x10));
      uVar3 = lib_sub_u16_s16_sat_u16(uVar2,uVar1);
    }
    else {
      uVar3 = (ushort)c_booster_use_min_b;
    }
    if (0xff < uVar3) {
      uVar3 = 0xff;
    }
    uVar3 = lib_sub_sat_u16(uVar3,DAT_00c758);
  }
  v_booster_p_event = lib_lerp_u16(v_booster_p,v_air_p_amb,uVar3 * c_booster_air_k);
LAB_0afef8:
  nvm_flash_write(v_nvm_blk_base + 0x558,v_nvm_blk_base_hi + (ushort)(0xfaa7 < v_nvm_blk_base),
                  0xd110,2);
  return;
}


/* ---- disassembly ----
0afb92  mov [-r0],r8
0afb94  movb RL1,0xc756
0afb98  jmpa cc_EQ,0x0afef0
0afb9c  cmpb RL1,#0x1
0afb9e  jmpr cc_EQ,0x0afbaa
0afba0  cmpb RL1,#0x2
0afba2  jmpa cc_EQ,0x0afd34
0afba6  jmpa cc_UC,0x0afef8
0afbaa  LAB_0afbaa: movb RL1,0xc757
0afbae  cmpb RL1,0x45c
0afbb2  jmpr cc_NC,0x0afbd6
0afbb4  movbz r12,0x16e
0afbb8  movbz r13,0x171
0afbbc  calls 0x0a4bfa
0afbc0  mov r14,r4
0afbc2  mov r12,0xd10e
0afbc6  mov r13,0xd706
0afbca  calls 0x0a438a
0afbce  mov 0xd110,r4
0afbd2  jmpa cc_UC,0x0afef8
0afbd6  LAB_0afbd6: mov r4,0xd114
0afbda  mov r5,r4
0afbdc  ashr r5,#0xf
0afbde  mov r8,#0x0
0afbe0  mov r12,#0x1
0afbe2  or r5,r5
0afbe4  jmpr cc_EQ,0x0afbec
0afbe6  mulu r5,r8
0afbe8  mov r5,0xfe0e
0afbec  LAB_0afbec: mulu r12,r4
0afbee  add r5,0xfe0e
0afbf2  mulu r4,r8
0afbf4  add r5,0xfe0c
0afbf8  mov r4,0xfe0e
0afbfc  mov r10,0x564
0afc00  mov r11,#0x0
0afc02  calls 0x0dfe54
0afc06  mov r10,#0x100
0afc0a  mov r11,#0x0
0afc0c  calls 0x0dfe54
0afc10  mov r12,r4
0afc12  mov r13,r5
0afc14  calls 0x0a4c66
0afc18  mov r8,r4
0afc1a  mov r5,0xd11a
0afc1e  mov r4,0xff1c
0afc22  mov [-r0],r4
0afc24  mov [-r0],r5
0afc26  mov r12,#0x8000
0afc2a  mov r13,0xd114
0afc2e  calls 0x0a42f4
0afc32  mov r14,r4
0afc34  mov r15,#0x0
0afc36  mov r12,0x564
0afc3a  mov r13,#0x0
0afc3c  calls 0x0a4308
0afc40  mov r12,r4
0afc42  mov r13,r5
0afc44  mov r14,#0x8000
0afc48  mov r15,#0x0
0afc4a  calls 0x0a4ec8
0afc4e  mov r10,r4
0afc50  mov r11,r5
0afc52  mov r5,[r0+]
0afc54  mov r4,[r0+]
0afc56  calls 0x0dfe7e
0afc5a  mov r12,r4
0afc5c  mov r13,r5
0afc5e  mov r14,r13
0afc60  shr r12,#0x8
0afc62  shr r13,#0x8
0afc64  shl r14,#0x8
0afc66  or r12,r14
0afc68  calls 0x0a4cae
0afc6c  mov r12,r4
0afc6e  mov r13,r8
0afc70  calls 0x0a4eda
0afc74  movbz r12,0x171
0afc78  cmp r4,r12
0afc7a  jmpa cc_ULE,0x0afd1e
0afc7e  mov r4,0xd114
0afc82  mov r5,r4
0afc84  ashr r5,#0xf
0afc86  mov r8,#0x0
0afc88  mov r12,#0x1
0afc8a  or r5,r5
0afc8c  jmpr cc_EQ,0x0afc94
0afc8e  mulu r5,r8
0afc90  mov r5,0xfe0e
0afc94  LAB_0afc94: mulu r12,r4
0afc96  add r5,0xfe0e
0afc9a  mulu r4,r8
0afc9c  add r5,0xfe0c
0afca0  mov r4,0xfe0e
0afca4  mov r10,0x564
0afca8  mov r11,#0x0
0afcaa  calls 0x0dfe54
0afcae  mov r10,#0x100
0afcb2  mov r11,#0x0
0afcb4  calls 0x0dfe54
0afcb8  mov r12,r4
0afcba  mov r13,r5
0afcbc  calls 0x0a4c66
0afcc0  mov r8,r4
0afcc2  mov r5,0xd11a
0afcc6  mov r4,0xff1c
0afcca  mov [-r0],r4
0afccc  mov [-r0],r5
0afcce  mov r12,#0x8000
0afcd2  mov r13,0xd114
0afcd6  calls 0x0a42f4
0afcda  mov r14,r4
0afcdc  mov r15,#0x0
0afcde  mov r12,0x564
0afce2  mov r13,#0x0
0afce4  calls 0x0a4308
0afce8  mov r12,r4
0afcea  mov r13,r5
0afcec  mov r14,#0x8000
0afcf0  mov r15,#0x0
0afcf2  calls 0x0a4ec8
0afcf6  mov r10,r4
0afcf8  mov r11,r5
0afcfa  mov r5,[r0+]
0afcfc  mov r4,[r0+]
0afcfe  calls 0x0dfe7e
0afd02  mov r12,r4
0afd04  mov r13,r5
0afd06  mov r14,r13
0afd08  shr r12,#0x8
0afd0a  shr r13,#0x8
0afd0c  shl r14,#0x8
0afd0e  or r12,r14
0afd10  calls 0x0a4cae
0afd14  mov r12,r4
0afd16  mov r13,r8
0afd18  calls 0x0a4eda
0afd1c  jmpr cc_UC,0x0afd22
0afd1e  LAB_0afd1e: movbz r4,0x171
0afd22  LAB_0afd22: mov r8,r4
0afd24  cmp r8,#0xff
0afd28  jmpa cc_ULE,0x0afed4
0afd2c  mov r8,#0xff
0afd30  jmpa cc_UC,0x0afed4
0afd34  LAB_0afd34: movb RL1,0xc757
0afd38  cmpb RL1,0x45c
0afd3c  jmpr cc_C,0x0afd48
0afd3e  mov r8,0xd11c
0afd42  cmp r8,0x980
0afd46  jmpr cc_SLE,0x0afd70
0afd48  LAB_0afd48: mov r12,0xd10e
0afd4c  mov r13,0xd706
0afd50  movbz r8,0xc758
0afd54  mov r14,#0xff
0afd58  sub r14,r8
0afd5a  movbz r8,0x16e
0afd5e  mulu r14,r8
0afd60  mov r14,0xfe0e
0afd64  calls 0x0a438a
0afd68  mov 0xd110,r4
0afd6c  jmpa cc_UC,0x0afef8
0afd70  LAB_0afd70: mov r4,0xd114
0afd74  mov r5,r4
0afd76  ashr r5,#0xf
0afd78  mov r8,#0x0
0afd7a  mov r12,#0x1
0afd7c  or r5,r5
0afd7e  jmpr cc_EQ,0x0afd86
0afd80  mulu r5,r8
0afd82  mov r5,0xfe0e
0afd86  LAB_0afd86: mulu r12,r4
0afd88  add r5,0xfe0e
0afd8c  mulu r4,r8
0afd8e  add r5,0xfe0c
0afd92  mov r4,0xfe0e
0afd96  mov r10,0x564
0afd9a  mov r11,#0x0
0afd9c  calls 0x0dfe54
0afda0  mov r10,#0x100
0afda4  mov r11,#0x0
0afda6  calls 0x0dfe54
0afdaa  mov r12,r4
0afdac  mov r13,r5
0afdae  calls 0x0a4c66
0afdb2  mov r8,r4
0afdb4  mov r5,0xd11a
0afdb8  mov r4,0xff1c
0afdbc  mov [-r0],r4
0afdbe  mov [-r0],r5
0afdc0  mov r12,#0x8000
0afdc4  mov r13,0xd114
0afdc8  calls 0x0a42f4
0afdcc  mov r14,r4
0afdce  mov r15,#0x0
0afdd0  mov r12,0x564
0afdd4  mov r13,#0x0
0afdd6  calls 0x0a4308
0afdda  mov r12,r4
0afddc  mov r13,r5
0afdde  mov r14,#0x8000
0afde2  mov r15,#0x0
0afde4  calls 0x0a4ec8
0afde8  mov r10,r4
0afdea  mov r11,r5
0afdec  mov r5,[r0+]
0afdee  mov r4,[r0+]
0afdf0  calls 0x0dfe7e
0afdf4  mov r12,r4
0afdf6  mov r13,r5
0afdf8  mov r14,r13
0afdfa  shr r12,#0x8
0afdfc  shr r13,#0x8
0afdfe  shl r14,#0x8
0afe00  or r12,r14
0afe02  calls 0x0a4cae
0afe06  mov r12,r4
0afe08  mov r13,r8
0afe0a  calls 0x0a4eda
0afe0e  movbz r12,0x172
0afe12  cmp r4,r12
0afe14  jmpa cc_ULE,0x0afeb8
0afe18  mov r4,0xd114
0afe1c  mov r5,r4
0afe1e  ashr r5,#0xf
0afe20  mov r8,#0x0
0afe22  mov r12,#0x1
0afe24  or r5,r5
0afe26  jmpr cc_EQ,0x0afe2e
0afe28  mulu r5,r8
0afe2a  mov r5,0xfe0e
0afe2e  LAB_0afe2e: mulu r12,r4
0afe30  add r5,0xfe0e
0afe34  mulu r4,r8
0afe36  add r5,0xfe0c
0afe3a  mov r4,0xfe0e
0afe3e  mov r10,0x564
0afe42  mov r11,#0x0
0afe44  calls 0x0dfe54
0afe48  mov r10,#0x100
0afe4c  mov r11,#0x0
0afe4e  calls 0x0dfe54
0afe52  mov r12,r4
0afe54  mov r13,r5
0afe56  calls 0x0a4c66
0afe5a  mov r8,r4
0afe5c  mov r5,0xd11a
0afe60  mov r4,0xff1c
0afe64  mov [-r0],r4
0afe66  mov [-r0],r5
0afe68  mov r12,#0x8000
0afe6c  mov r13,0xd114
0afe70  calls 0x0a42f4
0afe74  mov r14,r4
0afe76  mov r15,#0x0
0afe78  mov r12,0x564
0afe7c  mov r13,#0x0
0afe7e  calls 0x0a4308
0afe82  mov r12,r4
0afe84  mov r13,r5
0afe86  mov r14,#0x8000
0afe8a  mov r15,#0x0
0afe8c  calls 0x0a4ec8
0afe90  mov r10,r4
0afe92  mov r11,r5
0afe94  mov r5,[r0+]
0afe96  mov r4,[r0+]
0afe98  calls 0x0dfe7e
0afe9c  mov r12,r4
0afe9e  mov r13,r5
0afea0  mov r14,r13
0afea2  shr r12,#0x8
0afea4  shr r13,#0x8
0afea6  shl r14,#0x8
0afea8  or r12,r14
0afeaa  calls 0x0a4cae
0afeae  mov r12,r4
0afeb0  mov r13,r8
0afeb2  calls 0x0a4eda
0afeb6  jmpr cc_UC,0x0afebc
0afeb8  LAB_0afeb8: movbz r4,0x172
0afebc  LAB_0afebc: mov r8,r4
0afebe  cmp r8,#0xff
0afec2  jmpr cc_ULE,0x0afec8
0afec4  mov r8,#0xff
0afec8  LAB_0afec8: mov r12,r8
0afeca  movbz r13,0xc758
0afece  calls 0x0a4eb2
0afed2  mov r8,r4
0afed4  LAB_0afed4: mov r12,0xd10e
0afed8  mov r13,0xd706
0afedc  movbz r14,0x16e
0afee0  mulu r8,r14
0afee2  mov r14,0xfe0e
0afee6  calls 0x0a438a
0afeea  mov 0xd110,r4
0afeee  jmpr cc_UC,0x0afef8
0afef0  LAB_0afef0: mov r8,0xd10e
0afef4  mov 0xd110,r8
0afef8  LAB_0afef8: mov r12,0xe76e
0afefc  mov r13,0xe770
0aff00  add r12,#0x558
0aff04  addc r13,#0x0
0aff06  mov r14,#0xd110
0aff0a  mov r15,#0x2
0aff0c  calls 0x0dfa30
0aff10  mov r8,[r0+]
0aff12  rets
*/
