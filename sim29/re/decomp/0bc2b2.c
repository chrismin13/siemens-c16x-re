// cam_pwm_output @ 0bc2b2  (900 bytes)

/* Computes closed-loop / park-hold / dither solenoid PWM duty and writes PW2 (intake) / PW3
   (exhaust) shadow regs (0x92F7C/0x92F8E; S75 twin 0c02a2) */

void cam_pwm_output(ushort param_1)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined2 uVar7;
  short sVar8;
  
  sVar4 = v_cam_struct_ptr;
  sVar8 = v_cam_param_ptr;
  sVar2 = v_cam_param_ptr;
  if ((sVar2 == -0x3394) && (uVar3 = v_cam_flags_b, (uVar3 & 0x4000) == 0)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  sVar2 = v_cam_param_ptr;
  if ((sVar2 == -0x327e) && (uVar3 = v_cam_flags_b, (uVar3 & 0x8000) == 0)) {
    bVar1 = true;
  }
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x100) != 0) {
    return;
  }
  sVar2 = v_cam_ctrl_state;
  if (sVar2 == 0) {
    return;
  }
  if (!bVar1) {
    return;
  }
  if (sVar2 == 2) {
    uVar3 = v_cam_flags_a;
    if (((uVar3 & 0x80) == 0) ||
       (bVar6 = lib_sub_sat_u8(*(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                + 0xf0000),
                               *(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) &
                                        0x3fff) + 0xf0000)),
       bVar6 < *(byte *)((uint3)(sVar8 + 4U & 0x3fff) + 0xf0000))) {
      if (sVar8 == -0x3394) {
        *(ushort *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0c80 << 8;
      }
      if (sVar8 == -0x327e) {
        *(ushort *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0d97 << 8;
      }
    }
    else {
      bVar1 = sVar8 == -0x3394;
      if ((sVar8 == -0x327e) &&
         ((uVar3 = v_cam_flags_b, (uVar3 & 0x2000) == 0 ||
          (uVar3 = v_cam_flags_a, (uVar3 & 0x100) == 0)))) {
        bVar1 = true;
      }
      if (bVar1) {
        uVar5 = v_cam_oil_temp;
        lib_axis_set_a_u8(0x1678,0x3d,uVar5);
        uVar5 = v_ubatt;
        lib_axis_set_b_u8((short)&c_wdm_qa_tq_step,0x3d,uVar5);
        sVar8 = *(short *)((uint3)(*(short *)((uint3)(sVar4 + 0xbeU & 0x3fff) + 0xf0000) +
                                   (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0xf0000);
        uVar7 = lib_split2d_u16((short)&DAT_0f1f44,0x3e);
        uVar7 = lib_add_u16_s16_sat_u16
                          (uVar7,*(undefined2 *)((uint3)(sVar4 + 0xb2U & 0x3fff) + 0xf0000));
        uVar7 = lib_add_u16_s16_sat_u16
                          (uVar7,(short)*(char *)((uint3)(*(ushort *)
                                                           ((uint3)(param_1 + 8 & 0x3fff) + 0xf0000)
                                                         & 0x3fff) + 0xf0000) << 8);
        uVar7 = lib_add_u16_s16_sat_u16(uVar7,sVar8 + -0x8000);
        *(undefined2 *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) = uVar7;
        *(undefined2 *)((uint3)(sVar4 + 0xd4U & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000);
        *(short *)((uint3)(sVar4 + 0xd6U & 0x3fff) + 0xf0000) = sVar8;
      }
    }
  }
  else if (*(char *)((uint3)(sVar4 + 0xe9U & 0x3fff) + 0xf0000) == '\0') {
    if (sVar8 == -0x3394) {
      *(ushort *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0c80 << 8;
    }
    if (sVar8 == -0x327e) {
      *(ushort *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bRam0f0d97 << 8;
    }
  }
  else {
    *(undefined2 *)((uint3)(sVar4 + 0xd2U & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(sVar4 + 0xeaU & 0x3fff) + 0xf0000);
  }
  if (sVar4 == -0x3482) {
    sVar8 = v_cam_pwm_freq_a;
    sVar2 = DAT_00fb62;
    if (sVar8 == sVar2) {
      sVar8 = DAT_00cc50;
      sVar2 = DAT_00fb64;
      if (sVar8 == sVar2) {
        if (DAT_00f5a8 == '\0') {
          if (DAT_00f5ab == '\0') {
            sVar8 = DAT_00fb60;
            uVar3 = DAT_00cc50;
            DAT_00fb66 = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
          }
          else {
            sVar8 = DAT_00fb60;
            uVar3 = DAT_00cc50;
            DAT_00fb5c = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
          }
        }
        else {
          sVar8 = DAT_00fb60;
          uVar3 = DAT_00cc50;
          v_vvt_in_pwm2_duty = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
        }
        goto LAB_0bc522;
      }
    }
    uVar3 = v_cam_pwm_freq_a;
    if (4 < uVar3) {
      DAT_00fb62 = uVar3;
      uVar7 = DAT_00cc50;
      DAT_00fb64 = uVar7;
      DAT_00f5a8 = 0;
      if (0x16d < uVar3) {
        uVar7 = v_cam_pwm_freq_a;
        sVar8 = lib_rt_div_s32();
        DAT_00fb60 = sVar8 + -1;
      }
      else {
        uVar7 = v_cam_pwm_freq_a;
        sVar8 = lib_rt_div_s32();
        DAT_00fb60 = sVar8 + -1;
      }
      DAT_00f5a9 = 0x16d >= uVar3;
      sVar8 = DAT_00fb60;
      uVar3 = DAT_00cc50;
      v_vvt_in_pwm2_duty = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
      DAT_00f5a8 = '\x01';
    }
  }
LAB_0bc522:
  if (sVar4 == -0x336c) {
    sVar8 = v_cam_pwm_freq_a;
    sVar2 = DAT_00fb78;
    if (sVar8 == sVar2) {
      sVar8 = DAT_00cd66;
      sVar2 = DAT_00fb7a;
      if (sVar8 == sVar2) {
        if (DAT_00f5ad != '\0') {
          sVar8 = DAT_00fb76;
          uVar3 = DAT_00cd66;
          v_vvt_ex_pwm3_duty = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
          return;
        }
        if (DAT_00f5b0 == '\0') {
          sVar8 = DAT_00fb76;
          uVar3 = DAT_00cd66;
          DAT_00fb7c = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
          return;
        }
        sVar8 = DAT_00fb76;
        uVar3 = DAT_00cd66;
        DAT_00fb72 = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
        return;
      }
    }
    uVar3 = v_cam_pwm_freq_a;
    if (4 < uVar3) {
      DAT_00fb78 = uVar3;
      uVar7 = DAT_00cd66;
      DAT_00fb7a = uVar7;
      DAT_00f5ad = 0;
      if (0x16d < uVar3) {
        uVar7 = v_cam_pwm_freq_a;
        sVar8 = lib_rt_div_s32();
        DAT_00fb76 = sVar8 + -1;
      }
      else {
        uVar7 = v_cam_pwm_freq_a;
        sVar8 = lib_rt_div_s32();
        DAT_00fb76 = sVar8 + -1;
      }
      DAT_00f5ae = 0x16d >= uVar3;
      sVar8 = DAT_00fb76;
      uVar3 = DAT_00cd66;
      v_vvt_ex_pwm3_duty = (short)((uint)(sVar8 + 1) * (uint)uVar3 >> 0x10);
      DAT_00f5ad = '\x01';
    }
  }
  return;
}


/* ---- disassembly ----
0bc2b2  mov [-r0],r12
0bc2b4  mov [-r0],r9
0bc2b6  mov [-r0],r8
0bc2b8  mov [-r0],r7
0bc2ba  mov [-r0],r6
0bc2bc  mov r7,0xcdac
0bc2c0  mov r8,0xcdaa
0bc2c4  mov r4,0xcdaa
0bc2c8  cmp r4,#0xcc6c
0bc2cc  jmpr cc_NE,0x0bc2d6
0bc2ce  jb 0xfd42.0xe,0x0bc2d6
0bc2d2  mov r9,#0x1
0bc2d4  jmpr cc_UC,0x0bc2d8
0bc2d6  LAB_0bc2d6: mov r9,#0x0
0bc2d8  LAB_0bc2d8: mov r4,0xcdaa
0bc2dc  cmp r4,#0xcd82
0bc2e0  jmpr cc_NE,0x0bc2e8
0bc2e2  jb 0xfd42.0xf,0x0bc2e8
0bc2e6  mov r9,#0x1
0bc2e8  LAB_0bc2e8: jnb 0xfd30.0x8,0x0bc2f0
0bc2ec  jmpa cc_UC,0x0bc62a
0bc2f0  LAB_0bc2f0: mov r4,0xcb58
0bc2f4  cmp r4,#0x0
0bc2f6  jmpa cc_EQ,0x0bc62a
0bc2fa  cmp r9,#0x0
0bc2fc  jmpa cc_EQ,0x0bc62a
0bc300  cmp r4,#0x2
0bc302  jmpa cc_NE,0x0bc3e4
0bc306  jnb 0xfd40.0x7,0x0bc328
0bc30a  mov r5,[r0+#0x8]
0bc30e  mov r2,[r5]
0bc310  movb RL4,[r2]
0bc312  movbz r12,RL4
0bc314  mov r4,[r5+#0x2]
0bc318  movb RL5,[r4]
0bc31a  movbz r13,RL5
0bc31c  calls 0x099064
0bc320  movb RL5,[r8+#0x4]
0bc324  cmpb RL5,RL4
0bc326  jmpr cc_ULE,0x0bc34e
0bc328  LAB_0bc328: cmp r8,#0xcc6c
0bc32c  jmpr cc_NE,0x0bc33a
0bc32e  movb RL4,[r8+#0x14]
0bc332  movbz r4,RL4
0bc334  shl r4,#0x8
0bc336  mov [r7+#0xd2],r4
0bc33a  LAB_0bc33a: cmp r8,#0xcd82
0bc33e  jmpr cc_NE,0x0bc41a
0bc340  movb RL4,[r8+#0x15]
0bc344  movbz r4,RL4
0bc346  shl r4,#0x8
0bc348  mov [r7+#0xd2],r4
0bc34c  jmpr cc_UC,0x0bc41a
0bc34e  LAB_0bc34e: movb RL6,#0x0
0bc350  cmp r8,#0xcc6c
0bc354  jmpr cc_NE,0x0bc358
0bc356  movb RL6,#0x1
0bc358  LAB_0bc358: cmp r8,#0xcd82
0bc35c  jmpr cc_NE,0x0bc368
0bc35e  jnb 0xfd42.0xd,0x0bc366
0bc362  jb 0xfd40.0x8,0x0bc368
0bc366  LAB_0bc366: movb RL6,#0x1
0bc368  LAB_0bc368: cmpb RL6,#0x0
0bc36a  jmpr cc_EQ,0x0bc41a
0bc36c  mov r12,#0x1678
0bc370  mov r13,#0x3d
0bc374  movbz r14,0xe326
0bc378  calls 0x0973ea
0bc37c  mov r12,#0x174a
0bc380  mov r13,#0x3d
0bc384  movbz r14,0xe382
0bc388  calls 0x09738c
0bc38c  mov r4,[r7+#0xbe]
0bc390  movbz r5,0xf411
0bc394  shl r5,#0x1
0bc396  add r4,r5
0bc398  mov r9,[r4]
0bc39a  mov r12,#0x1f44
0bc39e  mov r13,#0x3e
0bc3a2  calls 0x0974f2
0bc3a6  mov r12,r4
0bc3a8  mov r13,[r7+#0xb2]
0bc3ac  calls 0x0984de
0bc3b0  mov r12,r4
0bc3b2  mov r4,[r0+#0x8]
0bc3b6  mov r5,[r4+#0x8]
0bc3ba  movb RL4,[r5]
0bc3bc  movbs r13,RL4
0bc3be  shl r13,#0x8
0bc3c0  calls 0x0984de
0bc3c4  mov r12,r4
0bc3c6  mov r13,r9
0bc3c8  sub r13,#0x8000
0bc3cc  calls 0x0984de
0bc3d0  mov r1,r7
0bc3d2  add r1,#0xd2
0bc3d6  mov [r1],r4
0bc3d8  mov r4,[r1]
0bc3da  mov [r7+#0xd4],r4
0bc3de  mov [r7+#0xd6],r9
0bc3e2  jmpr cc_UC,0x0bc41a
0bc3e4  LAB_0bc3e4: movb RL4,[r7+#0xe9]
0bc3e8  cmpb RL4,#0x0
0bc3ea  jmpr cc_NE,0x0bc412
0bc3ec  cmp r8,#0xcc6c
0bc3f0  jmpr cc_NE,0x0bc3fe
0bc3f2  movb RL4,[r8+#0x14]
0bc3f6  movbz r4,RL4
0bc3f8  shl r4,#0x8
0bc3fa  mov [r7+#0xd2],r4
0bc3fe  LAB_0bc3fe: cmp r8,#0xcd82
0bc402  jmpr cc_NE,0x0bc41a
0bc404  movb RL4,[r8+#0x15]
0bc408  movbz r4,RL4
0bc40a  shl r4,#0x8
0bc40c  mov [r7+#0xd2],r4
0bc410  jmpr cc_UC,0x0bc41a
0bc412  LAB_0bc412: mov r4,[r7+#0xea]
0bc416  mov [r7+#0xd2],r4
0bc41a  LAB_0bc41a: cmp r7,#0xcb7e
0bc41e  jmpa cc_NE,0x0bc522
0bc422  mov r4,0xcb6a
0bc426  cmp r4,0xfb62
0bc42a  jmpr cc_NE,0x0bc436
0bc42c  mov r5,0xcc50
0bc430  cmp r5,0xfb64
0bc434  jmpr cc_EQ,0x0bc472
0bc436  LAB_0bc436: mov r4,0xcb6a
0bc43a  cmp r4,#0x5
0bc43c  jmpr cc_C,0x0bc522
0bc43e  mov 0xfb62,r4
0bc442  mov r5,0xcc50
0bc446  mov 0xfb64,r5
0bc44a  movb 0xf5a8,0xff1c
0bc44e  cmp r4,#0x16e
0bc452  jmpr cc_C,0x0bc4e2
0bc454  mov r4,#0x3600
0bc458  mov r5,#0x16e
0bc45c  mov r10,0xcb6a
0bc460  mov r11,#0x0
0bc462  calls 0x0df60a
0bc466  sub r4,#0x1
0bc468  mov 0xfb60,r4
0bc46c  movb 0xf5a9,0xff1c
0bc470  jmpr cc_UC,0x0bc4fe
0bc472  LAB_0bc472: movb RL4,0xf5a8
0bc476  cmpb RL4,#0x0
0bc478  jmpr cc_EQ,0x0bc49a
0bc47a  mov r4,0xfb60
0bc47e  add r4,#0x1
0bc480  mov r2,0xcc50
0bc484  mulu r4,r2
0bc486  mov r5,0xfe0c
0bc48a  mov r4,0xfe0e
0bc48e  mov r4,r5
0bc490  mov r5,0xff1c
0bc494  mov 0xfb5e,r4
0bc498  jmpr cc_UC,0x0bc522
0bc49a  LAB_0bc49a: movb RL4,0xf5ab
0bc49e  cmpb RL4,#0x0
0bc4a0  jmpr cc_EQ,0x0bc4c2
0bc4a2  mov r4,0xfb60
0bc4a6  add r4,#0x1
0bc4a8  mov r2,0xcc50
0bc4ac  mulu r4,r2
0bc4ae  mov r5,0xfe0c
0bc4b2  mov r4,0xfe0e
0bc4b6  mov r4,r5
0bc4b8  mov r5,0xff1c
0bc4bc  mov 0xfb5c,r4
0bc4c0  jmpr cc_UC,0x0bc522
0bc4c2  LAB_0bc4c2: mov r4,0xfb60
0bc4c6  add r4,#0x1
0bc4c8  mov r2,0xcc50
0bc4cc  mulu r4,r2
0bc4ce  mov r5,0xfe0c
0bc4d2  mov r4,0xfe0e
0bc4d6  mov r4,r5
0bc4d8  mov r5,0xff1c
0bc4dc  mov 0xfb66,r4
0bc4e0  jmpr cc_UC,0x0bc522
0bc4e2  LAB_0bc4e2: mov r4,#0xb8d8
0bc4e6  mov r5,#0x5
0bc4e8  mov r10,0xcb6a
0bc4ec  mov r11,#0x0
0bc4ee  calls 0x0df60a
0bc4f2  sub r4,#0x1
0bc4f4  mov 0xfb60,r4
0bc4f8  movb RL4,#0x1
0bc4fa  movb 0xf5a9,RL4
0bc4fe  LAB_0bc4fe: mov r4,0xfb60
0bc502  add r4,#0x1
0bc504  mov r2,0xcc50
0bc508  mulu r4,r2
0bc50a  mov r5,0xfe0c
0bc50e  mov r4,0xfe0e
0bc512  mov r4,r5
0bc514  mov r5,0xff1c
0bc518  mov 0xfb5e,r4
0bc51c  movb RL4,#0x1
0bc51e  movb 0xf5a8,RL4
0bc522  LAB_0bc522: cmp r7,#0xcc94
0bc526  jmpa cc_NE,0x0bc62a
0bc52a  mov r4,0xcb6a
0bc52e  cmp r4,0xfb78
0bc532  jmpr cc_NE,0x0bc53e
0bc534  mov r5,0xcd66
0bc538  cmp r5,0xfb7a
0bc53c  jmpr cc_EQ,0x0bc5bc
0bc53e  LAB_0bc53e: mov r4,0xcb6a
0bc542  cmp r4,#0x5
0bc544  jmpr cc_C,0x0bc62a
0bc546  mov 0xfb78,r4
0bc54a  mov r5,0xcd66
0bc54e  mov 0xfb7a,r5
0bc552  movb 0xf5ad,0xff1c
0bc556  cmp r4,#0x16e
0bc55a  jmpr cc_C,0x0bc57a
0bc55c  mov r4,#0x3600
0bc560  mov r5,#0x16e
0bc564  mov r10,0xcb6a
0bc568  mov r11,#0x0
0bc56a  calls 0x0df60a
0bc56e  sub r4,#0x1
0bc570  mov 0xfb76,r4
0bc574  movb 0xf5ae,0xff1c
0bc578  jmpr cc_UC,0x0bc596
0bc57a  LAB_0bc57a: mov r4,#0xb8d8
0bc57e  mov r5,#0x5
0bc580  mov r10,0xcb6a
0bc584  mov r11,#0x0
0bc586  calls 0x0df60a
0bc58a  sub r4,#0x1
0bc58c  mov 0xfb76,r4
0bc590  movb RL4,#0x1
0bc592  movb 0xf5ae,RL4
0bc596  LAB_0bc596: mov r4,0xfb76
0bc59a  add r4,#0x1
0bc59c  mov r2,0xcd66
0bc5a0  mulu r4,r2
0bc5a2  mov r5,0xfe0c
0bc5a6  mov r4,0xfe0e
0bc5aa  mov r4,r5
0bc5ac  mov r5,0xff1c
0bc5b0  mov 0xfb74,r4
0bc5b4  movb RL4,#0x1
0bc5b6  movb 0xf5ad,RL4
0bc5ba  jmpr cc_UC,0x0bc62a
0bc5bc  LAB_0bc5bc: movb RL4,0xf5ad
0bc5c0  cmpb RL4,#0x0
0bc5c2  jmpr cc_EQ,0x0bc5e4
0bc5c4  mov r4,0xfb76
0bc5c8  add r4,#0x1
0bc5ca  mov r2,0xcd66
0bc5ce  mulu r4,r2
0bc5d0  mov r5,0xfe0c
0bc5d4  mov r4,0xfe0e
0bc5d8  mov r4,r5
0bc5da  mov r5,0xff1c
0bc5de  mov 0xfb74,r4
0bc5e2  jmpr cc_UC,0x0bc62a
0bc5e4  LAB_0bc5e4: movb RL4,0xf5b0
0bc5e8  cmpb RL4,#0x0
0bc5ea  jmpr cc_EQ,0x0bc60c
0bc5ec  mov r4,0xfb76
0bc5f0  add r4,#0x1
0bc5f2  mov r2,0xcd66
0bc5f6  mulu r4,r2
0bc5f8  mov r5,0xfe0c
0bc5fc  mov r4,0xfe0e
0bc600  mov r4,r5
0bc602  mov r5,0xff1c
0bc606  mov 0xfb72,r4
0bc60a  jmpr cc_UC,0x0bc62a
0bc60c  LAB_0bc60c: mov r4,0xfb76
0bc610  add r4,#0x1
0bc612  mov r2,0xcd66
0bc616  mulu r4,r2
0bc618  mov r5,0xfe0c
0bc61c  mov r4,0xfe0e
0bc620  mov r4,r5
0bc622  mov r5,0xff1c
0bc626  mov 0xfb7c,r4
0bc62a  LAB_0bc62a: mov r6,[r0+]
0bc62c  mov r7,[r0+]
0bc62e  mov r8,[r0+]
0bc630  mov r9,[r0+]
0bc632  add r0,#0x2
0bc634  rets
*/
