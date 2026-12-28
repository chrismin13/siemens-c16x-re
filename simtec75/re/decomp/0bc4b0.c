// cam_adapt @ 0bc4b0  (1490 bytes)

/* tasks 0x7C/0x7D steady-state hold-duty adaptation in state 2: resets on |tgt_vel| > 700FA (2) or
   |err_int +0x9c| >= 70520 (2.0 degCA*s); requires dwell [+0x90]=91B84*75B42/3E, filters err after
   7018E (80%), steps 3 tiers 7051A (4.0/1.25/0.50 degCA) and updates hold offset +0x98 via
   91B90/91BA4/76DE9/76DE4 */

void cam_adapt(ushort param_1)

{
  ushort *puVar1;
  short sVar2;
  byte *pbVar3;
  short sVar4;
  undefined1 uVar5;
  char cVar6;
  byte bVar7;
  ushort uVar8;
  ushort uVar9;
  undefined2 uVar10;
  ushort uVar11;
  short sVar12;
  ushort uVar13;
  
  sVar4 = v_cam_struct_ptr;
  sVar12 = v_cam_param_ptr;
  uVar13 = 0;
  uVar5 = 0;
  uVar11 = v_cam_struct_ptr + 0xa4;
  if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') {
    if ((v_cam_ctrl_state == 2) &&
       ((v_oil_temp <= c_cam_adapt_oil_max || (c_cam_adapt_rpm_min <= v_rpm32)))) {
      *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 1;
    }
  }
  else if ((v_cam_ctrl_state != 2) ||
          ((c_cam_adapt_oil_max < v_oil_temp && (v_rpm32 < c_cam_adapt_rpm_min)))) {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xa0U & 0x3fff) + 0x70000) = 1;
    *(undefined1 *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) = 1;
    *(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000) = 0xffff;
    *(undefined1 *)((uint3)(uVar11 & 0x3fff) + 0x70000) = 0;
  }
  if (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) == '\0') goto LAB_0bca64;
  if (*(char *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) == '\0') {
    uVar11 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x3aU & 0x3fff) + 0x70000));
    if (((uVar11 <= c_cam_jitter_cnt_lim._1_1_) ||
        (*(short *)((uint3)(sVar4 + 0x38U & 0x3fff) + 0x70000) == 0)) &&
       ((*(char *)((uint3)(sVar4 + 0xa3U & 0x3fff) + 0x70000) != '\0' ||
        ((DAT_00fd24 & 0x1000) == 0)))) {
      if (*(short *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) < 0) {
        uVar11 = -*(short *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000);
      }
      else {
        uVar11 = *(ushort *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000);
      }
      if ((uVar11 < c_cam_adapt_err_int_max) ||
         (cVar6 = lib_step1d_u8_x8(0x9b9c,v_oil_temp), cVar6 == '\0')) goto LAB_0bc58a;
    }
    *(undefined1 *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) = 1;
  }
