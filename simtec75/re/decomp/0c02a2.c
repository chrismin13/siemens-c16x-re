// cam_pwm_output @ 0c02a2  (1132 bytes)

/* compute final cam solenoid PWM duty (park/dither/control) and update PW2 (in) / PW0 (ex) */

void cam_pwm_output(ushort param_1)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  byte *pbVar4;
  short sVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  sVar5 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  if (((v_eng_flags & 1) != 0) || (v_cam_ctrl_state == 0)) {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xbfU & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(sVar5 + 0xbeU & 0x3fff) + 0x70000) = 0;
    return;
  }
  if (v_cam_ctrl_state == 2) {
    if (((v_idle_cl_flags & 0x2000) == 0) ||
       (bVar6 = lib_sub_sat_u8(*(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff)
                                + 0x70000),
                               *(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                        0x3fff) + 0x70000)),
       bVar6 < *(byte *)((uint3)(sVar2 + 4U & 0x3fff) + 0x70000))) goto LAB_0c0500;
    lib_axis_set_a_u8(0x222,0x1d,v_cam_sol_temp);
    lib_axis_set_b_u8(0x1d7,0x1d,v_ubatt);
    sVar2 = *(short *)((uint3)(*(short *)((uint3)(sVar5 + 0xa6U & 0x3fff) + 0x70000) +
                               (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0x70000);
    uVar8 = lib_split2d_u16(0x95c,0x1f);
    uVar8 = lib_add_u16_s16_sat_u16
                      (uVar8,*(undefined2 *)((uint3)(sVar5 + 0x98U & 0x3fff) + 0x70000));
    uVar8 = lib_add_u16_s16_sat_u16
                      (uVar8,(short)*(char *)((uint3)(*(ushort *)
                                                       ((uint3)(param_1 + 8 & 0x3fff) + 0x70000) &
                                                     0x3fff) + 0x70000) << 8);
    uVar8 = lib_add_u16_s16_sat_u16(uVar8,sVar2 + -0x8000);
    *(undefined2 *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) = uVar8;
    *(short *)((uint3)(sVar5 + 0xbcU & 0x3fff) + 0x70000) = sVar2;
  }
  else if (*(char *)((uint3)(v_cam_struct_ptr + 0xebU & 0x3fff) + 0x70000) == '\0') {
    if ((v_cam_ctrl_state == 1) &&
       (*(char *)((uint3)(v_cam_struct_ptr + 0xd9U & 0x3fff) + 0x70000) != '\0')) {
      if (*(char *)((uint3)(v_cam_struct_ptr + 0xbfU & 0x3fff) + 0x70000) == '\0') {
        *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xbfU & 0x3fff) + 0x70000) = 1;
        if (*(char *)((uint3)(sVar5 + 0xdbU & 0x3fff) + 0x70000) == '\0') {
          if (sVar2 == -0x2afc) {
            *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = 0;
            *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = 0xff;
          }
          if (sVar2 == -0x29c8) {
            *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = 0xff;
            *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = 0;
          }
        }
        else {
          if (sVar2 == -0x2afc) {
            *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = 0xff;
            *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = 0;
          }
          if (sVar2 == -0x29c8) {
            *(undefined1 *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) = 0;
            *(undefined1 *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) = 0xff;
          }
        }
        *(undefined1 *)((uint3)(sVar5 + 0xc0U & 0x3fff) + 0x70000) = 1;
        uVar7 = lib_step1d_u8_x8(0x9ca2,*(undefined1 *)((uint3)(sVar5 + 0xdaU & 0x3fff) + 0x70000));
        *(undefined1 *)((uint3)(sVar5 + 0xc1U & 0x3fff) + 0x70000) = uVar7;
        *(undefined1 *)((uint3)(sVar5 + 0xc2U & 0x3fff) + 0x70000) = 1;
        uVar7 = lib_map2d_u8_x8y8(0x9caa,v_rpm32,v_oil_temp);
        *(undefined1 *)((uint3)(sVar5 + 0xc3U & 0x3fff) + 0x70000) = uVar7;
        *(undefined1 *)((uint3)(sVar5 + 0xc6U & 0x3fff) + 0x70000) = 1;
        uVar7 = lib_mul_u8_u16_shr8_sat
                          (*(undefined1 *)((uint3)(sVar5 + 0xc3U & 0x3fff) + 0x70000),
                           (ushort)c_cam_dither_hold_fac << 4);
        uVar7 = lib_add_sat_u8(uVar7,c_cam_dither_hold_ofs);
        *(undefined1 *)((uint3)(sVar5 + 199U & 0x3fff) + 0x70000) = uVar7;
      }
      uVar9 = sVar5 + 0xc0;
      if ((*(byte *)((uint3)(sVar5 + 0xc1U & 0x3fff) + 0x70000) <
           *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000)) ||
         (*(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) == -1)) {
        if (sVar2 == -0x2afc) {
          *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) = (ushort)bRam071518 << 8;
        }
        if (sVar2 == -0x29c8) {
          *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) = (ushort)bRam07164d << 8;
        }
        uVar9 = sVar5 + 0xc6;
        if ((*(byte *)((uint3)(sVar5 + 199U & 0x3fff) + 0x70000) <
             *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000)) ||
           (*(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) == -1)) {
          *(undefined1 *)((uint3)(sVar5 + 0xbeU & 0x3fff) + 0x70000) = 1;
        }
        else {
          *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) + '\x01';
        }
      }
      else {
        uVar3 = sVar5 + 0xc2;
        bVar6 = *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
        pbVar4 = (byte *)(sVar5 + 0xc3);
        if (bVar6 == *pbVar4 || bVar6 < *pbVar4) {
          *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) =
               (ushort)*(byte *)((uint3)(sVar5 + 0xc4U & 0x3fff) + 0x70000) << 8;
        }
        else {
          *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) =
               (ushort)*(byte *)((uint3)(sVar5 + 0xc5U & 0x3fff) + 0x70000) << 8;
        }
        if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != -1) {
          *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
        }
        if (*(byte *)((uint3)((ushort)pbVar4 & 0x3fff) + 0x70000) < 0x80) {
          bVar6 = *(char *)((uint3)((ushort)pbVar4 & 0x3fff) + 0x70000) << 1;
        }
        else {
          bVar6 = 0xfe;
        }
        if (bVar6 < *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000)) {
          *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar9 & 0x3fff) + 0x70000) + '\x01';
          *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 1;
        }
      }
      goto LAB_0c0538;
    }
