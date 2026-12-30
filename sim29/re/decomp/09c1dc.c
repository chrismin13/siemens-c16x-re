// cool_byp_valve_100ms @ 09c1dc  (206 bytes)

/* 100 ms (task 0x51 0d2a86): controls coolant bypass/degas valve on v_odrvA_out.9 (0x200) during
   start window [9102e..91026](v_ect_at_start) while 0xE067<=0xF1C84 and v_ect<=c_cool_byp_ect_max
   (0xF1F39=0 -> disabled on Focus); supports diag override 0xCAA4.7 */

void cool_byp_valve_100ms(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  byte bVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar1 = DAT_00caa4;
  if (((uVar1 & 0x80) != 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x100) != 0)) {
    sVar2 = DAT_00cad8;
    if (sVar2 != 0) {
      uVar1 = v_obd_byp_clutch_flags;
      v_obd_byp_clutch_flags = uVar1 | 0x40;
      uVar1 = DAT_00fd9c;
      DAT_00fd9c = uVar1 | 0x80;
      uVar1 = DAT_00fd9c;
      if ((uVar1 & 0x40) != 0) {
        return;
      }
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 | 0x200;
      return;
    }
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xffbf;
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 & 0xff7f;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x40) != 0) {
      return;
    }
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 & 0xfdff;
    return;
  }
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x200) != 0) && (uVar1 = v_obd_byp_clutch_flags, (uVar1 & 0x200) == 0)) {
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 | 0x400;
  }
  uVar8 = v_eng_state_flags;
  uVar1 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar1 & 0xfdff | uVar8 & 0x200;
  uVar1 = v_obd_byp_clutch_flags;
  if (((uVar1 & 0x400) == 0) || (uVar1 = v_obd_byp_clutch_flags, (uVar1 & 0x100) != 0)) {
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xfbff;
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xfeff;
    return;
  }
  uVar1 = DAT_00fd72;
  if ((uVar1 & 0x100) == 0) {
    uVar5 = v_ect_at_start;
    uVar7 = lib_map1d_u16_x8(0x5026,uVar5);
    uVar1 = v_eng_run_time_100ms;
    uVar8 = v_eng_run_time_100ms;
    if (uVar7 != uVar8 && uVar1 <= uVar7) {
      uVar5 = v_ect_at_start;
      uVar8 = lib_map1d_u16_x8(0x502e,uVar5);
      uVar1 = v_eng_run_time_100ms;
      if (uVar8 < uVar1) {
        uVar1 = v_obd_byp_clutch_flags;
        v_obd_byp_clutch_flags = uVar1 | 0x80;
        goto LAB_09c24c;
      }
    }
  }
  uVar1 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar1 & 0xff7f;
