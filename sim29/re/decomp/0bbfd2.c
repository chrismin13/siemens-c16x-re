// cam_pwm_init @ 0bbfd2  (736 bytes)

/* Initializes 300 Hz VVT solenoid PWM (PW2 intake / PW3 exhaust), ubatt/sol-temp duty scale tables
   & initial park duty (0x92F7C/0x92F8E; S75 twin 0c0000) */

ushort cam_pwm_init(short param_1)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  short sVar6;
  byte bVar7;
  ushort uVar8;
  
  sVar2 = v_cam_struct_ptr;
  sVar6 = v_cam_param_ptr;
  *(undefined2 *)((uint3)(sVar2 + 0xd6U & 0x3fff) + 0xf0000) = 0x8000;
  uVar4 = v_ubatt;
  lib_axis_set_a_u8((short)&c_wdm_qa_tq_step,0x3d,uVar4);
  uVar5 = lib_split1d_u16(0x1546,0x3e);
  v_cam_pwm_freq_a = uVar5;
  uVar5 = lib_split1d_u16(0x154e,0x3e);
  v_cam_pwm_freq_b = uVar5;
  uVar4 = v_ubatt;
  lib_axis_set_a_u8((short)&DAT_0f1738,0x3d,uVar4);
  uVar4 = v_cam_oil_temp;
  lib_axis_set_b_u8(0x168e,0x3d,uVar4);
  uVar4 = lib_split2d_u8(0x3ef5,0x3d);
  v_cam_pwm_scale_a = uVar4;
  uVar4 = lib_split2d_u8(0x3eb5,0x3d);
  v_cam_pwm_scale_b = uVar4;
  *(undefined1 *)((uint3)(sVar6 + 0x14U & 0x3fff) + 0xf0000) =
       *(undefined1 *)
        ((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
  bVar7 = *(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000) & 0x3fff) +
                   0xf0000);
  *(byte *)((uint3)(sVar6 + 0x15U & 0x3fff) + 0xf0000) = bVar7;
  if (sVar6 == -0x3394) {
    bVar7 = *(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000);
    *(ushort *)((uint3)(sVar2 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bVar7 << 8;
  }
  if (sVar6 == -0x327e) {
    bVar7 = *(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0xf0000) & 0x3fff) +
                     0xf0000);
    *(ushort *)((uint3)(sVar2 + 0xd2U & 0x3fff) + 0xf0000) = (ushort)bVar7 << 8;
  }
  uVar8 = (ushort)bVar7;
  if (sVar2 == -0x3482) {
    sVar6 = v_cam_pwm_freq_a;
    sVar3 = DAT_00fb62;
    if (sVar6 == sVar3) {
      uVar8 = DAT_00cc50;
      uVar1 = DAT_00fb64;
      if (uVar8 == uVar1) {
        if (DAT_00f5a8 == '\0') {
          if (DAT_00f5ab == '\0') {
            sVar6 = DAT_00fb60;
            uVar1 = DAT_00cc50;
            uVar8 = 0;
            DAT_00fb66 = (short)((uint)(sVar6 + 1) * (uint)uVar1 >> 0x10);
          }
          else {
            sVar6 = DAT_00fb60;
            uVar1 = DAT_00cc50;
            uVar8 = 0;
            DAT_00fb5c = (short)((uint)(sVar6 + 1) * (uint)uVar1 >> 0x10);
          }
        }
        else {
          sVar6 = DAT_00fb60;
          uVar1 = DAT_00cc50;
          uVar8 = 0;
          v_vvt_in_pwm2_duty = (short)((uint)(sVar6 + 1) * (uint)uVar1 >> 0x10);
        }
        goto LAB_0bc1a0;
      }
    }
    uVar1 = v_cam_pwm_freq_a;
    if (4 < uVar1) {
      DAT_00fb62 = uVar1;
      uVar5 = DAT_00cc50;
      DAT_00fb64 = uVar5;
      DAT_00f5a8 = 0;
      if (0x16d < uVar1) {
        uVar5 = v_cam_pwm_freq_a;
        sVar6 = lib_rt_div_s32();
        DAT_00fb60 = sVar6 + -1;
      }
      else {
        uVar5 = v_cam_pwm_freq_a;
        sVar6 = lib_rt_div_s32();
        DAT_00fb60 = sVar6 + -1;
      }
      DAT_00f5a9 = 0x16d >= uVar1;
      sVar6 = DAT_00fb60;
      uVar1 = DAT_00cc50;
      uVar8 = 0;
      v_vvt_in_pwm2_duty = (short)((uint)(sVar6 + 1) * (uint)uVar1 >> 0x10);
      DAT_00f5a8 = '\x01';
    }
  }
