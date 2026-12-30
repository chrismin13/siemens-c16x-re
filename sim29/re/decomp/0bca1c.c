// cam_alt_bank_sched @ 0bca1c  (74 bytes)

/* Intake cam event 10 helper (0de038): above 3712 rpm (0xF1C8A) toggles 0xFD42.14/.15 on
   alternating revolutions to share CPU load between banks */

void cam_alt_bank_sched(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  byte bVar6;
  
  uVar3 = v_eng_state_flags;
  if (((uVar3 & 0x8000) != 0) && (uVar3 = v_cam_flags_c, (uVar3 & 0x200) == 0)) {
    uVar3 = v_cam_flags_c;
    v_cam_flags_c = uVar3 & 0xfffe;
    uVar3 = v_cam_flags_b;
    v_cam_flags_b = uVar3 & 0xbfff;
    uVar3 = v_cam_flags_b;
    v_cam_flags_b = uVar3 & 0x7fff;
    uVar3 = v_cam_flags_c;
    v_cam_flags_c = uVar3 | 0x200;
  }
  uVar3 = v_cam_flags_c;
  if ((uVar3 & 0x200) != 0) {
    bVar1 = v_rpm_u8;
    if (c_cam_alt_bank_rpm < bVar1) {
      uVar3 = v_cam_flags_c;
      v_cam_flags_c = uVar3 | 1;
    }
    else {
      bVar6 = lib_sub_sat_u8(c_cam_alt_bank_rpm,DAT_0f1c8e._1_1_);
      bVar1 = v_rpm_u8;
      bVar2 = v_rpm_u8;
      if (bVar6 != bVar2 && bVar1 <= bVar6) {
        uVar3 = v_cam_flags_c;
        v_cam_flags_c = uVar3 & 0xfffe;
      }
    }
    uVar3 = v_cam_flags_c;
    if ((uVar3 & 1) != 0) {
      uVar3 = v_cam_flags_b;
      uVar4 = v_cam_flags_b;
      v_cam_flags_b = uVar4 & 0xbfff | ((uVar3 & 0x4000) >> 0xe ^ 1) << 0xe;
      uVar5 = v_cam_flags_b;
      uVar3 = v_cam_flags_b;
      uVar4 = v_cam_flags_b;
      v_cam_flags_b = uVar4 & 0x7fff | ((uVar3 & 0x4000) >> 0xe ^ 1) << 0xf;
      return;
    }
    uVar3 = v_cam_flags_b;
    v_cam_flags_b = uVar3 & 0xbfff;
    uVar3 = v_cam_flags_b;
    v_cam_flags_b = uVar3 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0bca1c  jnb 0xfd30.0xf,0x0bca2c
0bca20  jb 0xfd44.0x9,0x0bca2c
0bca24  bclr 0xfd44.0x0
0bca26  bclr 0xfd42.0xe
0bca28  bclr 0xfd42.0xf
0bca2a  bset 0xfd44.0x9
0bca2c  LAB_0bca2c: jnb 0xfd44.0x9,0x0bca64
0bca30  movb RL4,0xe2c0
0bca34  cmpb RL4,0x1c8a
0bca38  jmpr cc_ULE,0x0bca3e
0bca3a  bset 0xfd44.0x0
0bca3c  jmpr cc_UC,0x0bca52
0bca3e  LAB_0bca3e: movbz r12,0x1c8a
0bca42  movbz r13,0x1c8f
0bca46  calls 0x099064
0bca4a  cmpb RL4,0xe2c0
0bca4e  jmpr cc_ULE,0x0bca52
0bca50  bclr 0xfd44.0x0
0bca52  LAB_0bca52: jnb 0xfd44.0x0,0x0bca60
0bca56  bxor 0xfd42.0xe,0xfd1e.0x0
0bca5a  bmovn 0xfd42.0xf,0xfd42.0xe
0bca5e  rets
0bca60  LAB_0bca60: bclr 0xfd42.0xe
0bca62  bclr 0xfd42.0xf
0bca64  LAB_0bca64: rets
*/