LAB_0bc58a:
  if (((*(char *)((uint3)(sVar12 + 0xdU & 0x3fff) + 0x70000) == '\0') ||
      (*(char *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0x70000) != '\0')) ||
     (bVar7 = lib_sub_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                              0x70000),
                             *(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0x3fff
                                      ) + 0x70000)),
     bVar7 <= *(byte *)((uint3)(sVar12 + 4U & 0x3fff) + 0x70000))) {
    *(undefined1 *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) = 1;
    *(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = 0;
LAB_0bc6bc:
    *(short *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000) = v_cam_tick_10ms;
  }
  else if (*(char *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) == '\0') {
    cVar6 = lib_step1d_u8_x8(0x9b9c,v_oil_temp);
    if ((cVar6 != '\0') &&
       (uVar11 = v_cam_tick_10ms - *(short *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000),
       0x13 < uVar11)) {
      uVar10 = lib_mul_s16_u16_sat(*(undefined2 *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000),uVar11
                                  );
      uVar10 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000),uVar10);
      *(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) = uVar10;
      goto LAB_0bc6bc;
    }
  }
  else if (*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) != '\0') {
    *(undefined1 *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x9aU & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar4 + 0x8eU & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(sVar4 + 0xa5U & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(sVar4 + 0xa2U & 0x3fff) + 0x70000) = 0xff;
    *(undefined2 *)((uint3)(sVar4 + 0x92U & 0x3fff) + 0x70000) = 0xffff;
    *(short *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000) = v_cam_tick_10ms;
    uVar13 = lib_map2d_u16_x8y8(0x9b84,v_rpm32,v_oil_temp);
    if (sVar12 == -0x2afc) {
      uVar10 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000));
      lib_axis_set_a_u8(0xf0e,0x1c,uVar10);
      uVar5 = lib_split1d_u8(0x1b42,0x1d);
    }
    if (sVar12 == -0x29c8) {
      uVar10 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000));
      lib_axis_set_a_u8(0xf09,0x1c,uVar10);
      uVar5 = lib_split1d_u8(0x1b3e,0x1d);
    }
    uVar10 = lib_mul_u16_u8_shr8(uVar13,uVar5);
    *(undefined2 *)((uint3)(sVar4 + 0x90U & 0x3fff) + 0x70000) = uVar10;
  }
  if ((*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) == '\0') &&
     (uVar11 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(sVar4 + 0x90U & 0x3fff) + 0x70000),
                                   c_cam_adapt_filt_start_fac),
     uVar11 <= *(ushort *)((uint3)(sVar4 + 0x8eU & 0x3fff) + 0x70000))) {
    uVar10 = lib_lerp_s16(*(undefined2 *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000),
                          *(short *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000) << 7,
                          (ushort)c_cam_adapt_pt1_k << 8);
    *(undefined2 *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) = uVar10;
  }
  else {
    *(short *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) =
         *(short *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000) << 7;
  }
  if ((*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) == '\0') &&
     (*(ushort *)((uint3)(sVar4 + 0x90U & 0x3fff) + 0x70000) <=
      *(ushort *)((uint3)((ushort)(sVar4 + 0x8e) & 0x3fff) + 0x70000))) {
    uVar11 = sVar4 + 0xa5;
    if (*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) < 2) {
      sVar2 = *(short *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000);
      while (((sVar2 == 0 &&
              (uVar8 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000),0),
              uVar8 <= *(ushort *)
                        ((uint3)*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) * 2 + 0x7051a))) &&
             (*(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
                   *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01',
             *(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) < 2))) {
        sVar2 = *(short *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000);
      }
    }
    uVar8 = sVar4 + 0x9a;
    *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000) = 0;
    uVar9 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000));
    if (((*(ushort *)((uint3)*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) * 2 + 0x7051a) < uVar9)
        && ((*(short *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) < 0 ||
            (-1 < *(short *)((uint3)(sVar4 + 0x96U & 0x3fff) + 0x70000))))) &&
       ((-1 < *(short *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) ||
        (*(short *)((uint3)(sVar4 + 0x96U & 0x3fff) + 0x70000) < 0)))) {
      if (*(short *)((uint3)(sVar4 + 0x36U & 0x3fff) + 0x70000) == 3) {
        lib_axis_set_a_u16(0x6c4,0x1d,*(short *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000) + 0xa0);
        bVar7 = lib_split1d_u8(*(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000),
                               *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0x70000));
        pbVar3 = (byte *)(sVar4 + 0xa2);
        if (bVar7 == *pbVar3 || bVar7 < *pbVar3) {
          if (*(byte *)((uint3)(sVar12 + 4U & 0x3fff) + 0x70000) <
              *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
            if (*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000) < 0) {
              sVar12 = -*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            else {
              sVar12 = *(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            uVar10 = lib_map2d_u16_x8y8(0x9b90,sVar12,v_oil_temp);
            uVar10 = lib_add_u16_s16_sat_s16
                               (uVar10,*(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000));
            *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = uVar10;
          }
          else {
            if (*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000) < 0) {
              sVar12 = -*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            else {
              sVar12 = *(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            uVar10 = lib_map2d_u16_x8y8(0x9b90,sVar12,v_oil_temp);
            uVar10 = lib_sub_s16_u16_sat_s16
                               (*(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000),uVar10);
            *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = uVar10;
          }
          *(undefined1 *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) = 0;
        }
        else {
          *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) =
               *(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) + '\x01';
        }
      }
      else if (*(short *)((uint3)(sVar4 + 0x38U & 0x3fff) + 0x70000) == 0) {
        if (*(byte *)((uint3)(sVar12 + 4U & 0x3fff) + 0x70000) <
            *(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000)) {
          if (sVar12 == -0x2afc) {
            uVar13 = (ushort)bRam071516;
          }
          if (sVar12 == -0x29c8) {
            uVar13 = (ushort)bRam07164b;
          }
          if (uVar13 <= (ushort)(v_cam_tick_10ms -
                                *(short *)((uint3)(sVar4 + 0x92U & 0x3fff) + 0x70000))) {
            if (*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000) < 0) {
              sVar12 = -*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            else {
              sVar12 = *(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            uVar10 = lib_map2d_u16_x8y8(0x9b90,sVar12,v_oil_temp);
            uVar10 = lib_add_u16_s16_sat_s16
                               (uVar10,*(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000));
            *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = uVar10;
            goto LAB_0bc9f6;
          }
        }
        else {
          if (sVar12 == -0x2afc) {
            uVar13 = (ushort)bRam071517;
          }
          if (sVar12 == -0x29c8) {
            uVar13 = (ushort)bRam07164a;
          }
          if (uVar13 <= (ushort)(v_cam_tick_10ms -
                                *(short *)((uint3)(sVar4 + 0x92U & 0x3fff) + 0x70000))) {
            if (*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000) < 0) {
              sVar12 = -*(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            else {
              sVar12 = *(short *)((uint3)(sVar4 + 0x42U & 0x3fff) + 0x70000);
            }
            uVar10 = lib_map2d_u16_x8y8(0x9b90,sVar12,v_oil_temp);
            uVar10 = lib_sub_s16_u16_sat_s16
                               (*(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000),uVar10);
            *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = uVar10;
LAB_0bc9f6:
            *(short *)((uint3)(sVar4 + 0x92U & 0x3fff) + 0x70000) = v_cam_tick_10ms;
          }
        }
      }
    }
    else {
      if (((*(byte *)((uint3)(uVar11 & 0x3fff) + 0x70000) < 2) &&
          ((*(short *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) < 0 ||
           (-1 < *(short *)((uint3)(sVar4 + 0x96U & 0x3fff) + 0x70000))))) &&
         ((0 < *(short *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000) ||
          (*(short *)((uint3)(sVar4 + 0x96U & 0x3fff) + 0x70000) < 0)))) {
        *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar11 & 0x3fff) + 0x70000) + '\x01';
      }
      else {
        *(undefined1 *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) = 0;
        *(undefined1 *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) = 1;
        *(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) = 0;
        *(short *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000) = v_cam_tick_10ms;
      }
      if (*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) == '\0') {
LAB_0bc872:
        *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000) =
             *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000);
      }
      else {
        uVar10 = lib_map2d_u16_x8y8(0x9b84,v_rpm32,v_oil_temp);
        uVar11 = lib_mul_u16_shr8_sat(uVar10,(ushort)c_cam_adapt_err_scale << 2);
        puVar1 = (ushort *)(sVar4 + 0x8e);
        if (uVar11 != *puVar1 && *puVar1 <= uVar11) goto LAB_0bc872;
        uVar11 = sVar4 + 0x98;
        if (*(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) < 0) {
          sVar12 = lib_map1d_u16_x8(0x9ba4,v_oil_temp);
          uVar10 = lib_sub_sat_s16(*(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000),
                                   sVar12 + -0x8000);
          *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000) = uVar10;
        }
        else {
          sVar12 = lib_map1d_u16_x8(0x9ba4,v_oil_temp);
          uVar10 = lib_add_sat_s16(*(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0x70000),
                                   sVar12 + -0x8000);
          *(undefined2 *)((uint3)(uVar8 & 0x3fff) + 0x70000) = uVar10;
        }
      }
      *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = 0;
    }
  }
  if (*(char *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) == '\0') {
    uVar11 = sVar4 + 0x8e;
    if ((*(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) <
         *(short *)((uint3)((ushort)(sVar4 + 0x90) & 0x3fff) + 0x70000) +
         (ushort)c_cam_adapt_cnt_lim) &&
       ((uVar13 = lib_abs_s16(*(undefined2 *)((uint3)(sVar4 + 0x3cU & 0x3fff) + 0x70000)),
        uVar13 <= (byte)c_cam_adapt_err_lim ||
        (*(ushort *)((uint3)(uVar11 & 0x3fff) + 0x70000) < *(ushort *)(sVar4 + 0x90))))) {
      *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar11 & 0x3fff) + 0x70000) + 1;
    }
    else {
      *(undefined1 *)((uint3)(sVar4 + 0xa1U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar4 + 0x98U & 0x3fff) + 0x70000) = 0;
      *(undefined1 *)((uint3)(sVar4 + 0xa0U & 0x3fff) + 0x70000) = 1;
      *(undefined2 *)((uint3)(sVar4 + 0x9cU & 0x3fff) + 0x70000) = 0;
      *(short *)((uint3)(sVar4 + 0x94U & 0x3fff) + 0x70000) = v_cam_tick_10ms;
    }
  }
