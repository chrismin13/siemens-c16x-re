// amb_temp_filt_1s @ 09ed64  (288 bytes)

/* 1 s Q2 (task 0x33 0d2a58) validated ambient temperature filter: selects modelled 0xC294 or CAN
   ambient 0xC960 (if 0xF2236!=0), VSS-dependent PT1 filter (map 0x910F4) -> v_amb_temp 0xE02F */

void amb_temp_filt_1s(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fdaa;
  if ((uVar4 & 0x1000) != 0) {
    uVar4 = v_baro_hist_flags;
    if ((uVar4 & 1) == 0) {
      uVar4 = v_alt_ctrl_flags;
      if ((uVar4 & 0x8000) != 0) {
        if ((c_amb_temp_can_en == '\0') || (uVar4 = v_can_rx_flags_b, (uVar4 & 0x1000) != 0)) {
          uVar4 = v_nvm_amb_temp_u16;
          uVar3 = lib_sub_sat_u16(uVar4 / 0xc1,2);
          uVar2 = lib_min_u16(uVar3,0xfe);
        }
        else {
          uVar4 = DAT_00c960;
          uVar3 = lib_sub_sat_u16(uVar4 / 3,0x10);
          uVar2 = lib_min_u16(uVar3,0xfe);
        }
        uVar1 = v_vss_kmh;
        uVar3 = lib_step1d_u16_x8(0x50f4,uVar1);
        uVar1 = v_amb_temp;
        uVar4 = lib_lerp_u16(uVar1,uVar2,uVar3);
        if (uVar4 < 0x100) {
          uVar2 = (undefined1)uVar4;
        }
        else {
          uVar2 = 0xff;
        }
        v_amb_temp = uVar2;
      }
    }
    else {
      uVar4 = DAT_00c962;
      if ((uVar4 < DAT_0f1888) && (uVar4 = v_mon_ped_flags2, (uVar4 & 0x400) == 0)) {
        uVar2 = v_nvm_amb_temp_u8;
        v_amb_temp = uVar2;
      }
      else if ((c_amb_temp_can_en == '\0') || (uVar4 = v_can_rx_flags_b, (uVar4 & 0x1000) != 0)) {
        uVar4 = v_nvm_amb_temp_u16;
        uVar3 = lib_sub_sat_u16(uVar4 / 0xc1,2);
        uVar2 = lib_min_u16(uVar3,0xfe);
        v_amb_temp = uVar2;
      }
      else {
        uVar4 = DAT_00c960;
        uVar3 = lib_sub_sat_u16(uVar4 / 3,0x10);
        uVar2 = lib_min_u16(uVar3,0xfe);
        v_amb_temp = uVar2;
      }
    }
    uVar4 = v_baro_hist_flags;
    v_baro_hist_flags = uVar4 & 0xfffe;
  }
  return;
}


/* ---- disassembly ----
09ed64  mov [-r0],r9
09ed66  mov [-r0],r6
09ed68  jb 0xfdaa.0xc,0x09ed70
09ed6c  jmpa cc_UC,0x09ee7e
09ed70  LAB_09ed70: jnb 0xfd1c.0x0,0x09edee
09ed74  mov r4,0xc962
09ed78  cmp r4,0x1888
09ed7c  jmpr cc_NC,0x09ed8e
09ed7e  jb 0xfd66.0xa,0x09ed8e
09ed82  movb RL4,0xc201
09ed86  movb 0xe02f,RL4
09ed8a  jmpa cc_UC,0x09ee7c
09ed8e  LAB_09ed8e: movb RL4,0x2236
09ed92  cmpb RL4,#0x0
09ed94  jmpr cc_EQ,0x09edc6
09ed96  mov r4,0xc948
09ed9a  jb r4.0xc,0x09edc6
09ed9e  mov r12,0xc960
09eda2  mov r5,#0x3
09eda4  mov 0xfe0e,r12
09eda8  divu r5
09edaa  mov r12,0xfe0e
09edae  mov r13,#0x10
09edb2  calls 0x09909e
09edb6  mov r12,r4
09edb8  mov r13,#0xfe
09edbc  calls 0x0989c6
09edc0  movb 0xe02f,RL4
09edc4  jmpr cc_UC,0x09ee7c
09edc6  LAB_09edc6: mov r12,0xc294
09edca  mov r4,#0xc1
09edce  mov 0xfe0e,r12
09edd2  divu r4
09edd4  mov r12,0xfe0e
09edd8  mov r13,#0x2
09edda  calls 0x09909e
09edde  mov r12,r4
09ede0  mov r13,#0xfe
09ede4  calls 0x0989c6
09ede8  movb 0xe02f,RL4
09edec  jmpr cc_UC,0x09ee7c
09edee  LAB_09edee: jnb 0xfd1a.0xf,0x09ee7c
09edf2  movb RL4,0x2236
09edf6  cmpb RL4,#0x0
09edf8  jmpr cc_EQ,0x09ee28
09edfa  mov r4,0xc948
09edfe  jb r4.0xc,0x09ee28
09ee02  mov r12,0xc960
09ee06  mov r5,#0x3
09ee08  mov 0xfe0e,r12
09ee0c  divu r5
09ee0e  mov r12,0xfe0e
09ee12  mov r13,#0x10
09ee16  calls 0x09909e
09ee1a  mov r12,r4
09ee1c  mov r13,#0xfe
09ee20  calls 0x0989c6
09ee24  movb RL6,RL4
09ee26  jmpr cc_UC,0x09ee4c
09ee28  LAB_09ee28: mov r12,0xc294
09ee2c  mov r4,#0xc1
09ee30  mov 0xfe0e,r12
09ee34  divu r4
09ee36  mov r12,0xfe0e
09ee3a  mov r13,#0x2
09ee3c  calls 0x09909e
09ee40  mov r12,r4
09ee42  mov r13,#0xfe
09ee46  calls 0x0989c6
09ee4a  movb RL6,RL4
09ee4c  LAB_09ee4c: mov r12,#0x50f4
09ee50  movbz r13,0xe39e
09ee54  calls 0x098332
09ee58  mov r9,r4
09ee5a  movbz r12,0xe02f
09ee5e  movbz r13,RL6
09ee60  mov r14,r9
09ee62  calls 0x098580
09ee66  mov r9,r4
09ee68  cmp r9,#0xff
09ee6c  jmpr cc_ULE,0x09ee76
09ee6e  jmpr cc_UC,0x09ee70
09ee70  LAB_09ee70: mov r4,#0xff
09ee74  jmpr cc_UC,0x09ee78
09ee76  LAB_09ee76: mov r4,r9
09ee78  LAB_09ee78: movb 0xe02f,RL4
09ee7c  LAB_09ee7c: bclr 0xfd1c.0x0
09ee7e  LAB_09ee7e: mov r6,[r0+]
09ee80  mov r9,[r0+]
09ee82  rets
*/