LAB_0c0500:
    if (sVar2 == -0x2afc) {
      *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) = (ushort)bRam071518 << 8;
    }
    if (sVar2 == -0x29c8) {
      *(ushort *)((uint3)(sVar5 + 0xbaU & 0x3fff) + 0x70000) = (ushort)bRam07164d << 8;
    }
  }
  else {
    *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xbaU & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xecU & 0x3fff) + 0x70000);
  }
  *(undefined1 *)((uint3)(sVar5 + 0xbfU & 0x3fff) + 0x70000) = 0;
  *(undefined1 *)((uint3)(sVar5 + 0xbeU & 0x3fff) + 0x70000) = 0;
LAB_0c0538:
  if (sVar5 == -0x2bf4) {
    if (v_cam_pwm_freq == DAT_00f936) {
      if (DAT_00cdd9 == '\0') {
        if (DAT_00cddc == '\0') {
          DAT_00f938 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
        }
        else {
          PW2 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
        }
      }
      else {
        DAT_00f932 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
      }
    }
    else if (4 < v_cam_pwm_freq) {
      DAT_00f936 = v_cam_pwm_freq;
      DAT_00cdd9 = 0;
      bVar1 = 0x16d < v_cam_pwm_freq;
      if (bVar1) {
        uVar9 = lib_div_s32();
      }
      else {
        uVar9 = lib_div_s32();
      }
      DAT_00f934 = uVar9 - 1;
      DAT_00cdda = !bVar1;
      DAT_00f932 = (undefined2)((uint)uVar9 * (uint)v_cam_in_pwm_duty >> 0x10);
      DAT_00cdd9 = '\x01';
    }
  }
  if (sVar5 == -0x2ac0) {
    if (v_cam_pwm_freq == DAT_00f948) {
      if (DAT_00cdde == '\0') {
        if (DAT_00cde1 == '\0') {
          DAT_00f94a = (undefined2)((uint)(DAT_00f946 + 1) * (uint)v_cam_ex_pwm_duty >> 0x10);
        }
        else {
          PW0 = (undefined2)((uint)(DAT_00f946 + 1) * (uint)v_cam_ex_pwm_duty >> 0x10);
        }
      }
      else {
        DAT_00f944 = (undefined2)((uint)(DAT_00f946 + 1) * (uint)v_cam_ex_pwm_duty >> 0x10);
      }
    }
    else if (4 < v_cam_pwm_freq) {
      DAT_00f948 = v_cam_pwm_freq;
      DAT_00cdde = 0;
      bVar1 = 0x16d < v_cam_pwm_freq;
      if (bVar1) {
        uVar9 = lib_div_s32();
      }
      else {
        uVar9 = lib_div_s32();
      }
      DAT_00f946 = uVar9 - 1;
      DAT_00cddf = !bVar1;
      DAT_00f944 = (undefined2)((uint)uVar9 * (uint)v_cam_ex_pwm_duty >> 0x10);
      DAT_00cdde = '\x01';
    }
  }
  return;
}