LAB_0bca64:
  *(undefined2 *)((uint3)(sVar4 + 0x96U & 0x3fff) + 0x70000) =
       *(undefined2 *)((uint3)(sVar4 + 0x9eU & 0x3fff) + 0x70000);
  *(byte *)((uint3)(sVar4 + 0xa3U & 0x3fff) + 0x70000) = ((byte)(DAT_00fd24 >> 8) & 0x10) >> 4;
  return;
}


/* ---- disassembly ----
0bc4b0  mov [-r0],r9
0bc4b2  mov [-r0],r8
0bc4b4  mov [-r0],r7
0bc4b6  mov [-r0],r6
0bc4b8  mov [-r0],r12
0bc4ba  mov r7,#0x0
0bc4bc  movb RL6,#0x0
0bc4be  mov r9,0xd676
0bc4c2  mov r8,0xd674
0bc4c6  mov r13,r9
0bc4c8  add r13,#0xa4
0bc4cc  movb RL1,[r13]
0bc4ce  jmpr cc_NE,0x0bc4f2
0bc4d0  mov r14,0xd3ea
0bc4d4  cmp r14,#0x2
0bc4d6  jmpr cc_NE,0x0bc52e
0bc4d8  movb RL1,0xcb19
0bc4dc  cmpb RL1,0x3c7
0bc4e0  jmpr cc_ULE,0x0bc4ec
0bc4e2  movb RL2,0xcada
0bc4e6  cmpb RL2,0x24c
0bc4ea  jmpr cc_C,0x0bc52e
0bc4ec  LAB_0bc4ec: movb RL1,#0x1
0bc4ee  movb [r13],RL1
0bc4f0  jmpr cc_UC,0x0bc52e
0bc4f2  LAB_0bc4f2: mov r12,0xd3ea
0bc4f6  cmp r12,#0x2
0bc4f8  jmpr cc_NE,0x0bc50e
0bc4fa  movb RL1,0xcb19
0bc4fe  cmpb RL1,0x3c7
0bc502  jmpr cc_ULE,0x0bc52e
0bc504  movb RL2,0xcada
0bc508  cmpb RL2,0x24c
0bc50c  jmpr cc_NC,0x0bc52e
0bc50e  LAB_0bc50e: movb RL1,#0x1
0bc510  movb [r9+#0xa0],RL1
0bc514  movb [r9+#0xa1],RL1
0bc518  mov r12,#0x0
0bc51a  mov [r9+#0x9c],r12
0bc51e  mov [r9+#0x98],r12
0bc522  mov r14,#0xffff
0bc526  mov [r9+#0x94],r14
0bc52a  movb RL2,#0x0
0bc52c  movb [r13],RL2
0bc52e  LAB_0bc52e: movb RL1,[r13]
0bc530  jmpa cc_EQ,0x0bca64
0bc534  movb RL1,[r9+#0xa1]
0bc538  jmpr cc_NE,0x0bc58a
0bc53a  mov r12,[r9+#0x3a]
0bc53e  calls 0x0a4d24
0bc542  movbz r12,0xfa
0bc546  cmp r4,r12
0bc548  jmpr cc_ULE,0x0bc550
0bc54a  mov r12,[r9+#0x38]
0bc54e  jmpr cc_NE,0x0bc584
0bc550  LAB_0bc550: movb RL1,[r9+#0xa3]
0bc554  jmpr cc_NE,0x0bc55a
0bc556  jb 0xfd24.0xc,0x0bc584
0bc55a  LAB_0bc55a: mov r12,[r9+#0x9c]
0bc55e  cmp r12,#0x0
0bc560  jmpr cc_SGE,0x0bc56a
0bc562  mov r12,[r9+#0x9c]
0bc566  neg r12
0bc568  jmpr cc_UC,0x0bc56e
0bc56a  LAB_0bc56a: mov r12,[r9+#0x9c]
0bc56e  LAB_0bc56e: cmp r12,0x520
0bc572  jmpr cc_C,0x0bc58a
0bc574  mov r12,#0x9b9c
0bc578  movbz r13,0xcb19
0bc57c  calls 0x0a3fdc
0bc580  cmpb RL4,#0x0
0bc582  jmpr cc_EQ,0x0bc58a
0bc584  LAB_0bc584: movb RL1,#0x1
0bc586  movb [r9+#0xa1],RL1
0bc58a  LAB_0bc58a: movb RL1,[r8+#0xd]
0bc58e  jmpa cc_EQ,0x0bc6ac
0bc592  movb RL1,[r9+#0xd8]
0bc596  jmpa cc_NE,0x0bc6ac
0bc59a  mov r12,[r0]
0bc59c  mov r13,[r12]
0bc59e  movb RL1,[r13]
0bc5a0  movbz r12,RL1
0bc5a2  mov r13,[r0]
0bc5a4  mov r14,[r13+#0x2]
0bc5a8  movb RL1,[r14]
0bc5aa  movbz r13,RL1
0bc5ac  calls 0x0a4e94
0bc5b0  movb RL1,[r8+#0x4]
0bc5b4  cmpb RL4,RL1
0bc5b6  jmpa cc_ULE,0x0bc6ac
0bc5ba  movb RL1,[r9+#0xa1]
0bc5be  jmpa cc_EQ,0x0bc670
0bc5c2  mov r12,r9
0bc5c4  add r12,#0xa0
0bc5c8  movb RL1,[r12]
0bc5ca  jmpa cc_EQ,0x0bc6c4
0bc5ce  movb RL7,#0x0
0bc5d0  movb [r12],RL7
0bc5d2  mov r12,#0x0
0bc5d4  mov [r9+#0x9a],r12
0bc5d8  mov [r9+#0x98],r12
0bc5dc  mov [r9+#0x8e],r12
0bc5e0  movb [r9+#0xa5],RL7
0bc5e4  movb RL1,#0xff
0bc5e8  movb [r9+#0xa2],RL1
0bc5ec  mov r13,#0xffff
0bc5f0  mov [r9+#0x92],r13
0bc5f4  mov r14,0xd67a
0bc5f8  mov [r9+#0x94],r14
0bc5fc  mov r12,#0x9b84
0bc600  movbz r13,0xcada
0bc604  movbz r14,0xcb19
0bc608  calls 0x0a3b5c
0bc60c  mov r7,r4
0bc60e  cmp r8,#0xd504
0bc612  jmpr cc_NE,0x0bc638
0bc614  mov r12,[r9+#0x3c]
0bc618  calls 0x0a4d24
0bc61c  mov r14,r4
0bc61e  mov r12,#0xf0e
0bc622  mov r13,#0x1c
0bc626  calls 0x0a3002
0bc62a  mov r12,#0x1b42
0bc62e  mov r13,#0x1d
0bc632  calls 0x0a3168
0bc636  movb RL6,RL4
0bc638  LAB_0bc638: cmp r8,#0xd638
0bc63c  jmpr cc_NE,0x0bc662
0bc63e  mov r12,[r9+#0x3c]
0bc642  calls 0x0a4d24
0bc646  mov r14,r4
0bc648  mov r12,#0xf09
0bc64c  mov r13,#0x1c
0bc650  calls 0x0a3002
0bc654  mov r12,#0x1b3e
0bc658  mov r13,#0x1d
0bc65c  calls 0x0a3168
0bc660  movb RL6,RL4
0bc662  LAB_0bc662: mov r12,r7
0bc664  movbz r13,RL6
0bc666  calls 0x0a4b1a
0bc66a  mov [r9+#0x90],r4
0bc66e  jmpr cc_UC,0x0bc6c4
0bc670  LAB_0bc670: mov r12,#0x9b9c
0bc674  movbz r13,0xcb19
0bc678  calls 0x0a3fdc
0bc67c  cmpb RL4,#0x0
0bc67e  jmpr cc_EQ,0x0bc6c4
0bc680  mov r6,[r9+#0x94]
0bc684  mov r12,0xd67a
0bc688  sub r12,r6
0bc68a  cmp r12,#0x14
0bc68e  jmpr cc_C,0x0bc6c4
0bc690  mov r6,r12
0bc692  mov r12,[r9+#0x3c]
0bc696  mov r13,r6
0bc698  calls 0x0a49da
0bc69c  mov r13,r4
0bc69e  mov r12,[r9+#0x9c]
0bc6a2  calls 0x0a4270
0bc6a6  mov [r9+#0x9c],r4
0bc6aa  jmpr cc_UC,0x0bc6bc
0bc6ac  LAB_0bc6ac: movb RL6,#0x1
0bc6ae  movb [r9+#0xa0],RL6
0bc6b2  mov r12,#0x0
0bc6b4  mov [r9+#0x9c],r12
0bc6b8  mov [r9+#0x98],r12
0bc6bc  LAB_0bc6bc: mov r6,0xd67a
0bc6c0  mov [r9+#0x94],r6
0bc6c4  LAB_0bc6c4: movb RL6,[r9+#0xa0]
0bc6c8  jmpr cc_NE,0x0bc6f8
0bc6ca  mov r12,[r9+#0x90]
0bc6ce  movbz r13,0x18e
0bc6d2  calls 0x0a4b1a
0bc6d6  mov r6,[r9+#0x8e]
0bc6da  cmp r4,r6
0bc6dc  jmpr cc_UGT,0x0bc6f8
0bc6de  mov r12,[r9+#0x9e]
0bc6e2  mov r13,[r9+#0x3c]
0bc6e6  shl r13,#0x7
0bc6e8  movbz r14,0x12a
0bc6ec  shl r14,#0x8
0bc6ee  calls 0x0a4352
0bc6f2  mov [r9+#0x9e],r4
0bc6f6  jmpr cc_UC,0x0bc702
0bc6f8  LAB_0bc6f8: mov r6,[r9+#0x3c]
0bc6fc  shl r6,#0x7
0bc6fe  mov [r9+#0x9e],r6
0bc702  LAB_0bc702: movb RL6,[r9+#0xa0]
0bc706  jmpa cc_NE,0x0bc9fe
0bc70a  mov r14,r9
0bc70c  add r14,#0x8e
0bc710  mov r6,[r14]
0bc712  mov r12,[r9+#0x90]
0bc716  cmp r6,r12
0bc718  jmpa cc_C,0x0bc9fe
0bc71c  mov r6,r9
0bc71e  add r6,#0xa5
0bc722  movb RL1,[r6]
0bc724  cmpb RL1,#0x1
0bc726  jmpr cc_UGT,0x0bc760
0bc728  mov r12,r9
0bc72a  add r12,#0x98
0bc72e  mov r13,[r12]
0bc730  jmpr cc_NE,0x0bc760
0bc732  LAB_0bc732: mov [-r0],r14
0bc734  mov [-r0],r12
0bc736  mov r12,[r9+#0x9e]
0bc73a  calls 0x0a4d24
0bc73e  movb RL1,[r6]
0bc740  movbz r12,RL1
0bc742  shl r12,#0x1
0bc744  mov r13,[r12+#0x51a]
0bc748  mov r12,[r0+]
0bc74a  mov r14,[r0+]
0bc74c  cmp r4,r13
0bc74e  jmpr cc_UGT,0x0bc760
0bc750  movb RL1,[r6]
0bc752  addb RL1,#0x1
0bc754  movb [r6],RL1
0bc756  movb RL1,[r6]
0bc758  cmpb RL1,#0x1
0bc75a  jmpr cc_UGT,0x0bc760
0bc75c  mov r13,[r12]
0bc75e  jmpr cc_EQ,0x0bc732
0bc760  LAB_0bc760: mov r12,#0x0
0bc762  mov r13,r9
0bc764  add r13,#0x9a
0bc768  mov [r13],r12
0bc76a  mov [-r0],r14
0bc76c  mov [-r0],r13
0bc76e  mov r12,[r9+#0x9e]
0bc772  calls 0x0a4d24
0bc776  movb RL1,[r6]
0bc778  movbz r12,RL1
0bc77a  shl r12,#0x1
0bc77c  mov r12,[r12+#0x51a]
0bc780  mov r13,[r0+]
0bc782  mov r14,[r0+]
0bc784  cmp r4,r12
0bc786  jmpr cc_ULE,0x0bc7ac
0bc788  mov r12,[r9+#0x9e]
0bc78c  cmp r12,#0x0
0bc78e  jmpr cc_SLT,0x0bc798
0bc790  mov r12,[r9+#0x96]
0bc794  cmp r12,#0x0
0bc796  jmpr cc_SLT,0x0bc7ac
0bc798  LAB_0bc798: mov r12,[r9+#0x9e]
0bc79c  cmp r12,#0x0
0bc79e  jmpa cc_SGE,0x0bc882
0bc7a2  mov r12,[r9+#0x96]
0bc7a6  cmp r12,#0x0
0bc7a8  jmpa cc_SLT,0x0bc882
0bc7ac  LAB_0bc7ac: movb RL7,[r6]
0bc7ae  cmpb RL7,#0x2
0bc7b0  jmpr cc_NC,0x0bc7d2
0bc7b2  mov r8,[r9+#0x9e]
0bc7b6  cmp r8,#0x0
0bc7b8  jmpr cc_SLT,0x0bc7c2
0bc7ba  mov r8,[r9+#0x96]
0bc7be  cmp r8,#0x0
0bc7c0  jmpr cc_SLT,0x0bc7d2
0bc7c2  LAB_0bc7c2: mov r8,[r9+#0x9e]
0bc7c6  cmp r8,#0x0
0bc7c8  jmpr cc_SGT,0x0bc7ee
0bc7ca  mov r8,[r9+#0x96]
0bc7ce  cmp r8,#0x0
0bc7d0  jmpr cc_SLT,0x0bc7ee
0bc7d2  LAB_0bc7d2: movb RL6,#0x0
0bc7d4  movb [r9+#0xa1],RL6
0bc7d8  movb RL7,#0x1
0bc7da  movb [r9+#0xa0],RL7
0bc7de  mov r8,#0x0
0bc7e0  mov [r9+#0x9c],r8
0bc7e4  mov r12,0xd67a
0bc7e8  mov [r9+#0x94],r12
0bc7ec  jmpr cc_UC,0x0bc7f4
0bc7ee  LAB_0bc7ee: movb RL7,[r6]
0bc7f0  addb RL7,#0x1
0bc7f2  movb [r6],RL7
0bc7f4  LAB_0bc7f4: movb RL6,[r9+#0xa0]
0bc7f8  jmpa cc_EQ,0x0bc872
0bc7fc  mov r8,r14
0bc7fe  mov r6,r13
0bc800  mov r12,#0x9b84
0bc804  movbz r13,0xcada
0bc808  movbz r14,0xcb19
0bc80c  calls 0x0a3b5c
0bc810  mov r12,r4
0bc812  movbz r13,0x16c
0bc816  shl r13,#0x2
0bc818  calls 0x0a4b02
0bc81c  mov r14,r8
0bc81e  mov r1,r14
0bc820  mov r13,r6
0bc822  cmp r4,[r1]
0bc824  jmpr cc_UGT,0x0bc872
0bc826  mov r12,r9
0bc828  add r12,#0x98
0bc82c  mov r8,[r12]
0bc82e  cmp r8,#0x0
0bc830  jmpr cc_SLT,0x0bc852
0bc832  mov r8,r13
0bc834  mov r6,r12
0bc836  mov r12,#0x9ba4
0bc83a  movbz r13,0xcb19
0bc83e  calls 0x0a35ae
0bc842  mov r13,r4
0bc844  add r13,#0x8000
0bc848  mov r12,[r6]
0bc84a  calls 0x0a4270
0bc84e  mov [r8],r4
0bc850  jmpr cc_UC,0x0bc878
0bc852  LAB_0bc852: mov r8,r13
0bc854  mov r6,r12
0bc856  mov r12,#0x9ba4
0bc85a  movbz r13,0xcb19
0bc85e  calls 0x0a35ae
0bc862  mov r13,r4
0bc864  add r13,#0x8000
0bc868  mov r12,[r6]
0bc86a  calls 0x0a4e2a
0bc86e  mov [r8],r4
0bc870  jmpr cc_UC,0x0bc878
0bc872  LAB_0bc872: mov r8,[r9+#0x98]
0bc876  mov [r13],r8
0bc878  LAB_0bc878: mov r8,#0x0
0bc87a  mov [r9+#0x98],r8
0bc87e  jmpa cc_UC,0x0bc9fe
0bc882  LAB_0bc882: mov r6,[r9+#0x36]
0bc886  cmp r6,#0x3
0bc888  jmpa cc_NE,0x0bc936
0bc88c  mov r12,#0x6c4
0bc890  mov r13,#0x1d
0bc894  mov r14,[r9+#0x3c]
0bc898  add r14,#0xa0
0bc89c  calls 0x0a30b6
0bc8a0  mov r6,[r0]
0bc8a2  add r6,#0x4
0bc8a4  mov r12,[r6+]
0bc8a6  mov r13,[r6]
0bc8a8  calls 0x0a3168
0bc8ac  mov r6,r9
0bc8ae  add r6,#0xa2
0bc8b2  mov r1,r6
0bc8b4  cmpb RL4,[r1]
0bc8b6  jmpa cc_UGT,0x0bc92c
0bc8ba  movb RL7,[r9+#0x12]
0bc8be  movb RL1,[r8+#0x4]
0bc8c2  cmpb RL7,RL1
0bc8c4  jmpr cc_ULE,0x0bc8f6
0bc8c6  mov r12,#0x9b90
0bc8ca  mov r8,[r9+#0x42]
0bc8ce  cmp r8,#0x0
0bc8d0  jmpr cc_SGE,0x0bc8da
0bc8d2  mov r13,[r9+#0x42]
0bc8d6  neg r13
0bc8d8  jmpr cc_UC,0x0bc8de
0bc8da  LAB_0bc8da: mov r13,[r9+#0x42]
0bc8de  LAB_0bc8de: movbz r14,0xcb19
0bc8e2  calls 0x0a3b5c
0bc8e6  mov r12,r4
0bc8e8  mov r13,[r9+#0x98]
0bc8ec  calls 0x0a4280
0bc8f0  mov [r9+#0x98],r4
0bc8f4  jmpr cc_UC,0x0bc924
0bc8f6  LAB_0bc8f6: mov r12,#0x9b90
0bc8fa  mov r8,[r9+#0x42]
0bc8fe  cmp r8,#0x0
0bc900  jmpr cc_SGE,0x0bc90a
0bc902  mov r13,[r9+#0x42]
0bc906  neg r13
0bc908  jmpr cc_UC,0x0bc90e
0bc90a  LAB_0bc90a: mov r13,[r9+#0x42]
0bc90e  LAB_0bc90e: movbz r14,0xcb19
0bc912  calls 0x0a3b5c
0bc916  mov r13,r4
0bc918  mov r12,[r9+#0x98]
0bc91c  calls 0x0a4e3a
0bc920  mov [r9+#0x98],r4
0bc924  LAB_0bc924: movb RL7,#0x0
0bc926  movb [r6],RL7
0bc928  jmpa cc_UC,0x0bc9fe
0bc92c  LAB_0bc92c: movb RL7,[r6]
0bc92e  addb RL7,#0x1
0bc930  movb [r6],RL7
0bc932  jmpa cc_UC,0x0bc9fe
0bc936  LAB_0bc936: mov r6,[r9+#0x38]
0bc93a  jmpa cc_NE,0x0bc9fe
0bc93e  movb RL6,[r9+#0x12]
0bc942  movb RL1,[r8+#0x4]
0bc946  cmpb RL6,RL1
0bc948  jmpr cc_ULE,0x0bc9a2
0bc94a  cmp r8,#0xd504
0bc94e  jmpr cc_NE,0x0bc956
0bc950  movb RL6,[r8+#0x12]
0bc954  movbz r7,RL6
0bc956  LAB_0bc956: cmp r8,#0xd638
0bc95a  jmpr cc_NE,0x0bc962
0bc95c  movb RL6,[r8+#0x13]
0bc960  movbz r7,RL6
0bc962  LAB_0bc962: mov r8,[r9+#0x92]
0bc966  mov r6,0xd67a
0bc96a  sub r6,r8
0bc96c  cmp r6,r7
0bc96e  jmpa cc_C,0x0bc9fe
0bc972  mov r12,#0x9b90
0bc976  mov r8,[r9+#0x42]
0bc97a  cmp r8,#0x0
0bc97c  jmpr cc_SGE,0x0bc986
0bc97e  mov r13,[r9+#0x42]
0bc982  neg r13
0bc984  jmpr cc_UC,0x0bc98a
0bc986  LAB_0bc986: mov r13,[r9+#0x42]
0bc98a  LAB_0bc98a: movbz r14,0xcb19
0bc98e  calls 0x0a3b5c
0bc992  mov r12,r4
0bc994  mov r13,[r9+#0x98]
0bc998  calls 0x0a4280
0bc99c  mov [r9+#0x98],r4
0bc9a0  jmpr cc_UC,0x0bc9f6
0bc9a2  LAB_0bc9a2: cmp r8,#0xd504
0bc9a6  jmpr cc_NE,0x0bc9ae
0bc9a8  movb RL6,[r8+#0x13]
0bc9ac  movbz r7,RL6
0bc9ae  LAB_0bc9ae: cmp r8,#0xd638
0bc9b2  jmpr cc_NE,0x0bc9ba
0bc9b4  movb RL6,[r8+#0x12]
0bc9b8  movbz r7,RL6
0bc9ba  LAB_0bc9ba: mov r8,[r9+#0x92]
0bc9be  mov r6,0xd67a
0bc9c2  sub r6,r8
0bc9c4  cmp r6,r7
0bc9c6  jmpr cc_C,0x0bc9fe
0bc9c8  mov r12,#0x9b90
0bc9cc  mov r8,[r9+#0x42]
0bc9d0  cmp r8,#0x0
0bc9d2  jmpr cc_SGE,0x0bc9dc
0bc9d4  mov r13,[r9+#0x42]
0bc9d8  neg r13
0bc9da  jmpr cc_UC,0x0bc9e0
0bc9dc  LAB_0bc9dc: mov r13,[r9+#0x42]
0bc9e0  LAB_0bc9e0: movbz r14,0xcb19
0bc9e4  calls 0x0a3b5c
0bc9e8  mov r13,r4
0bc9ea  mov r12,[r9+#0x98]
0bc9ee  calls 0x0a4e3a
0bc9f2  mov [r9+#0x98],r4
0bc9f6  LAB_0bc9f6: mov r8,0xd67a
0bc9fa  mov [r9+#0x92],r8
0bc9fe  LAB_0bc9fe: movb RL6,[r9+#0xa0]
0bca02  jmpr cc_NE,0x0bca64
0bca04  mov r12,r9
0bca06  add r12,#0x8e
0bca0a  mov r8,[r12]
0bca0c  mov r13,r9
0bca0e  add r13,#0x90
0bca12  mov r6,[r13]
0bca14  movbz r7,0x14c
0bca18  add r6,r7
0bca1a  cmp r8,r6
0bca1c  jmpr cc_NC,0x0bca3e
0bca1e  mov r8,r12
0bca20  mov r6,r13
0bca22  mov r12,[r9+#0x3c]
0bca26  calls 0x0a4d24
0bca2a  movbz r7,0xf5
0bca2e  mov r13,r6
0bca30  mov r12,r8
0bca32  cmp r4,r7
0bca34  jmpr cc_ULE,0x0bca5e
0bca36  mov r8,[r12]
0bca38  mov r1,r13
0bca3a  cmp r8,[r1]
0bca3c  jmpr cc_C,0x0bca5e
0bca3e  LAB_0bca3e: movb RL6,#0x0
0bca40  movb [r9+#0xa1],RL6
0bca44  mov r8,#0x0
0bca46  mov [r9+#0x98],r8
0bca4a  movb RL7,#0x1
0bca4c  movb [r9+#0xa0],RL7
0bca50  mov [r9+#0x9c],r8
0bca54  mov r12,0xd67a
0bca58  mov [r9+#0x94],r12
0bca5c  jmpr cc_UC,0x0bca64
0bca5e  LAB_0bca5e: mov r8,[r12]
0bca60  add r8,#0x1
0bca62  mov [r12],r8
0bca64  LAB_0bca64: mov r8,[r9+#0x9e]
0bca68  mov [r9+#0x96],r8
0bca6c  movb RL6,#0x0
0bca6e  bmov r6.0x0,0xfd24.0xc
0bca72  movb [r9+#0xa3],RL6
0bca76  add r0,#0x2
0bca78  mov r6,[r0+]
0bca7a  mov r7,[r0+]
0bca7c  mov r8,[r0+]
0bca7e  mov r9,[r0+]
0bca80  rets
*/
