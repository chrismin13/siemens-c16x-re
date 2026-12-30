// evap_pwm_drv_10ms @ 0aaac6  (690 bytes)

/* 10 ms (task 0x31 0d2980): dual-frequency EVAP PWM selector (16 Hz 0xF18BB / test 10 Hz 0xF18BD) +
   battery-voltage linearization & deadtime maps (0xF70E2/EA/F2/FA) -> 0xE0EC, v_evap_pwm_per
   0xF7A8, 0xF7AA */

int evap_pwm_drv_10ms(void)

{
  int iVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  byte bVar7;
  undefined1 uVar8;
  char cVar9;
  undefined1 uVar10;
  byte bVar11;
  ushort uVar12;
  
  uVar12 = v_obd_byp_clutch_flags;
  if ((uVar12 & 0x20) != 0) {
    v_evap_pwm_freq = (ushort)c_evap_pwm_freq_test;
    uVar12 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar12 & 0xdfff;
    bVar11 = DAT_00e00e;
    DAT_00e0ee = DAT_0f18c1;
    DAT_00e0ef = DAT_0f18c3;
    goto LAB_0aac7c;
  }
  uVar12 = v_fan_evap_flags_fd28;
  if ((uVar12 & 0x80) != 0) {
    bVar11 = v_evap_duty_req;
    DAT_00e0ed = bVar11;
    goto LAB_0aac7c;
  }
  uVar12 = v_sys_cfg_flags;
  if ((uVar12 & 0x2000) == 0) {
    if (DAT_0f2246 == '\0') {
      uVar10 = v_evap_duty_req;
      DAT_00e0ed = uVar10;
    }
    else {
      uVar10 = v_evap_duty_req;
      uVar12 = lib_add_u16_s16_sat_u16(uVar10,(short)DAT_0f18ba << 1);
      if (uVar12 < 0x100) {
        uVar10 = (undefined1)uVar12;
      }
      else {
        uVar10 = 0xff;
      }
      DAT_00e0ed = uVar10;
    }
  }
  else {
    uVar10 = DAT_00e0e8;
    DAT_00e0ed = uVar10;
  }
  bVar7 = lib_add_sat_u8(DAT_0f18be,DAT_0f18bf);
  bVar11 = DAT_00e0ed;
  if (bVar7 < bVar11) {
LAB_0aab62:
    v_evap_pwm_freq = (ushort)c_evap_pwm_freq_hi;
    uVar12 = v_evap_flags_fd2a;
    v_evap_flags_fd2a = uVar12 | 0x2000;
  }
  else {
    bVar7 = lib_add_sat_u8(DAT_0f1cc7,DAT_0f1cc8);
    bVar11 = v_rpm_u8;
    if (bVar7 < bVar11) goto LAB_0aab62;
    bVar11 = DAT_00e0ed;
    if ((bVar11 < DAT_0f18be) && (bVar11 = v_rpm_u8, bVar11 < DAT_0f1cc7)) {
      bVar7 = lib_add_sat_u8(DAT_0f18bc,DAT_0f18bf);
      bVar11 = DAT_00e0ed;
      if (bVar11 <= bVar7) {
        bVar7 = lib_add_sat_u8(DAT_0f1cc6,DAT_0f1cc8);
        bVar11 = v_rpm_u8;
        if (bVar11 <= bVar7) {
          bVar11 = DAT_00e0ed;
          if ((bVar11 < DAT_0f18bc) && (bVar11 = v_rpm_u8, bVar11 < DAT_0f1cc6)) {
            v_evap_pwm_freq = (ushort)c_evap_pwm_freq_hi;
            uVar12 = v_evap_flags_fd2a;
            v_evap_flags_fd2a = uVar12 | 0x2000;
          }
          goto LAB_0aabd0;
        }
      }
      v_evap_pwm_freq = (ushort)c_evap_pwm_freq_test;
      uVar12 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar12 & 0xdfff;
    }
  }
LAB_0aabd0:
  uVar12 = v_evap_flags_fd2a;
  if ((uVar12 & 0x2000) == 0) {
    cVar9 = DAT_00e0ed;
    DAT_00e0ee = DAT_0f18c1;
    DAT_00e0ef = DAT_0f18c3;
  }
  else {
    uVar10 = DAT_00e0ed;
    uVar8 = lib_map1d_u8_x8(0x5ea6,uVar10);
    uVar10 = DAT_00e0ed;
    cVar9 = lib_mul_u8_shr7_sat(uVar10,uVar8);
    DAT_00e0ee = DAT_0f18c0;
    DAT_00e0ef = DAT_0f18c2;
  }
  if (cVar9 == '\0') {
    bVar11 = 0;
  }
  else {
    uVar10 = v_ubatt;
    lib_axis_set_a_u8((short)&DAT_0f1741,0x3d,uVar10);
    uVar10 = lib_split1d_u8(0x30fa,0x3d);
    uVar10 = lib_mul_u8_shr7_sat(cVar9,uVar10);
    uVar12 = v_evap_flags_fd2a;
    if ((uVar12 & 0x2000) == 0) {
      cVar9 = lib_split1d_u8(0x30f2,0x3d);
    }
    else {
      cVar9 = lib_split1d_u8(0x30ea,0x3d);
    }
    bVar11 = lib_add_u8_s8_sat_u8(uVar10,(short)(char)(cVar9 + -0x80));
  }
LAB_0aac7c:
  if ((DAT_0f2247 == '\0') || (bVar11 == 0)) {
    v_evap_pwm_duty = bVar11;
    cVar9 = v_evap_pwm_duty;
    if (cVar9 == '\0') {
      uVar12 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar12 | 0x1000;
    }
    else {
      uVar12 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar12 & 0xefff;
    }
  }
  else {
    bVar7 = DAT_00e0ef;
    bVar2 = DAT_00e0ef;
    if (bVar11 == bVar2 || bVar11 < bVar7) {
      uVar10 = DAT_00e0ef;
      v_evap_pwm_duty = uVar10;
      uVar12 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar12 | 0x1000;
    }
    else {
      uVar12 = v_evap_flags_fd2a;
      v_evap_flags_fd2a = uVar12 & 0xefff;
      bVar7 = DAT_00e0ee;
      bVar2 = DAT_00e0ee;
      if (bVar11 == bVar2 || bVar11 < bVar7) {
        v_evap_pwm_duty = bVar11;
      }
      else {
        uVar10 = DAT_00e0ee;
        v_evap_pwm_duty = uVar10;
      }
    }
  }
  uVar12 = v_evap_pwm_freq;
  DAT_00f7a0 = uVar12;
  DAT_00f7a2 = 0;
  uVar4 = DAT_00f7a4;
  sVar5 = DAT_00f7a6;
  if (-sVar5 == (ushort)(uVar12 < uVar4) && uVar12 == uVar4) {
    uVar12 = v_evap_pwm_per;
    bVar11 = v_evap_pwm_duty;
    iVar1 = (uint)uVar12 * (uint)bVar11 * 0x100;
    DAT_00f7aa = (short)((uint)iVar1 >> 0x10);
  }
  else {
    uVar12 = DAT_00f7a0;
    uVar4 = DAT_00f7a2;
    if ((uVar4 - 5 != (ushort)(uVar12 < 0xb8d8) || uVar12 != 0xb8d8) &&
        (4 < uVar4 && (uVar4 != 5 || uVar12 >= 0xb8d8))) {
      DAT_00f7a0 = 0xb8d8;
      DAT_00f7a2 = 5;
    }
    uVar12 = DAT_00f7a0;
    sVar5 = DAT_00f7a2;
    if (sVar5 == 0 && uVar12 < 6) {
      DAT_00f7a0 = 6;
      DAT_00f7a2 = 0;
    }
    uVar12 = DAT_00fd94;
    DAT_00fd94 = uVar12 | 0x2000;
    uVar12 = DAT_00f7a0;
    uVar12 = (short)(0x5b8d8 / (uint)uVar12) - 1;
    v_evap_pwm_per = uVar12;
    bVar11 = v_evap_pwm_duty;
    DAT_00f7aa = (short)((uint)uVar12 * (uint)bVar11 * 0x100 >> 0x10);
    uVar12 = DAT_00fd94;
    DAT_00fd94 = uVar12 & 0xdfff;
    uVar3 = DAT_00f7a0;
    uVar6 = DAT_00f7a2;
    iVar1 = CONCAT22(uVar6,uVar3);
    DAT_00f7a4 = uVar3;
    DAT_00f7a6 = uVar6;
  }
  return iVar1;
}