/* ---- disassembly ----
0c02a2  mov [-r0],r9
0c02a4  mov [-r0],r8
0c02a6  mov [-r0],r6
0c02a8  mov r6,r12
0c02aa  mov r8,0xd676
0c02ae  mov r9,0xd674
0c02b2  jnb 0xfdbe.0x0,0x0c02ba
0c02b6  jmpa cc_UC,0x0c06fc
0c02ba  LAB_0c02ba: mov r12,0xd3ea
0c02be  jmpa cc_EQ,0x0c06fc
0c02c2  cmp r12,#0x2
0c02c4  jmpa cc_NE,0x0c0358
0c02c8  jb 0xfd4e.0xd,0x0c02d0
0c02cc  jmpa cc_UC,0x0c0500
0c02d0  LAB_0c02d0: mov r13,[r6]
0c02d2  movb RL1,[r13]
0c02d4  movbz r12,RL1
0c02d6  mov r13,[r6+#0x2]
0c02da  movb RL1,[r13]
0c02dc  movbz r13,RL1
0c02de  calls 0x0a4e94
0c02e2  movb RL1,[r9+#0x4]
0c02e6  cmpb RL4,RL1
0c02e8  jmpa cc_C,0x0c0500
0c02ec  mov r12,#0x222
0c02f0  mov r13,#0x1d
0c02f4  movbz r14,0xc1e1
0c02f8  calls 0x0a3002
0c02fc  mov r12,#0x1d7
0c0300  mov r13,#0x1d
0c0304  movbz r14,0xcd3a
0c0308  calls 0x0a3058
0c030c  mov r12,[r8+#0xa6]
0c0310  movbz r13,0xcc45
0c0314  shl r13,#0x1
0c0316  add r12,r13
0c0318  mov r9,[r12]
0c031a  mov r12,#0x95c
0c031e  mov r13,#0x1f
0c0322  calls 0x0a3296
0c0326  mov r12,r4
0c0328  mov r13,[r8+#0x98]
0c032c  calls 0x0a42f4
0c0330  mov r12,r4
0c0332  mov r13,[r6+#0x8]
0c0336  movb RL6,[r13]
0c0338  movbs r13,RL6
0c033a  shl r13,#0x8
0c033c  calls 0x0a42f4
0c0340  mov r12,r4
0c0342  mov r13,r9
0c0344  sub r13,#0x8000
0c0348  calls 0x0a42f4
0c034c  mov [r8+#0xba],r4
0c0350  mov [r8+#0xbc],r9
0c0354  jmpa cc_UC,0x0c052e
0c0358  LAB_0c0358: movb RL6,[r8+#0xeb]
0c035c  jmpa cc_NE,0x0c0526
0c0360  mov r6,0xd3ea
0c0364  cmp r6,#0x1
0c0366  jmpa cc_NE,0x0c0500
0c036a  movb RL1,[r8+#0xd9]
0c036e  jmpa cc_EQ,0x0c0500
0c0372  mov r12,r8
0c0374  add r12,#0xbf
0c0378  movb RL1,[r12]
0c037a  jmpa cc_NE,0x0c0434
0c037e  movb RL1,#0x1
0c0380  movb [r12],RL1
0c0382  movb RL6,[r8+#0xdb]
0c0386  jmpr cc_EQ,0x0c03b2
0c0388  cmp r9,#0xd504
0c038c  jmpr cc_NE,0x0c039c
0c038e  movb RL6,#0xff
0c0392  movb [r8+#0xc4],RL6
0c0396  movb RL2,#0x0
0c0398  movb [r8+#0xc5],RL2
0c039c  LAB_0c039c: cmp r9,#0xd638
0c03a0  jmpr cc_NE,0x0c03da
0c03a2  movb RL6,#0x0
0c03a4  movb [r8+#0xc4],RL6
0c03a8  movb RL1,#0xff
0c03ac  movb [r8+#0xc5],RL1
0c03b0  jmpr cc_UC,0x0c03da
0c03b2  LAB_0c03b2: cmp r9,#0xd504
0c03b6  jmpr cc_NE,0x0c03c6
0c03b8  movb RL6,#0x0
0c03ba  movb [r8+#0xc4],RL6
0c03be  movb RL1,#0xff
0c03c2  movb [r8+#0xc5],RL1
0c03c6  LAB_0c03c6: cmp r9,#0xd638
0c03ca  jmpr cc_NE,0x0c03da
0c03cc  movb RL6,#0xff
0c03d0  movb [r8+#0xc4],RL6
0c03d4  movb RL1,#0x0
0c03d6  movb [r8+#0xc5],RL1
0c03da  LAB_0c03da: movb RL6,#0x1
0c03dc  movb [r8+#0xc0],RL6
0c03e0  mov r12,#0x9ca2
0c03e4  movb RL1,[r8+#0xda]
0c03e8  movbz r13,RL1
0c03ea  calls 0x0a3fdc
0c03ee  movb [r8+#0xc1],RL4
0c03f2  movb RL6,#0x1
0c03f4  movb [r8+#0xc2],RL6
0c03f8  mov r12,#0x9caa
0c03fc  movbz r13,0xcada
0c0400  movbz r14,0xcb19
0c0404  calls 0x0a36bc
0c0408  mov r12,r8
0c040a  add r12,#0xc3
0c040e  movb [r12],RL4
0c0410  movb RL6,#0x1
0c0412  movb [r8+#0xc6],RL6
0c0416  mov r6,r12
0c0418  movb RL6,[r6]
0c041a  movbz r12,RL6
0c041c  movbz r13,0x17f
0c0420  shl r13,#0x4
0c0422  calls 0x0a4abc
0c0426  movbz r12,RL4
0c0428  movbz r13,0x15c
0c042c  calls 0x0a42ce
0c0430  movb [r8+#0xc7],RL4
0c0434  LAB_0c0434: mov r14,r8
0c0436  add r14,#0xc0
0c043a  movb RL6,[r14]
0c043c  movb RL1,[r8+#0xc1]
0c0440  cmpb RL6,RL1
0c0442  jmpr cc_UGT,0x0c04b4
0c0444  movb RL6,[r14]
0c0446  cmpb RL6,#0xff
0c044a  jmpr cc_NC,0x0c04b4
0c044c  mov r12,r8
0c044e  add r12,#0xc2
0c0452  movb RL6,[r12]
0c0454  mov r13,r8
0c0456  add r13,#0xc3
0c045a  mov r1,r13
0c045c  cmpb RL6,[r1]
0c045e  jmpr cc_UGT,0x0c046e
0c0460  movb RL6,[r8+#0xc4]
0c0464  movbz r9,RL6
0c0466  shl r9,#0x8
0c0468  mov [r8+#0xba],r9
0c046c  jmpr cc_UC,0x0c047a
0c046e  LAB_0c046e: movb RL6,[r8+#0xc5]
0c0472  movbz r9,RL6
0c0474  shl r9,#0x8
0c0476  mov [r8+#0xba],r9
0c047a  LAB_0c047a: movb RL6,[r12]
0c047c  cmpb RL6,#0xff
0c0480  jmpr cc_NC,0x0c0488
0c0482  movb RL6,[r12]
0c0484  addb RL6,#0x1
0c0486  movb [r12],RL6
0c0488  LAB_0c0488: movb RL6,[r13]
0c048a  cmpb RL6,#0x7f
0c048e  jmpr cc_ULE,0x0c0496
0c0490  mov r9,#0xfe
0c0494  jmpr cc_UC,0x0c049c
0c0496  LAB_0c0496: movb RL6,[r13]
0c0498  movbz r9,RL6
0c049a  shl r9,#0x1
0c049c  LAB_0c049c: movb RL6,[r12]
0c049e  mov r1,r9
0c04a0  cmpb RL6,RL1
0c04a2  jmpa cc_ULE,0x0c0538
0c04a6  movb RL6,[r14]
0c04a8  addb RL6,#0x1
0c04aa  movb [r14],RL6
0c04ac  movb RL6,#0x1
0c04ae  movb [r12],RL6
0c04b0  jmpa cc_UC,0x0c0538
0c04b4  LAB_0c04b4: cmp r9,#0xd504
0c04b8  jmpr cc_NE,0x0c04c6
0c04ba  movb RL6,[r9+#0x14]
0c04be  movbz r6,RL6
0c04c0  shl r6,#0x8
0c04c2  mov [r8+#0xba],r6
0c04c6  LAB_0c04c6: cmp r9,#0xd638
0c04ca  jmpr cc_NE,0x0c04d8
0c04cc  movb RL6,[r9+#0x15]
0c04d0  movbz r9,RL6
0c04d2  shl r9,#0x8
0c04d4  mov [r8+#0xba],r9
0c04d8  LAB_0c04d8: mov r12,r8
0c04da  add r12,#0xc6
0c04de  movb RL6,[r12]
0c04e0  movb RL1,[r8+#0xc7]
0c04e4  cmpb RL6,RL1
0c04e6  jmpr cc_UGT,0x0c04f8
0c04e8  movb RL6,[r12]
0c04ea  cmpb RL6,#0xff
0c04ee  jmpr cc_NC,0x0c04f8
0c04f0  movb RL6,[r12]
0c04f2  addb RL6,#0x1
0c04f4  movb [r12],RL6
0c04f6  jmpr cc_UC,0x0c0538
0c04f8  LAB_0c04f8: movb RL6,#0x1
0c04fa  movb [r8+#0xbe],RL6
0c04fe  jmpr cc_UC,0x0c0538
0c0500  LAB_0c0500: cmp r9,#0xd504
0c0504  jmpr cc_NE,0x0c0512
0c0506  movb RL6,[r9+#0x14]
0c050a  movbz r6,RL6
0c050c  shl r6,#0x8
0c050e  mov [r8+#0xba],r6
0c0512  LAB_0c0512: cmp r9,#0xd638
0c0516  jmpr cc_NE,0x0c052e
0c0518  movb RL6,[r9+#0x15]
0c051c  movbz r9,RL6
0c051e  shl r9,#0x8
0c0520  mov [r8+#0xba],r9
0c0524  jmpr cc_UC,0x0c052e
0c0526  LAB_0c0526: mov r9,[r8+#0xec]
0c052a  mov [r8+#0xba],r9
0c052e  LAB_0c052e: movb RL6,#0x0
0c0530  movb [r8+#0xbf],RL6
0c0534  movb [r8+#0xbe],RL6
0c0538  LAB_0c0538: cmp r8,#0xd40c
0c053c  jmpa cc_NE,0x0c0620
0c0540  mov r9,0xd3fc
0c0544  cmp r9,0xf936
0c0548  jmpr cc_EQ,0x0c057e
0c054a  cmp r9,#0x5
0c054c  jmpa cc_C,0x0c0620
0c0550  mov 0xf936,r9
0c0554  movb 0xcdd9,0xff1c
0c0558  cmp r9,#0x16e
0c055c  jmpa cc_C,0x0c05e4
0c0560  mov r4,#0x3600
0c0564  mov r5,#0x16e
0c0568  mov r10,r9
0c056a  mov r11,#0x0
0c056c  calls 0x0dfe54
0c0570  sub r4,#0x1
0c0572  mov 0xf934,r4
0c0576  movb 0xcdda,0xff1c
0c057a  jmpa cc_UC,0x0c0600
0c057e  LAB_0c057e: movb RL6,0xcdd9
0c0582  cmpb RL6,#0x0
0c0584  jmpr cc_EQ,0x0c05a4
0c0586  mov r9,0xf934
0c058a  add r9,#0x1
0c058c  mov r12,0xd4c6
0c0590  mulu r9,r12
0c0592  mov r6,0xfe0c
0c0596  mov r9,r6
0c0598  mov r6,0xff1c
0c059c  mov 0xf932,r9
0c05a0  jmpa cc_UC,0x0c0620
0c05a4  LAB_0c05a4: movb RL6,0xcddc
0c05a8  cmpb RL6,#0x0
0c05aa  jmpr cc_EQ,0x0c05c8
0c05ac  mov r9,0xf934
0c05b0  add r9,#0x1
0c05b2  mov r12,0xd4c6
0c05b6  mulu r9,r12
0c05b8  mov r6,0xfe0c
0c05bc  mov r9,r6
0c05be  mov r6,0xff1c
0c05c2  mov 0xfe34,r9
0c05c6  jmpr cc_UC,0x0c0620
0c05c8  LAB_0c05c8: mov r9,0xf934
0c05cc  add r9,#0x1
0c05ce  mov r12,0xd4c6
0c05d2  mulu r9,r12
0c05d4  mov r6,0xfe0c
0c05d8  mov r9,r6
0c05da  mov r6,0xff1c
0c05de  mov 0xf938,r9
0c05e2  jmpr cc_UC,0x0c0620
0c05e4  LAB_0c05e4: mov r4,#0xb8d8
0c05e8  mov r5,#0x5
0c05ea  mov r10,0xd3fc
0c05ee  mov r11,#0x0
0c05f0  calls 0x0dfe54
0c05f4  sub r4,#0x1
0c05f6  mov 0xf934,r4
0c05fa  movb RL6,#0x1
0c05fc  movb 0xcdda,RL6
0c0600  LAB_0c0600: mov r9,0xf934
0c0604  add r9,#0x1
0c0606  mov r12,0xd4c6
0c060a  mulu r9,r12
0c060c  mov r6,0xfe0c
0c0610  mov r9,r6
0c0612  mov r6,0xff1c
0c0616  mov 0xf932,r9
0c061a  movb RL6,#0x1
0c061c  movb 0xcdd9,RL6
0c0620  LAB_0c0620: cmp r8,#0xd540
0c0624  jmpa cc_NE,0x0c0706
0c0628  mov r8,0xd3fc
0c062c  cmp r8,0xf948
0c0630  jmpr cc_EQ,0x0c069e
0c0632  cmp r8,#0x5
0c0634  jmpa cc_C,0x0c0706
0c0638  mov 0xf948,r8
0c063c  movb 0xcdde,0xff1c
0c0640  cmp r8,#0x16e
0c0644  jmpr cc_C,0x0c0662
0c0646  mov r4,#0x3600
0c064a  mov r5,#0x16e
0c064e  mov r10,r8
0c0650  mov r11,#0x0
0c0652  calls 0x0dfe54
0c0656  sub r4,#0x1
0c0658  mov 0xf946,r4
0c065c  movb 0xcddf,0xff1c
0c0660  jmpr cc_UC,0x0c067e
0c0662  LAB_0c0662: mov r4,#0xb8d8
0c0666  mov r5,#0x5
0c0668  mov r10,0xd3fc
0c066c  mov r11,#0x0
0c066e  calls 0x0dfe54
0c0672  sub r4,#0x1
0c0674  mov 0xf946,r4
0c0678  movb RL6,#0x1
0c067a  movb 0xcddf,RL6
0c067e  LAB_0c067e: mov r8,0xf946
0c0682  add r8,#0x1
0c0684  mov r6,0xd5fa
0c0688  mulu r8,r6
0c068a  mov r8,0xfe0c
0c068e  mov r9,0xff1c
0c0692  mov 0xf944,r8
0c0696  movb RL1,#0x1
0c0698  movb 0xcdde,RL1
0c069c  jmpr cc_UC,0x0c0706
0c069e  LAB_0c069e: movb RL6,0xcdde
0c06a2  cmpb RL6,#0x0
0c06a4  jmpr cc_EQ,0x0c06c0
0c06a6  mov r8,0xf946
0c06aa  add r8,#0x1
0c06ac  mov r6,0xd5fa
0c06b0  mulu r8,r6
0c06b2  mov r8,0xfe0c
0c06b6  mov r9,0xff1c
0c06ba  mov 0xf944,r8
0c06be  jmpr cc_UC,0x0c0706
0c06c0  LAB_0c06c0: movb RL6,0xcde1
0c06c4  cmpb RL6,#0x0
0c06c6  jmpr cc_EQ,0x0c06e2
0c06c8  mov r8,0xf946
0c06cc  add r8,#0x1
0c06ce  mov r6,0xd5fa
0c06d2  mulu r8,r6
0c06d4  mov r8,0xfe0c
0c06d8  mov r9,0xff1c
0c06dc  mov 0xfe30,r8
0c06e0  jmpr cc_UC,0x0c0706
0c06e2  LAB_0c06e2: mov r8,0xf946
0c06e6  add r8,#0x1
0c06e8  mov r6,0xd5fa
0c06ec  mulu r8,r6
0c06ee  mov r8,0xfe0c
0c06f2  mov r9,0xff1c
0c06f6  mov 0xf94a,r8
0c06fa  jmpr cc_UC,0x0c0706
0c06fc  LAB_0c06fc: movb RL6,#0x0
0c06fe  movb [r8+#0xbf],RL6
0c0702  movb [r8+#0xbe],RL6
0c0706  LAB_0c0706: mov r6,[r0+]
0c0708  mov r8,[r0+]
0c070a  mov r9,[r0+]
0c070c  rets
*/
