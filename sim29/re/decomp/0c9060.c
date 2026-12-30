// air_pulsation_detect @ 0c9060  (320 bytes)

/* 10 ms (0c8d38): detects MAF pulsation from amplitude 0xD0EE vs RPM curve 0x934F6 (0xFB12A, flag
   0xFD4E.15) or two RPM x load x VVT-cam (0xCB92/0xCCA8) resonance windows -> sets 0xFD4E.14 */

void air_pulsation_detect(void)

{
  byte bVar1;
  undefined2 uVar2;
  char cVar3;
  bool bVar4;
  bool bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  bVar1 = v_rpm_u8;
  if (((bVar1 < DAT_0f1cf4) && (DAT_0f205a < DAT_00f3fb)) &&
     (uVar8 = v_air_maf_fault_flags, (uVar8 & 0x100) == 0)) {
    uVar6 = lib_map1d_u16_x8(0x74f6,bVar1);
    uVar8 = v_air_flags;
    if ((uVar8 & 0x8000) == 0) {
      uVar2 = v_air_charge_deriv;
      uVar8 = lib_abs_s16(uVar2);
      if ((uVar8 < DAT_0f1b60) && (uVar8 = v_air_maf_puls_amp, uVar6 < uVar8)) {
        bVar1 = DAT_00e25b;
        if (bVar1 < DAT_0f1908) {
          cVar3 = DAT_00e25b;
          DAT_00e25b = cVar3 + '\x01';
        }
        else {
          uVar8 = v_air_flags;
          v_air_flags = uVar8 | 0x8000;
          DAT_00e25b = 0;
        }
      }
      else {
        DAT_00e25b = 0;
      }
    }
    else {
      uVar7 = lib_sub_sat_u16(uVar6,DAT_0f1bbc);
      uVar8 = v_air_maf_puls_amp;
      uVar6 = v_air_maf_puls_amp;
      if (uVar7 == uVar6 || uVar7 < uVar8) {
        DAT_00e25b = 0;
      }
      else {
        bVar1 = DAT_00e25b;
        if (bVar1 < DAT_0f1908) {
          cVar3 = DAT_00e25b;
          DAT_00e25b = cVar3 + '\x01';
        }
        else {
          uVar8 = v_air_flags;
          v_air_flags = uVar8 & 0x7fff;
          DAT_00e25b = 0;
        }
      }
    }
  }
  else {
    DAT_00e25b = 0;
    uVar8 = v_air_flags;
    v_air_flags = uVar8 & 0x7fff;
  }
  uVar8 = v_rpm_u16;
  if (((DAT_0f1d0a < uVar8) && (uVar8 < DAT_0f1d08)) &&
     ((uVar8 = v_air_charge, DAT_0f1bb6 < uVar8 &&
      ((((uVar8 < DAT_0f1bb4 && (bVar1 = v_cam_in_angle_act, DAT_0f185f < bVar1)) &&
        (bVar1 < DAT_0f185e)) &&
       ((bVar1 = v_cam_ex_angle_act, bVar1 < DAT_0f184f && (DAT_0f184e < bVar1)))))))) {
    bVar4 = true;
  }
  else {
    bVar4 = false;
  }
  uVar8 = v_rpm_u16;
  if ((((DAT_0f1d0e < uVar8) && (uVar8 < DAT_0f1d0c)) &&
      ((uVar8 = v_air_charge, DAT_0f1bba < uVar8 &&
       (((uVar8 < DAT_0f1bb8 && (bVar1 = v_cam_in_angle_act, DAT_0f1861 < bVar1)) &&
        (bVar1 < DAT_0f1860)))))) &&
     ((bVar1 = v_cam_ex_angle_act, bVar1 < DAT_0f1851 && (DAT_0f1850 < bVar1)))) {
    bVar5 = true;
  }
  else {
    bVar5 = false;
  }
  uVar8 = v_air_flags;
  if ((((uVar8 & 0x8000) != 0) || (bVar4)) || (bVar5)) {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  uVar2 = v_air_flags;
  uVar6 = PSW;
  uVar8 = v_air_flags;
  v_air_flags = uVar8 & 0xbfff | ((uVar6 & 0x40) >> 6) << 0xe;
  return;
}


/* ---- disassembly ----
0c9060  mov [-r0],r9
0c9062  mov [-r0],r8
0c9064  movb RL4,0xe2c0
0c9068  cmpb RL4,0x1cf4
0c906c  jmpr cc_NC,0x0c90ec
0c906e  movb RL5,0xf3fb
0c9072  cmpb RL5,0x205a
0c9076  jmpr cc_ULE,0x0c90ec
0c9078  jb 0xfd50.0x8,0x0c90ec
0c907c  mov r12,#0x74f6
0c9080  movbz r13,RL4
0c9082  calls 0x09808a
0c9086  mov r8,r4
0c9088  jnb 0xfd4e.0xf,0x0c90ba
0c908c  mov r12,r8
0c908e  mov r13,0x1bbc
0c9092  calls 0x09909e
0c9096  cmp r4,0xd0ee
0c909a  jmpr cc_ULE,0x0c90b4
0c909c  movb RL4,0xe25b
0c90a0  cmpb RL4,0x1908
0c90a4  jmpr cc_C,0x0c90ae
0c90a6  bclr 0xfd4e.0xf
0c90a8  movb 0xe25b,0xff1c
0c90ac  jmpr cc_UC,0x0c90f2
0c90ae  LAB_0c90ae: subb 0xe25b,0xff1e
0c90b2  jmpr cc_UC,0x0c90f2
0c90b4  LAB_0c90b4: movb 0xe25b,0xff1c
0c90b8  jmpr cc_UC,0x0c90f2
0c90ba  LAB_0c90ba: mov r12,0xd0de
0c90be  calls 0x098f44
0c90c2  cmp r4,0x1b60
0c90c6  jmpr cc_NC,0x0c90e6
0c90c8  cmp r8,0xd0ee
0c90cc  jmpr cc_NC,0x0c90e6
0c90ce  movb RL4,0xe25b
0c90d2  cmpb RL4,0x1908
0c90d6  jmpr cc_C,0x0c90e0
0c90d8  bset 0xfd4e.0xf
0c90da  movb 0xe25b,0xff1c
0c90de  jmpr cc_UC,0x0c90f2
0c90e0  LAB_0c90e0: subb 0xe25b,0xff1e
0c90e4  jmpr cc_UC,0x0c90f2
0c90e6  LAB_0c90e6: movb 0xe25b,0xff1c
0c90ea  jmpr cc_UC,0x0c90f2
0c90ec  LAB_0c90ec: movb 0xe25b,0xff1c
0c90f0  bclr 0xfd4e.0xf
0c90f2  LAB_0c90f2: mov r4,0xd198
0c90f6  cmp r4,0x1d0a
0c90fa  jmpr cc_ULE,0x0c9136
0c90fc  cmp r4,0x1d08
0c9100  jmpr cc_NC,0x0c9136
0c9102  mov r5,0xd046
0c9106  cmp r5,0x1bb6
0c910a  jmpr cc_ULE,0x0c9136
0c910c  cmp r5,0x1bb4
0c9110  jmpr cc_NC,0x0c9136
0c9112  movb RL4,0xcb92
0c9116  cmpb RL4,0x185f
0c911a  jmpr cc_ULE,0x0c9136
0c911c  cmpb RL4,0x185e
0c9120  jmpr cc_NC,0x0c9136
0c9122  movb RL5,0xcca8
0c9126  cmpb RL5,0x184f
0c912a  jmpr cc_NC,0x0c9136
0c912c  cmpb RL5,0x184e
0c9130  jmpr cc_ULE,0x0c9136
0c9132  bset r9.0x0
0c9134  jmpr cc_UC,0x0c9138
0c9136  LAB_0c9136: bclr r9.0x0
0c9138  LAB_0c9138: mov r4,0xd198
0c913c  cmp r4,0x1d0e
0c9140  jmpr cc_ULE,0x0c917c
0c9142  cmp r4,0x1d0c
0c9146  jmpr cc_NC,0x0c917c
0c9148  mov r5,0xd046
0c914c  cmp r5,0x1bba
0c9150  jmpr cc_ULE,0x0c917c
0c9152  cmp r5,0x1bb8
0c9156  jmpr cc_NC,0x0c917c
0c9158  movb RL4,0xcb92
0c915c  cmpb RL4,0x1861
0c9160  jmpr cc_ULE,0x0c917c
0c9162  cmpb RL4,0x1860
0c9166  jmpr cc_NC,0x0c917c
0c9168  movb RL5,0xcca8
0c916c  cmpb RL5,0x1851
0c9170  jmpr cc_NC,0x0c917c
0c9172  cmpb RL5,0x1850
0c9176  jmpr cc_ULE,0x0c917c
0c9178  bset r9.0x1
0c917a  jmpr cc_UC,0x0c917e
0c917c  LAB_0c917c: bclr r9.0x1
0c917e  LAB_0c917e: jb 0xfd4e.0xf,0x0c9190
0c9182  jmpr cc_UC,0x0c9184
0c9184  LAB_0c9184: jb r9.0x0,0x0c9190
0c9188  jmpr cc_UC,0x0c918a
0c918a  LAB_0c918a: jb r9.0x1,0x0c9190
0c918e  jmpr cc_UC,0x0c9194
0c9190  LAB_0c9190: bset 0xff10.0x6
0c9192  jmpr cc_UC,0x0c9196
0c9194  LAB_0c9194: bclr 0xff10.0x6
0c9196  LAB_0c9196: bmov 0xfd4e.0xe,0xff10.0x6
0c919a  mov r8,[r0+]
0c919c  mov r9,[r0+]
0c919e  rets
*/