LAB_09c24c:
  uVar1 = v_obd_byp_clutch_flags;
  if ((((uVar1 & 0x80) == 0) || (bVar3 = v_cool_thst_rpm_filt, c_cool_byp_vss_max < bVar3)) ||
     (bVar3 = v_ect, c_cool_byp_ect_max < bVar3)) {
    uVar1 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar1 & 0xffbf;
    uVar1 = DAT_00fd9c;
    DAT_00fd9c = uVar1 & 0xff7f;
    uVar1 = DAT_00fd9c;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = v_odrvA_out;
      v_odrvA_out = uVar1 & 0xfdff;
      return;
    }
  }
  else {
    uVar1 = v_obd_byp_clutch_flags;
    if ((uVar1 & 0x80) != 0) {
      bVar6 = lib_sub_sat_u8(c_cool_byp_vss_max,DAT_0f1c79);
      bVar3 = v_cool_thst_rpm_filt;
      bVar4 = v_cool_thst_rpm_filt;
      if (bVar6 != bVar4 && bVar3 <= bVar6) {
        bVar6 = lib_sub_sat_u8(c_cool_byp_ect_max,DAT_0f1f44);
        bVar3 = v_ect;
        bVar4 = v_ect;
        if (bVar6 != bVar4 && bVar3 <= bVar6) {
          uVar1 = v_obd_byp_clutch_flags;
          v_obd_byp_clutch_flags = uVar1 | 0x40;
          uVar1 = DAT_00fd9c;
          DAT_00fd9c = uVar1 | 0x80;
          uVar1 = DAT_00fd9c;
          if ((uVar1 & 0x40) == 0) {
            uVar1 = v_odrvA_out;
            v_odrvA_out = uVar1 | 0x200;
            return;
          }
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
09c1dc  mov r4,0xcaa4
09c1e0  jnb r4.0x7,0x09c208
09c1e4  jnb 0xfd30.0x8,0x09c208
09c1e8  mov r5,0xcad8
09c1ec  cmp r5,#0x0
09c1ee  jmpr cc_EQ,0x09c1fc
09c1f0  bset 0xfd12.0x6
09c1f2  bset 0xfd9c.0x7
09c1f4  jb 0xfd9c.0x6,0x09c2a8
09c1f8  bset 0xfdc4.0x9
09c1fa  rets
09c1fc  LAB_09c1fc: bclr 0xfd12.0x6
09c1fe  bclr 0xfd9c.0x7
09c200  jb 0xfd9c.0x6,0x09c2a8
09c204  bclr 0xfdc4.0x9
09c206  rets
09c208  LAB_09c208: jnb 0xfd30.0x9,0x09c212
09c20c  jb 0xfd12.0x9,0x09c212
09c210  bset 0xfd12.0xa
09c212  LAB_09c212: bmov 0xfd12.0x9,0xfd30.0x9
09c216  jnb 0xfd12.0xa,0x09c2a4
09c21a  jb 0xfd12.0x8,0x09c2a4
09c21e  jb 0xfd72.0x8,0x09c24a
09c222  mov r12,#0x5026
09c226  movbz r13,0xe310
09c22a  calls 0x09808a
09c22e  cmp r4,0xc92a
09c232  jmpr cc_ULE,0x09c24a
09c234  mov r12,#0x502e
09c238  movbz r13,0xe310
09c23c  calls 0x09808a
09c240  cmp r4,0xc92a
09c244  jmpr cc_NC,0x09c24a
09c246  bset 0xfd12.0x7
09c248  jmpr cc_UC,0x09c24c
09c24a  LAB_09c24a: bclr 0xfd12.0x7
09c24c  LAB_09c24c: jnb 0xfd12.0x7,0x09c264
09c250  movb RL4,0xe067
09c254  cmpb RL4,0x1c84
09c258  jmpr cc_UGT,0x09c264
09c25a  movb RL5,0xe30e
09c25e  cmpb RL5,0x1f39
09c262  jmpr cc_ULE,0x09c270
09c264  LAB_09c264: bclr 0xfd12.0x6
09c266  bclr 0xfd9c.0x7
09c268  jb 0xfd9c.0x6,0x09c2a8
09c26c  bclr 0xfdc4.0x9
09c26e  rets
09c270  LAB_09c270: jnb 0xfd12.0x7,0x09c2a8
09c274  movbz r12,0x1c84
09c278  movbz r13,0x1c79
09c27c  calls 0x099064
09c280  cmpb RL4,0xe067
09c284  jmpr cc_ULE,0x09c2a8
09c286  movbz r12,0x1f39
09c28a  movbz r13,0x1f44
09c28e  calls 0x099064
09c292  cmpb RL4,0xe30e
09c296  jmpr cc_ULE,0x09c2a8
09c298  bset 0xfd12.0x6
09c29a  bset 0xfd9c.0x7
09c29c  jb 0xfd9c.0x6,0x09c2a8
09c2a0  bset 0xfdc4.0x9
09c2a2  rets
09c2a4  LAB_09c2a4: bclr 0xfd12.0xa
09c2a6  bclr 0xfd12.0x8
09c2a8  LAB_09c2a8: rets
*/
