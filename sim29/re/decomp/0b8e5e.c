// cam_adapt @ 0b8e5e  (1210 bytes)

/* Closed-loop hold-duty adaptation step (param block 0x92E9E in / 0x92EA6 ex; S75 twin 0bc4b0) */

void cam_adapt(ushort param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  ushort uVar6;
  byte bVar7;
  ushort uVar8;
  undefined2 uVar9;
  ushort uVar10;
  
  uVar10 = 0;
  sVar3 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  uVar8 = sVar3 + 0xbc;
  if (*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == '\0') {
    sVar1 = v_cam_ctrl_state;
    if ((sVar1 == 2) &&
       ((bVar7 = DAT_00e2d4, bVar7 <= c_cam_adapt_oil_max ||
        (bVar7 = v_rpm_u8, c_cam_adapt_rpm_thr <= bVar7)))) {
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 1;
    }
  }
  else {
    sVar1 = v_cam_ctrl_state;
    if ((sVar1 != 2) ||
       ((bVar7 = DAT_00e2d4, c_cam_adapt_oil_max < bVar7 &&
        (bVar7 = v_rpm_u8, bVar7 < c_cam_adapt_rpm_thr)))) {
      *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 1;
      *(undefined1 *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) = 1;
      *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = 0xffff;
      *(undefined1 *)((uint3)(uVar8 & 0x3fff) + 0xf0000) = 0;
    }
  }
  if ((sVar2 == -0x3394) && (uVar6 = v_cam_flags_b, (uVar6 & 0x4000) == 0)) {
    uVar10 = 1;
  }
  if ((sVar2 == -0x327e) && (uVar6 = v_cam_flags_b, (uVar6 & 0x8000) == 0)) {
    uVar10 = 1;
  }
  if ((*(char *)((uint3)(uVar8 & 0x3fff) + 0xf0000) == '\0') || (uVar10 == 0)) goto LAB_0b92fc;
  if (*(char *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) == '\0') {
    uVar8 = lib_abs_s16(*(undefined2 *)((uint3)(sVar3 + 0x36U & 0x3fff) + 0xf0000));
    if (((uVar8 <= c_cam_adapt_step_max) ||
        (*(short *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) == 0)) &&
       ((*(char *)((uint3)(sVar3 + 0xbbU & 0x3fff) + 0xf0000) != '\0' ||
        (uVar8 = DAT_00fd78, (uVar8 & 8) == 0)))) {
      uVar8 = sVar3 + 0xb6;
      if (*(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000) < 0) {
        uVar8 = -*(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
      }
      else {
        uVar8 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000);
      }
      if ((uVar8 < DAT_0f1848) || (DAT_0f2250 == '\0')) goto LAB_0b8f5c;
    }
    *(undefined1 *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) = 1;
  }
LAB_0b8f5c:
  if (((((*(char *)((uint3)(sVar2 + 0xdU & 0x3fff) + 0xf0000) == '\0') ||
        (uVar8 = lib_abs_s16(*(undefined2 *)((uint3)(sVar3 + 0x38U & 0x3fff) + 0xf0000)),
        DAT_0f1855 < uVar8)) || (*(char *)((uint3)(sVar3 + 0xe6U & 0x3fff) + 0xf0000) != '\0')) ||
      (bVar7 = lib_sub_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                               0xf0000),
                              *(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) &
                                       0x3fff) + 0xf0000)),
      bVar7 <= *(byte *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000))) ||
     ((DAT_0f2228 != '\0' && (uVar8 = v_cam_flags_b, (uVar8 & 0x1000) != 0)))) {
    *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 1;
    *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
    uVar9 = v_cam_tick_10ms;
    *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = uVar9;
  }
  else if (*(char *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) == '\0') {
    *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 1;
    *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
    if ((DAT_0f2250 != '\0') &&
       (sVar1 = v_cam_tick_10ms, 0x13 < (ushort)(sVar1 - *(short *)(sVar3 + 0xae)))) {
      sVar1 = v_cam_tick_10ms;
      uVar9 = lib_mul_s16_u16_sat(*(undefined2 *)((uint3)(sVar3 + 0x38U & 0x3fff) + 0xf0000),
                                  sVar1 - *(short *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000));
      uVar9 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000),uVar9);
      *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = uVar9;
      uVar9 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = uVar9;
    }
  }
  else if (*(char *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) != '\0') {
    *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xb4U & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xaaU & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(sVar3 + 0xacU & 0x3fff) + 0xf0000) = 0xffff;
    uVar9 = v_cam_tick_10ms;
    *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = uVar9;
  }
  uVar4 = v_rpm_u8;
  uVar5 = DAT_00e2d4;
  uVar9 = lib_map2d_u16_x8y8(0x6eae,uVar4,uVar5);
  DAT_00cb60 = uVar9;
  if ((*(char *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) == '\0') &&
     (uVar8 = DAT_00cb60, uVar8 <= *(ushort *)((uint3)(sVar3 + 0xaaU & 0x3fff) + 0xf0000))) {
    bVar7 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000),
                           *(undefined1 *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000));
    if ((bVar7 < 3) ||
       ((short)(*(ushort *)((uint3)(sVar3 + 0x38U & 0x3fff) + 0xf0000) ^
               *(ushort *)((uint3)(sVar3 + 0xb0U & 0x3fff) + 0xf0000)) < 0)) {
      *(undefined2 *)((uint3)(sVar3 + 0xb4U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 1;
      *(undefined1 *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = 0;
      uVar9 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = uVar9;
    }
    else if (*(short *)((uint3)(sVar3 + 0x32U & 0x3fff) + 0xf0000) == 3) {
      lib_axis_set_a_u16(0xf10,0x3d,*(short *)((uint3)(sVar3 + 0x38U & 0x3fff) + 0xf0000) + 0xa0);
      bVar7 = lib_split1d_u8(*(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000));
      if (*(byte *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0xf0000) < bVar7) {
        *(char *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0xf0000) + '\x01';
      }
      else {
        if (*(byte *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000) <
            *(byte *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000)) {
          if (*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
            uVar8 = -*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          else {
            uVar8 = *(ushort *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          uVar4 = DAT_00e2d4;
          uVar9 = lib_map2d_u16_x8y8(0x6eba,uVar8 & 0xff,uVar4);
          uVar9 = lib_add_u16_s16_sat_s16
                            (uVar9,*(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = uVar9;
        }
        else {
          if (*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
            uVar8 = -*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          else {
            uVar8 = *(ushort *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          uVar4 = DAT_00e2d4;
          uVar9 = lib_map2d_u16_x8y8(0x6eba,uVar8 & 0xff,uVar4);
          uVar9 = lib_sub_s16_u16_sat_s16
                            (*(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000),uVar9);
          *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = uVar9;
        }
        *(undefined1 *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0xf0000) = 0;
      }
    }
    else if (*(short *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) == 0) {
      if (*(byte *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000) <
          *(byte *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000)) {
        if (sVar2 == -0x3394) {
          uVar10 = (ushort)bRam0f0c7e;
        }
        if (sVar2 == -0x327e) {
          uVar10 = (ushort)bRam0f0d95;
        }
        sVar2 = v_cam_tick_10ms;
        if (uVar10 <= (ushort)(sVar2 - *(short *)(sVar3 + 0xac))) {
          if (*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
            uVar8 = -*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          else {
            uVar8 = *(ushort *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          uVar4 = DAT_00e2d4;
          uVar9 = lib_map2d_u16_x8y8(0x6eba,uVar8 & 0xff,uVar4);
          uVar9 = lib_add_u16_s16_sat_s16
                            (uVar9,*(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000));
          *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = uVar9;
          uVar9 = v_cam_tick_10ms;
          *(undefined2 *)((uint3)(sVar3 + 0xacU & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      else {
        if (sVar2 == -0x3394) {
          uVar10 = (ushort)bRam0f0c7f;
        }
        if (sVar2 == -0x327e) {
          uVar10 = (ushort)bRam0f0d94;
        }
        sVar2 = v_cam_tick_10ms;
        if (uVar10 <= (ushort)(sVar2 - *(short *)(sVar3 + 0xac))) {
          if (*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000) < 0) {
            uVar8 = -*(short *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          else {
            uVar8 = *(ushort *)((uint3)(sVar3 + 0x3eU & 0x3fff) + 0xf0000);
          }
          uVar4 = DAT_00e2d4;
          uVar9 = lib_map2d_u16_x8y8(0x6eba,uVar8 & 0xff,uVar4);
          uVar9 = lib_sub_s16_u16_sat_s16
                            (*(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000),uVar9);
          *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = uVar9;
          uVar9 = v_cam_tick_10ms;
          *(undefined2 *)((uint3)(sVar3 + 0xacU & 0x3fff) + 0xf0000) = uVar9;
        }
      }
    }
  }
  if (*(char *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) == '\0') {
    uVar4 = v_rpm_u8;
    uVar10 = lib_map1d_u8_x8(0x6ec6,uVar4);
    sVar2 = DAT_00cb60;
    uVar8 = sVar3 + 0xaa;
    if (*(ushort *)((uint3)(uVar8 & 0x3fff) + 0xf0000) < (uVar10 & 0xff) + sVar2) {
      *(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000) =
           *(short *)((uint3)(uVar8 & 0x3fff) + 0xf0000) + 1;
    }
    else {
      *(undefined1 *)((uint3)(sVar3 + 0xb9U & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar3 + 0xb2U & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar3 + 0xb8U & 0x3fff) + 0xf0000) = 1;
      *(undefined2 *)((uint3)(sVar3 + 0xb6U & 0x3fff) + 0xf0000) = 0;
      uVar9 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar3 + 0xaeU & 0x3fff) + 0xf0000) = uVar9;
    }
  }
LAB_0b92fc:
  *(undefined2 *)((uint3)(sVar3 + 0xb0U & 0x3fff) + 0xf0000) =
       *(undefined2 *)((uint3)(sVar3 + 0x38U & 0x3fff) + 0xf0000);
  uVar8 = DAT_00fd78;
  *(char *)((uint3)(sVar3 + 0xbbU & 0x3fff) + 0xf0000) = (char)((uVar8 & 8) >> 3);
  return;
}


/* ---- disassembly ----
0b8e5e  mov [-r0],r9
0b8e60  mov [-r0],r8
0b8e62  mov [-r0],r7
0b8e64  mov [-r0],r6
0b8e66  mov r6,r12
0b8e68  mov r7,#0x0
0b8e6a  mov r8,0xcdac
0b8e6e  mov r9,0xcdaa
0b8e72  mov r1,r8
0b8e74  add r1,#0xbc
0b8e78  movb RL4,[r1]
0b8e7a  cmpb RL4,#0x0
0b8e7c  jmpr cc_NE,0x0b8ea0
0b8e7e  mov r4,0xcb58
0b8e82  cmp r4,#0x2
0b8e84  jmpr cc_NE,0x0b8edc
0b8e86  movb RL4,0xe2d4
0b8e8a  cmpb RL4,0x2023
0b8e8e  jmpr cc_ULE,0x0b8e9a
0b8e90  movb RL5,0xe2c0
0b8e94  cmpb RL5,0x1c85
0b8e98  jmpr cc_C,0x0b8edc
0b8e9a  LAB_0b8e9a: movb RL4,#0x1
0b8e9c  movb [r1],RL4
0b8e9e  jmpr cc_UC,0x0b8edc
0b8ea0  LAB_0b8ea0: mov r4,0xcb58
0b8ea4  cmp r4,#0x2
0b8ea6  jmpr cc_NE,0x0b8ebc
0b8ea8  movb RL4,0xe2d4
0b8eac  cmpb RL4,0x2023
0b8eb0  jmpr cc_ULE,0x0b8edc
0b8eb2  movb RL5,0xe2c0
0b8eb6  cmpb RL5,0x1c85
0b8eba  jmpr cc_NC,0x0b8edc
0b8ebc  LAB_0b8ebc: movb RL4,#0x1
0b8ebe  movb [r8+#0xb8],RL4
0b8ec2  movb [r8+#0xb9],RL4
0b8ec6  mov r4,#0x0
0b8ec8  mov [r8+#0xb6],r4
0b8ecc  mov [r8+#0xb2],r4
0b8ed0  mov r4,#0xffff
0b8ed4  mov [r8+#0xae],r4
0b8ed8  movb RL4,#0x0
0b8eda  movb [r1],RL4
0b8edc  LAB_0b8edc: cmp r9,#0xcc6c
0b8ee0  jmpr cc_NE,0x0b8ee8
0b8ee2  jb 0xfd42.0xe,0x0b8ee8
0b8ee6  mov r7,#0x1
0b8ee8  LAB_0b8ee8: cmp r9,#0xcd82
0b8eec  jmpr cc_NE,0x0b8ef4
0b8eee  jb 0xfd42.0xf,0x0b8ef4
0b8ef2  mov r7,#0x1
0b8ef4  LAB_0b8ef4: movb RL4,[r1]
0b8ef6  cmpb RL4,#0x0
0b8ef8  jmpa cc_EQ,0x0b92fc
0b8efc  cmp r7,#0x0
0b8efe  jmpa cc_EQ,0x0b92fc
0b8f02  mov r4,r8
0b8f04  add r4,#0xb9
0b8f08  movb RL5,[r4]
0b8f0a  cmpb RL5,#0x0
0b8f0c  jmpr cc_NE,0x0b8f5c
0b8f0e  mov r12,[r8+#0x36]
0b8f12  calls 0x098f44
0b8f16  movbz r5,0x185a
0b8f1a  cmp r4,r5
0b8f1c  jmpr cc_ULE,0x0b8f26
0b8f1e  mov r4,[r8+#0x34]
0b8f22  cmp r4,#0x0
0b8f24  jmpr cc_NE,0x0b8f56
0b8f26  LAB_0b8f26: movb RL4,[r8+#0xbb]
0b8f2a  cmpb RL4,#0x0
0b8f2c  jmpr cc_NE,0x0b8f32
0b8f2e  jb 0xfd78.0x3,0x0b8f56
0b8f32  LAB_0b8f32: mov r1,r8
0b8f34  add r1,#0xb6
0b8f38  mov r4,[r1]
0b8f3a  cmp r4,#0x0
0b8f3c  jmpr cc_SGE,0x0b8f46
0b8f3e  jmpr cc_UC,0x0b8f40
0b8f40  LAB_0b8f40: mov r4,[r1]
0b8f42  neg r4
0b8f44  jmpr cc_UC,0x0b8f48
0b8f46  LAB_0b8f46: mov r4,[r1]
0b8f48  LAB_0b8f48: cmp r4,0x1848
0b8f4c  jmpr cc_C,0x0b8f5c
0b8f4e  movb RL4,0x2250
0b8f52  cmpb RL4,#0x0
0b8f54  jmpr cc_EQ,0x0b8f5c
0b8f56  LAB_0b8f56: movb RL4,#0x1
0b8f58  movb [r8+#0xb9],RL4
0b8f5c  LAB_0b8f5c: movb RL4,[r9+#0xd]
0b8f60  cmpb RL4,#0x0
0b8f62  jmpr cc_EQ,0x0b9040
0b8f64  mov r4,r8
0b8f66  add r4,#0x38
0b8f6a  mov r12,[r4]
0b8f6c  calls 0x098f44
0b8f70  movbz r5,0x1855
0b8f74  cmp r4,r5
0b8f76  jmpr cc_UGT,0x0b9040
0b8f78  movb RL4,[r8+#0xe6]
0b8f7c  cmpb RL4,#0x0
0b8f7e  jmpr cc_NE,0x0b9040
0b8f80  mov r4,[r6]
0b8f82  movb RL5,[r4]
0b8f84  movbz r12,RL5
0b8f86  mov r4,[r6+#0x2]
0b8f8a  movb RL5,[r4]
0b8f8c  movbz r13,RL5
0b8f8e  calls 0x099064
0b8f92  movb RL5,[r9+#0x4]
0b8f96  cmpb RL5,RL4
0b8f98  jmpr cc_NC,0x0b9040
0b8f9a  movb RL4,0x2228
0b8f9e  cmpb RL4,#0x0
0b8fa0  jmpr cc_EQ,0x0b8fa6
0b8fa2  jb 0xfd42.0xc,0x0b9040
0b8fa6  LAB_0b8fa6: movb RL4,[r8+#0xb9]
0b8faa  cmpb RL4,#0x0
0b8fac  jmpr cc_EQ,0x0b8fe8
0b8fae  mov r1,r8
0b8fb0  add r1,#0xb8
0b8fb4  movb RL4,[r1]
0b8fb6  cmpb RL4,#0x0
0b8fb8  jmpr cc_EQ,0x0b9058
0b8fba  movb RL4,#0x0
0b8fbc  movb [r1],RL4
0b8fbe  mov r4,#0x0
0b8fc0  mov [r8+#0xb6],r4
0b8fc4  movb [r8+#0xba],RL4
0b8fc8  movbs r4,RL4
0b8fca  mov [r8+#0xb4],r4
0b8fce  mov [r8+#0xb2],r4
0b8fd2  mov [r8+#0xaa],r4
0b8fd6  mov r4,#0xffff
0b8fda  mov [r8+#0xac],r4
0b8fde  mov r4,0xcdae
0b8fe2  mov [r8+#0xae],r4
0b8fe6  jmpr cc_UC,0x0b9058
0b8fe8  LAB_0b8fe8: movb RL4,#0x1
0b8fea  movb [r8+#0xb8],RL4
0b8fee  mov r4,#0x0
0b8ff0  mov [r8+#0xb2],r4
0b8ff4  movb RL4,0x2250
0b8ff8  cmpb RL4,#0x0
0b8ffa  jmpr cc_EQ,0x0b9058
0b8ffc  mov r2,r8
0b8ffe  add r2,#0xae
0b9002  mov r4,0xcdae
0b9006  sub r4,[r2]
0b9008  cmp r4,#0x14
0b900c  jmpr cc_C,0x0b9058
0b900e  mov r12,[r8+#0x38]
0b9012  mov r4,[r8+#0xae]
0b9016  mov r13,0xcdae
0b901a  sub r13,r4
0b901c  calls 0x098c28
0b9020  mov r13,r4
0b9022  mov r4,r8
0b9024  add r4,#0xb6
0b9028  mov r12,[r4]
0b902a  calls 0x0984b2
0b902e  mov r5,r8
0b9030  add r5,#0xb6
0b9034  mov [r5],r4
0b9036  mov r4,0xcdae
0b903a  mov [r8+#0xae],r4
0b903e  jmpr cc_UC,0x0b9058
0b9040  LAB_0b9040: movb RL4,#0x1
0b9042  movb [r8+#0xb8],RL4
0b9046  mov r4,#0x0
0b9048  mov [r8+#0xb6],r4
0b904c  mov [r8+#0xb2],r4
0b9050  mov r4,0xcdae
0b9054  mov [r8+#0xae],r4
0b9058  LAB_0b9058: mov r12,#0x6eae
0b905c  movbz r13,0xe2c0
0b9060  movbz r14,0xe2d4
0b9064  calls 0x097e3e
0b9068  mov 0xcb60,r4
0b906c  mov r5,r8
0b906e  add r5,#0xb8
0b9072  movb RL4,[r5]
0b9074  cmpb RL4,#0x0
0b9076  jmpa cc_NE,0x0b92ae
0b907a  mov r4,[r8+#0xaa]
0b907e  cmp r4,0xcb60
0b9082  jmpa cc_C,0x0b92ae
0b9086  mov r4,r8
0b9088  add r4,#0x14
0b908c  movb RL5,[r4]
0b908e  movbz r12,RL5
0b9090  mov r4,r9
0b9092  add r4,#0x4
0b9094  movb RL5,[r4]
0b9096  movbz r13,RL5
0b9098  calls 0x0990e2
0b909c  cmpb RL4,#0x2
0b909e  jmpr cc_ULE,0x0b90b6
0b90a0  mov r4,r8
0b90a2  add r4,#0x38
0b90a6  mov r5,[r4]
0b90a8  shr r5,#0xf
0b90aa  mov r4,[r8+#0xb0]
0b90ae  shr r4,#0xf
0b90b0  xor r5,r4
0b90b2  cmp r5,#0x0
0b90b4  jmpr cc_EQ,0x0b90e2
0b90b6  LAB_0b90b6: mov r1,r8
0b90b8  add r1,#0xb2
0b90bc  mov r4,[r1]
0b90be  mov [r8+#0xb4],r4
0b90c2  movb RL4,#0x1
0b90c4  movb [r8+#0xb8],RL4
0b90c8  movb RL4,#0x0
0b90ca  movb [r8+#0xb9],RL4
0b90ce  mov r4,#0x0
0b90d0  mov [r1],r4
0b90d2  mov [r8+#0xb6],r4
0b90d6  mov r4,0xcdae
0b90da  mov [r8+#0xae],r4
0b90de  jmpa cc_UC,0x0b92ae
0b90e2  LAB_0b90e2: mov r4,[r8+#0x32]
0b90e6  cmp r4,#0x3
0b90e8  jmpr cc_NE,0x0b91ba
0b90ea  mov r12,#0xf10
0b90ee  mov r13,#0x3d
0b90f2  mov r14,[r8+#0x38]
0b90f6  add r14,#0xa0
0b90fa  calls 0x09749e
0b90fe  mov r12,[r6+#0x4]
0b9102  mov r13,[r6+#0x6]
0b9106  calls 0x0975ec
0b910a  mov r5,r8
0b910c  add r5,#0xba
0b9110  movb RL3,[r5]
0b9112  cmpb RL3,RL4
0b9114  jmpr cc_C,0x0b91aa
0b9116  movb RL4,[r8+#0x14]
0b911a  movb RL5,[r9+#0x4]
0b911e  cmpb RL4,RL5
0b9120  jmpr cc_ULE,0x0b9162
0b9122  mov r12,#0x6eba
0b9126  mov r4,r8
0b9128  add r4,#0x3e
0b912c  mov r5,[r4]
0b912e  cmp r5,#0x0
0b9130  jmpr cc_SGE,0x0b913c
0b9132  jmpr cc_UC,0x0b9134
0b9134  LAB_0b9134: mov r4,[r8+#0x3e]
0b9138  neg r4
0b913a  jmpr cc_UC,0x0b9140
0b913c  LAB_0b913c: mov r4,[r8+#0x3e]
0b9140  LAB_0b9140: movbz r13,RL4
0b9142  movbz r14,0xe2d4
0b9146  calls 0x097e3e
0b914a  mov r12,r4
0b914c  mov r4,r8
0b914e  add r4,#0xb2
0b9152  mov r13,[r4]
0b9154  calls 0x098570
0b9158  mov r5,r8
0b915a  add r5,#0xb2
0b915e  mov [r5],r4
0b9160  jmpr cc_UC,0x0b91a0
0b9162  LAB_0b9162: mov r12,#0x6eba
0b9166  mov r4,r8
0b9168  add r4,#0x3e
0b916c  mov r5,[r4]
0b916e  cmp r5,#0x0
0b9170  jmpr cc_SGE,0x0b917c
0b9172  jmpr cc_UC,0x0b9174
0b9174  LAB_0b9174: mov r4,[r8+#0x3e]
0b9178  neg r4
0b917a  jmpr cc_UC,0x0b9180
0b917c  LAB_0b917c: mov r4,[r8+#0x3e]
0b9180  LAB_0b9180: movbz r13,RL4
0b9182  movbz r14,0xe2d4
0b9186  calls 0x097e3e
0b918a  mov r13,r4
0b918c  mov r4,r8
0b918e  add r4,#0xb2
0b9192  mov r12,[r4]
0b9194  calls 0x09910c
0b9198  mov r5,r8
0b919a  add r5,#0xb2
0b919e  mov [r5],r4
0b91a0  LAB_0b91a0: movb RL4,#0x0
0b91a2  movb [r8+#0xba],RL4
0b91a6  jmpa cc_UC,0x0b92ae
0b91aa  LAB_0b91aa: mov r4,r8
0b91ac  add r4,#0xba
0b91b0  movb RL5,[r4]
0b91b2  addb RL5,#0x1
0b91b4  movb [r4],RL5
0b91b6  jmpa cc_UC,0x0b92ae
0b91ba  LAB_0b91ba: mov r4,[r8+#0x34]
0b91be  cmp r4,#0x0
0b91c0  jmpa cc_NE,0x0b92ae
0b91c4  movb RL4,[r8+#0x14]
0b91c8  movb RL5,[r9+#0x4]
0b91cc  cmpb RL4,RL5
0b91ce  jmpr cc_ULE,0x0b9240
0b91d0  cmp r9,#0xcc6c
0b91d4  jmpr cc_NE,0x0b91dc
0b91d6  movb RL4,[r9+#0x12]
0b91da  movbz r7,RL4
0b91dc  LAB_0b91dc: cmp r9,#0xcd82
0b91e0  jmpr cc_NE,0x0b91e8
0b91e2  movb RL4,[r9+#0x13]
0b91e6  movbz r7,RL4
0b91e8  LAB_0b91e8: mov r2,r8
0b91ea  add r2,#0xac
0b91ee  mov r4,0xcdae
0b91f2  sub r4,[r2]
0b91f4  cmp r4,r7
0b91f6  jmpr cc_C,0x0b92ae
0b91f8  mov r12,#0x6eba
0b91fc  mov r4,r8
0b91fe  add r4,#0x3e
0b9202  mov r5,[r4]
0b9204  cmp r5,#0x0
0b9206  jmpr cc_SGE,0x0b9212
0b9208  jmpr cc_UC,0x0b920a
0b920a  LAB_0b920a: mov r4,[r8+#0x3e]
0b920e  neg r4
0b9210  jmpr cc_UC,0x0b9216
0b9212  LAB_0b9212: mov r4,[r8+#0x3e]
0b9216  LAB_0b9216: movbz r13,RL4
0b9218  movbz r14,0xe2d4
0b921c  calls 0x097e3e
0b9220  mov r12,r4
0b9222  mov r4,r8
0b9224  add r4,#0xb2
0b9228  mov r13,[r4]
0b922a  calls 0x098570
0b922e  mov r5,r8
0b9230  add r5,#0xb2
0b9234  mov [r5],r4
0b9236  mov r4,0xcdae
0b923a  mov [r8+#0xac],r4
0b923e  jmpr cc_UC,0x0b92ae
0b9240  LAB_0b9240: cmp r9,#0xcc6c
0b9244  jmpr cc_NE,0x0b924c
0b9246  movb RL4,[r9+#0x13]
0b924a  movbz r7,RL4
0b924c  LAB_0b924c: cmp r9,#0xcd82
0b9250  jmpr cc_NE,0x0b9258
0b9252  movb RL4,[r9+#0x12]
0b9256  movbz r7,RL4
0b9258  LAB_0b9258: mov r2,r8
0b925a  add r2,#0xac
0b925e  mov r4,0xcdae
0b9262  sub r4,[r2]
0b9264  cmp r4,r7
0b9266  jmpr cc_C,0x0b92ae
0b9268  mov r12,#0x6eba
0b926c  mov r4,r8
0b926e  add r4,#0x3e
0b9272  mov r5,[r4]
0b9274  cmp r5,#0x0
0b9276  jmpr cc_SGE,0x0b9282
0b9278  jmpr cc_UC,0x0b927a
0b927a  LAB_0b927a: mov r4,[r8+#0x3e]
0b927e  neg r4
0b9280  jmpr cc_UC,0x0b9286
0b9282  LAB_0b9282: mov r4,[r8+#0x3e]
0b9286  LAB_0b9286: movbz r13,RL4
0b9288  movbz r14,0xe2d4
0b928c  calls 0x097e3e
0b9290  mov r13,r4
0b9292  mov r4,r8
0b9294  add r4,#0xb2
0b9298  mov r12,[r4]
0b929a  calls 0x09910c
0b929e  mov r5,r8
0b92a0  add r5,#0xb2
0b92a4  mov [r5],r4
0b92a6  mov r4,0xcdae
0b92aa  mov [r8+#0xac],r4
0b92ae  LAB_0b92ae: movb RL4,[r8+#0xb8]
0b92b2  cmpb RL4,#0x0
0b92b4  jmpr cc_NE,0x0b92fc
0b92b6  mov r12,#0x6ec6
0b92ba  movbz r13,0xe2c0
0b92be  calls 0x0979ca
0b92c2  movbz r4,RL4
0b92c4  add r4,0xcb60
0b92c8  mov r1,r8
0b92ca  add r1,#0xaa
0b92ce  mov r5,[r1]
0b92d0  cmp r5,r4
0b92d2  jmpr cc_C,0x0b92f6
0b92d4  movb RL4,#0x0
0b92d6  movb [r8+#0xb9],RL4
0b92da  mov r4,#0x0
0b92dc  mov [r8+#0xb2],r4
0b92e0  movb RL4,#0x1
0b92e2  movb [r8+#0xb8],RL4
0b92e6  mov r4,#0x0
0b92e8  mov [r8+#0xb6],r4
0b92ec  mov r4,0xcdae
0b92f0  mov [r8+#0xae],r4
0b92f4  jmpr cc_UC,0x0b92fc
0b92f6  LAB_0b92f6: mov r4,[r1]
0b92f8  add r4,#0x1
0b92fa  mov [r1],r4
0b92fc  LAB_0b92fc: mov r4,[r8+#0x38]
0b9300  mov [r8+#0xb0],r4
0b9304  movb RL4,#0x0
0b9306  bmov r4.0x0,0xfd78.0x3
0b930a  movb [r8+#0xbb],RL4
0b930e  mov r6,[r0+]
0b9310  mov r7,[r0+]
0b9312  mov r8,[r0+]
0b9314  mov r9,[r0+]
0b9316  rets
*/