/* ---- disassembly ----
0aaac6  mov [-r0],r9
0aaac8  mov [-r0],r7
0aaaca  mov [-r0],r6
0aaacc  jnb 0xfd12.0x5,0x0aaaf2
0aaad0  movbz r4,0x18bd
0aaad4  mov 0xca2c,r4
0aaad8  bclr 0xfd2a.0xd
0aaada  movb RL7,0xe00e
0aaade  movb RL4,0x18c1
0aaae2  movb 0xe0ee,RL4
0aaae6  movb RL5,0x18c3
0aaaea  movb 0xe0ef,RL5
0aaaee  jmpa cc_UC,0x0aac7c
0aaaf2  LAB_0aaaf2: jnb 0xfd28.0x7,0x0aaafa
0aaaf6  jmpa cc_UC,0x0aac72
0aaafa  LAB_0aaafa: jnb 0xfdf4.0xd,0x0aab08
0aaafe  movb RL4,0xe0e8
0aab02  movb 0xe0ed,RL4
0aab06  jmpr cc_UC,0x0aab3e
0aab08  LAB_0aab08: movb RL4,0x2246
0aab0c  cmpb RL4,#0x0
0aab0e  jmpr cc_EQ,0x0aab36
0aab10  movbz r12,0xe0e5
0aab14  movbs r13,0x18ba
0aab18  shl r13,#0x1
0aab1a  calls 0x0984de
0aab1e  mov r9,r4
0aab20  cmp r9,#0xff
0aab24  jmpr cc_ULE,0x0aab2e
0aab26  jmpr cc_UC,0x0aab28
0aab28  LAB_0aab28: mov r4,#0xff
0aab2c  jmpr cc_UC,0x0aab30
0aab2e  LAB_0aab2e: mov r4,r9
0aab30  LAB_0aab30: movb 0xe0ed,RL4
0aab34  jmpr cc_UC,0x0aab3e
0aab36  LAB_0aab36: movb RL4,0xe0e5
0aab3a  movb 0xe0ed,RL4
0aab3e  LAB_0aab3e: movbz r12,0x18be
0aab42  movbz r13,0x18bf
0aab46  calls 0x09853e
0aab4a  cmpb RL4,0xe0ed
0aab4e  jmpr cc_C,0x0aab62
0aab50  movbz r12,0x1cc7
0aab54  movbz r13,0x1cc8
0aab58  calls 0x09853e
0aab5c  cmpb RL4,0xe2c0
0aab60  jmpr cc_NC,0x0aab6e
0aab62  LAB_0aab62: movbz r4,0x18bb
0aab66  mov 0xca2c,r4
0aab6a  bset 0xfd2a.0xd
0aab6c  jmpr cc_UC,0x0aabd0
0aab6e  LAB_0aab6e: movb RL4,0xe0ed
0aab72  cmpb RL4,0x18be
0aab76  jmpr cc_NC,0x0aabd0
0aab78  movb RL5,0xe2c0
0aab7c  cmpb RL5,0x1cc7
0aab80  jmpr cc_NC,0x0aabd0
0aab82  movbz r12,0x18bc
0aab86  movbz r13,0x18bf
0aab8a  calls 0x09853e
0aab8e  cmpb RL4,0xe0ed
0aab92  jmpr cc_C,0x0aaba6
0aab94  movbz r12,0x1cc6
0aab98  movbz r13,0x1cc8
0aab9c  calls 0x09853e
0aaba0  cmpb RL4,0xe2c0
0aaba4  jmpr cc_NC,0x0aabb2
0aaba6  LAB_0aaba6: movbz r4,0x18bd
0aabaa  mov 0xca2c,r4
0aabae  bclr 0xfd2a.0xd
0aabb0  jmpr cc_UC,0x0aabd0
0aabb2  LAB_0aabb2: movb RL4,0xe0ed
0aabb6  cmpb RL4,0x18bc
0aabba  jmpr cc_NC,0x0aabd0
0aabbc  movb RL5,0xe2c0
0aabc0  cmpb RL5,0x1cc6
0aabc4  jmpr cc_NC,0x0aabd0
0aabc6  movbz r4,0x18bb
0aabca  mov 0xca2c,r4
0aabce  bset 0xfd2a.0xd
0aabd0  LAB_0aabd0: jb 0xfd2a.0xd,0x0aabea
0aabd4  movb RL7,0xe0ed
0aabd8  movb RL4,0x18c1
0aabdc  movb 0xe0ee,RL4
0aabe0  movb RL5,0x18c3
0aabe4  movb 0xe0ef,RL5
0aabe8  jmpr cc_UC,0x0aac12
0aabea  LAB_0aabea: mov r12,#0x5ea6
0aabee  movbz r13,0xe0ed
0aabf2  calls 0x0979ca
0aabf6  movbz r13,RL4
0aabf8  movbz r12,0xe0ed
0aabfc  calls 0x098bdc
0aac00  movb RL7,RL4
0aac02  movb RL4,0x18c0
0aac06  movb 0xe0ee,RL4
0aac0a  movb RL5,0x18c2
0aac0e  movb 0xe0ef,RL5
0aac12  LAB_0aac12: cmpb RL7,#0x0
0aac14  jmpr cc_ULE,0x0aac7c
0aac16  mov r12,#0x1741
0aac1a  mov r13,#0x3d
0aac1e  movbz r14,0xe382
0aac22  calls 0x0973ea
0aac26  mov r12,#0x30fa
0aac2a  mov r13,#0x3d
0aac2e  calls 0x0975ec
0aac32  movbz r13,RL4
0aac34  movbz r12,RL7
0aac36  calls 0x098bdc
0aac3a  movb RL7,RL4
0aac3c  jnb 0xfd2a.0xd,0x0aac54
0aac40  mov r12,#0x30ea
0aac44  mov r13,#0x3d
0aac48  calls 0x0975ec
0aac4c  movb RL6,RL4
0aac4e  addb RL6,#0x80
0aac52  jmpr cc_UC,0x0aac66
0aac54  LAB_0aac54: mov r12,#0x30f2
0aac58  mov r13,#0x3d
0aac5c  calls 0x0975ec
0aac60  movb RL6,RL4
0aac62  addb RL6,#0x80
0aac66  LAB_0aac66: movbz r12,RL7
0aac68  movbs r13,RL6
0aac6a  calls 0x098516
0aac6e  movb RL7,RL4
0aac70  jmpr cc_UC,0x0aac7c
0aac72  LAB_0aac72: movb RL4,0xe0e5
0aac76  movb 0xe0ed,RL4
0aac7a  movb RL7,RL4
0aac7c  LAB_0aac7c: movb RL4,0x2247
0aac80  cmpb RL4,#0x0
0aac82  jmpr cc_EQ,0x0aacb2
0aac84  cmpb RL7,#0x0
0aac86  jmpr cc_EQ,0x0aacb2
0aac88  cmpb RL7,0xe0ef
0aac8c  jmpr cc_UGT,0x0aac9a
0aac8e  movb RL5,0xe0ef
0aac92  movb 0xe0ec,RL5
0aac96  bset 0xfd2a.0xc
0aac98  jmpr cc_UC,0x0aacc4
0aac9a  LAB_0aac9a: bclr 0xfd2a.0xc
0aac9c  cmpb RL7,0xe0ee
0aaca0  jmpr cc_ULE,0x0aacac
0aaca2  movb RL4,0xe0ee
0aaca6  movb 0xe0ec,RL4
0aacaa  jmpr cc_UC,0x0aacc4
0aacac  LAB_0aacac: movb 0xe0ec,RL7
0aacb0  jmpr cc_UC,0x0aacc4
0aacb2  LAB_0aacb2: movb 0xe0ec,RL7
0aacb6  movb RL4,0xe0ec
0aacba  cmpb RL4,#0x0
0aacbc  jmpr cc_NE,0x0aacc2
0aacbe  bset 0xfd2a.0xc
0aacc0  jmpr cc_UC,0x0aacc4
0aacc2  LAB_0aacc2: bclr 0xfd2a.0xc
0aacc4  LAB_0aacc4: mov r4,0xca2c
0aacc8  mov r5,#0x0
0aacca  mov 0xf7a0,r4
0aacce  mov 0xf7a2,r5
0aacd2  sub r4,0xf7a4
0aacd6  subc r5,0xf7a6
0aacda  jmpr cc_EQ,0x0aad58
0aacdc  mov r4,0xf7a0
0aace0  mov r5,0xf7a2
0aace4  sub r4,#0xb8d8
0aace8  subc r5,#0x5
0aacea  jmpr cc_ULE,0x0aacfa
0aacec  mov r4,#0xb8d8
0aacf0  mov r5,#0x5
0aacf2  mov 0xf7a0,r4
0aacf6  mov 0xf7a2,r5
0aacfa  LAB_0aacfa: mov r4,0xf7a0
0aacfe  mov r5,0xf7a2
0aad02  sub r4,#0x6
0aad04  subc r5,#0x0
0aad06  jmpr cc_NC,0x0aad12
0aad08  mov r4,#0x6
0aad0a  mov 0xf7a0,r4
0aad0e  mov 0xf7a2,0xff1c
0aad12  LAB_0aad12: bset 0xfd94.0xd
0aad14  mov r4,0xf7a0
0aad18  mov 0xfe0c,#0x5
0aad1c  mov 0xfe0e,#0xb8d8
0aad20  divlu r4
0aad22  mov r4,0xfe0e
0aad26  mov r5,0xfe0e
0aad2a  sub r5,#0x1
0aad2c  mov 0xf7a8,r5
0aad30  movbz r2,0xe0ec
0aad34  shl r2,#0x8
0aad36  mulu r5,r2
0aad38  mov r5,0xfe0c
0aad3c  mov r4,0xfe0e
0aad40  mov 0xf7aa,0xfe0c
0aad44  bclr 0xfd94.0xd
0aad46  mov r4,0xf7a0
0aad4a  mov r5,0xf7a2
0aad4e  mov 0xf7a4,r4
0aad52  mov 0xf7a6,r5
0aad56  jmpr cc_UC,0x0aad70
0aad58  LAB_0aad58: mov r4,0xf7a8
0aad5c  movbz r2,0xe0ec
0aad60  shl r2,#0x8
0aad62  mulu r4,r2
0aad64  mov r5,0xfe0c
0aad68  mov r4,0xfe0e
0aad6c  mov 0xf7aa,0xfe0c
0aad70  LAB_0aad70: mov r6,[r0+]
0aad72  mov r7,[r0+]
0aad74  mov r9,[r0+]
0aad76  rets
*/