LAB_0bc1a0:
  if (sVar2 == -0x336c) {
    sVar6 = v_cam_pwm_freq_a;
    sVar2 = DAT_00fb78;
    if (sVar6 == sVar2) {
      uVar8 = DAT_00cd66;
      uVar1 = DAT_00fb7a;
      if (uVar8 == uVar1) {
        if (DAT_00f5ad != '\0') {
          sVar6 = DAT_00fb76;
          uVar8 = DAT_00cd66;
          v_vvt_ex_pwm3_duty = (short)((uint)(sVar6 + 1) * (uint)uVar8 >> 0x10);
          return 0;
        }
        if (DAT_00f5b0 == '\0') {
          sVar6 = DAT_00fb76;
          uVar8 = DAT_00cd66;
          DAT_00fb7c = (short)((uint)(sVar6 + 1) * (uint)uVar8 >> 0x10);
          return 0;
        }
        sVar6 = DAT_00fb76;
        uVar8 = DAT_00cd66;
        DAT_00fb72 = (short)((uint)(sVar6 + 1) * (uint)uVar8 >> 0x10);
        return 0;
      }
    }
    uVar1 = v_cam_pwm_freq_a;
    if (4 < uVar1) {
      DAT_00fb78 = uVar1;
      uVar5 = DAT_00cd66;
      DAT_00fb7a = uVar5;
      DAT_00f5ad = 0;
      if (0x16d < uVar1) {
        uVar5 = v_cam_pwm_freq_a;
        sVar6 = lib_rt_div_s32();
        DAT_00fb76 = sVar6 + -1;
      }
      else {
        uVar5 = v_cam_pwm_freq_a;
        sVar6 = lib_rt_div_s32();
        DAT_00fb76 = sVar6 + -1;
      }
      DAT_00f5ae = 0x16d >= uVar1;
      sVar6 = DAT_00fb76;
      uVar1 = DAT_00cd66;
      uVar8 = 0;
      v_vvt_ex_pwm3_duty = (short)((uint)(sVar6 + 1) * (uint)uVar1 >> 0x10);
      DAT_00f5ad = '\x01';
    }
  }
  return uVar8;
}


/* ---- disassembly ----
0bbfd2  mov [-r0],r9
0bbfd4  mov [-r0],r8
0bbfd6  mov [-r0],r7
0bbfd8  mov [-r0],r6
0bbfda  mov r7,r12
0bbfdc  mov r8,0xcdac
0bbfe0  mov r9,0xcdaa
0bbfe4  mov r4,#0x8000
0bbfe8  mov [r8+#0xd6],r4
0bbfec  mov r12,#0x174a
0bbff0  mov r13,#0x3d
0bbff4  movbz r14,0xe382
0bbff8  calls 0x0973ea
0bbffc  mov r12,#0x1546
0bc000  mov r13,#0x3e
0bc004  calls 0x0975b4
0bc008  mov 0xcb6a,r4
0bc00c  mov r12,#0x154e
0bc010  mov r13,#0x3e
0bc014  calls 0x0975b4
0bc018  mov 0xcb6c,r4
0bc01c  mov r12,#0x1738
0bc020  mov r13,#0x3d
0bc024  movbz r14,0xe382
0bc028  calls 0x0973ea
0bc02c  mov r12,#0x168e
0bc030  mov r13,#0x3d
0bc034  movbz r14,0xe326
0bc038  calls 0x09738c
0bc03c  mov r12,#0x3ef5
0bc040  mov r13,#0x3d
0bc044  calls 0x097624
0bc048  movb 0xe1ab,RL4
0bc04c  mov r12,#0x3eb5
0bc050  mov r13,#0x3d
0bc054  calls 0x097624
0bc058  movb 0xe1ac,RL4
0bc05c  mov r6,r7
0bc05e  add r6,#0x4
0bc060  mov r4,[r6]
0bc062  movb RL5,[r4]
0bc064  movb [r9+#0x14],RL5
0bc068  mov r1,r7
0bc06a  add r1,#0x6
0bc06c  mov r4,[r1]
0bc06e  movb RL5,[r4]
0bc070  movb [r9+#0x15],RL5
0bc074  cmp r9,#0xcc6c
0bc078  jmpr cc_NE,0x0bc086
0bc07a  mov r4,[r6]
0bc07c  movb RL5,[r4]
0bc07e  movbz r4,RL5
0bc080  shl r4,#0x8
0bc082  mov [r8+#0xd2],r4
0bc086  LAB_0bc086: cmp r9,#0xcd82
0bc08a  jmpr cc_NE,0x0bc098
0bc08c  mov r4,[r1]
0bc08e  movb RL5,[r4]
0bc090  movbz r4,RL5
0bc092  shl r4,#0x8
0bc094  mov [r8+#0xd2],r4
0bc098  LAB_0bc098: cmp r8,#0xcb7e
0bc09c  jmpa cc_NE,0x0bc1a0
0bc0a0  mov r4,0xcb6a
0bc0a4  cmp r4,0xfb62
0bc0a8  jmpr cc_NE,0x0bc0b4
0bc0aa  mov r5,0xcc50
0bc0ae  cmp r5,0xfb64
0bc0b2  jmpr cc_EQ,0x0bc0f0
0bc0b4  LAB_0bc0b4: mov r4,0xcb6a
0bc0b8  cmp r4,#0x5
0bc0ba  jmpr cc_C,0x0bc1a0
0bc0bc  mov 0xfb62,r4
0bc0c0  mov r5,0xcc50
0bc0c4  mov 0xfb64,r5
0bc0c8  movb 0xf5a8,0xff1c
0bc0cc  cmp r4,#0x16e
0bc0d0  jmpr cc_C,0x0bc160
0bc0d2  mov r4,#0x3600
0bc0d6  mov r5,#0x16e
0bc0da  mov r10,0xcb6a
0bc0de  mov r11,#0x0
0bc0e0  calls 0x0df60a
0bc0e4  sub r4,#0x1
0bc0e6  mov 0xfb60,r4
0bc0ea  movb 0xf5a9,0xff1c
0bc0ee  jmpr cc_UC,0x0bc17c
0bc0f0  LAB_0bc0f0: movb RL4,0xf5a8
0bc0f4  cmpb RL4,#0x0
0bc0f6  jmpr cc_EQ,0x0bc118
0bc0f8  mov r4,0xfb60
0bc0fc  add r4,#0x1
0bc0fe  mov r2,0xcc50
0bc102  mulu r4,r2
0bc104  mov r5,0xfe0c
0bc108  mov r4,0xfe0e
0bc10c  mov r4,r5
0bc10e  mov r5,0xff1c
0bc112  mov 0xfb5e,r4
0bc116  jmpr cc_UC,0x0bc1a0
0bc118  LAB_0bc118: movb RL4,0xf5ab
0bc11c  cmpb RL4,#0x0
0bc11e  jmpr cc_EQ,0x0bc140
0bc120  mov r4,0xfb60
0bc124  add r4,#0x1
0bc126  mov r2,0xcc50
0bc12a  mulu r4,r2
0bc12c  mov r5,0xfe0c
0bc130  mov r4,0xfe0e
0bc134  mov r4,r5
0bc136  mov r5,0xff1c
0bc13a  mov 0xfb5c,r4
0bc13e  jmpr cc_UC,0x0bc1a0
0bc140  LAB_0bc140: mov r4,0xfb60
0bc144  add r4,#0x1
0bc146  mov r2,0xcc50
0bc14a  mulu r4,r2
0bc14c  mov r5,0xfe0c
0bc150  mov r4,0xfe0e
0bc154  mov r4,r5
0bc156  mov r5,0xff1c
0bc15a  mov 0xfb66,r4
0bc15e  jmpr cc_UC,0x0bc1a0
0bc160  LAB_0bc160: mov r4,#0xb8d8
0bc164  mov r5,#0x5
0bc166  mov r10,0xcb6a
0bc16a  mov r11,#0x0
0bc16c  calls 0x0df60a
0bc170  sub r4,#0x1
0bc172  mov 0xfb60,r4
0bc176  movb RL4,#0x1
0bc178  movb 0xf5a9,RL4
0bc17c  LAB_0bc17c: mov r4,0xfb60
0bc180  add r4,#0x1
0bc182  mov r2,0xcc50
0bc186  mulu r4,r2
0bc188  mov r5,0xfe0c
0bc18c  mov r4,0xfe0e
0bc190  mov r4,r5
0bc192  mov r5,0xff1c
0bc196  mov 0xfb5e,r4
0bc19a  movb RL4,#0x1
0bc19c  movb 0xf5a8,RL4
0bc1a0  LAB_0bc1a0: cmp r8,#0xcc94
0bc1a4  jmpa cc_NE,0x0bc2a8
0bc1a8  mov r4,0xcb6a
0bc1ac  cmp r4,0xfb78
0bc1b0  jmpr cc_NE,0x0bc1bc
0bc1b2  mov r5,0xcd66
0bc1b6  cmp r5,0xfb7a
0bc1ba  jmpr cc_EQ,0x0bc1f8
0bc1bc  LAB_0bc1bc: mov r4,0xcb6a
0bc1c0  cmp r4,#0x5
0bc1c2  jmpr cc_C,0x0bc2a8
0bc1c4  mov 0xfb78,r4
0bc1c8  mov r5,0xcd66
0bc1cc  mov 0xfb7a,r5
0bc1d0  movb 0xf5ad,0xff1c
0bc1d4  cmp r4,#0x16e
0bc1d8  jmpr cc_C,0x0bc268
0bc1da  mov r4,#0x3600
0bc1de  mov r5,#0x16e
0bc1e2  mov r10,0xcb6a
0bc1e6  mov r11,#0x0
0bc1e8  calls 0x0df60a
0bc1ec  sub r4,#0x1
0bc1ee  mov 0xfb76,r4
0bc1f2  movb 0xf5ae,0xff1c
0bc1f6  jmpr cc_UC,0x0bc284
0bc1f8  LAB_0bc1f8: movb RL4,0xf5ad
0bc1fc  cmpb RL4,#0x0
0bc1fe  jmpr cc_EQ,0x0bc220
0bc200  mov r4,0xfb76
0bc204  add r4,#0x1
0bc206  mov r2,0xcd66
0bc20a  mulu r4,r2
0bc20c  mov r5,0xfe0c
0bc210  mov r4,0xfe0e
0bc214  mov r4,r5
0bc216  mov r5,0xff1c
0bc21a  mov 0xfb74,r4
0bc21e  jmpr cc_UC,0x0bc2a8
0bc220  LAB_0bc220: movb RL4,0xf5b0
0bc224  cmpb RL4,#0x0
0bc226  jmpr cc_EQ,0x0bc248
0bc228  mov r4,0xfb76
0bc22c  add r4,#0x1
0bc22e  mov r2,0xcd66
0bc232  mulu r4,r2
0bc234  mov r5,0xfe0c
0bc238  mov r4,0xfe0e
0bc23c  mov r4,r5
0bc23e  mov r5,0xff1c
0bc242  mov 0xfb72,r4
0bc246  jmpr cc_UC,0x0bc2a8
0bc248  LAB_0bc248: mov r4,0xfb76
0bc24c  add r4,#0x1
0bc24e  mov r2,0xcd66
0bc252  mulu r4,r2
0bc254  mov r5,0xfe0c
0bc258  mov r4,0xfe0e
0bc25c  mov r4,r5
0bc25e  mov r5,0xff1c
0bc262  mov 0xfb7c,r4
0bc266  jmpr cc_UC,0x0bc2a8
0bc268  LAB_0bc268: mov r4,#0xb8d8
0bc26c  mov r5,#0x5
0bc26e  mov r10,0xcb6a
0bc272  mov r11,#0x0
0bc274  calls 0x0df60a
0bc278  sub r4,#0x1
0bc27a  mov 0xfb76,r4
0bc27e  movb RL4,#0x1
0bc280  movb 0xf5ae,RL4
0bc284  LAB_0bc284: mov r4,0xfb76
0bc288  add r4,#0x1
0bc28a  mov r2,0xcd66
0bc28e  mulu r4,r2
0bc290  mov r5,0xfe0c
0bc294  mov r4,0xfe0e
0bc298  mov r4,r5
0bc29a  mov r5,0xff1c
0bc29e  mov 0xfb74,r4
0bc2a2  movb RL4,#0x1
0bc2a4  movb 0xf5ad,RL4
0bc2a8  LAB_0bc2a8: mov r6,[r0+]
0bc2aa  mov r7,[r0+]
0bc2ac  mov r8,[r0+]
0bc2ae  mov r9,[r0+]
0bc2b0  rets
*/
