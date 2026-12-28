// cam_pwm_init @ 0c0000  (658 bytes)

/* init cam solenoid PWM freq (250 Hz), voltage/temp duty scale C953/C954, and PW2/PW0 hardware */

void cam_pwm_init(short param_1)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  
  sVar3 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xbcU & 0x3fff) + 0x70000) = 0x8000;
  lib_axis_set_a_u8(0x1d7,0x1d,v_ubatt);
  v_cam_pwm_freq = lib_split1d_u16(0x83c,0x1f);
  v_cam_pwm_freq_alt = lib_split1d_u16(0x844,0x1f);
  lib_axis_set_a_u8(0x233,0x1d,v_ubatt);
  lib_axis_set_b_u8(0x238,0x1d,v_cam_sol_temp);
  v_cam_pwm_scale_a = lib_split2d_u8(0x1ca4,0x1d);
  v_cam_pwm_scale_b = lib_split2d_u8(0x1c94,0x1d);
  *(undefined1 *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0x70000) =
       *(undefined1 *)
        ((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
  *(undefined1 *)((uint3)(sVar2 + 0x15U & 0x3fff) + 0x70000) =
       *(undefined1 *)
        ((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
  if (sVar2 == -0x2afc) {
    *(ushort *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0x70000) =
         (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0x70000) & 0x3fff) +
                          0x70000) << 8;
  }
  if (sVar2 == -0x29c8) {
    *(ushort *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0x70000) =
         (ushort)*(byte *)((uint3)(*(ushort *)((uint3)(param_1 + 6U & 0x3fff) + 0x70000) & 0x3fff) +
                          0x70000) << 8;
  }
  if (sVar3 == -0x2bf4) {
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
        uVar4 = lib_div_s32();
      }
      else {
        uVar4 = lib_div_s32();
      }
      DAT_00f934 = uVar4 - 1;
      DAT_00cdda = !bVar1;
      DAT_00f932 = (undefined2)((uint)uVar4 * (uint)v_cam_in_pwm_duty >> 0x10);
      DAT_00cdd9 = '\x01';
    }
  }
  if (sVar3 == -0x2ac0) {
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
        uVar4 = lib_div_s32();
      }
      else {
        uVar4 = lib_div_s32();
      }
      DAT_00f946 = uVar4 - 1;
      DAT_00cddf = !bVar1;
      DAT_00f944 = (undefined2)((uint)uVar4 * (uint)v_cam_ex_pwm_duty >> 0x10);
      DAT_00cdde = '\x01';
    }
  }
  return;
}


/* ---- disassembly ----
0c0000  mov [-r0],r9
0c0002  mov [-r0],r8
0c0004  mov [-r0],r6
0c0006  mov r6,r12
0c0008  mov r9,0xd676
0c000c  mov r8,0xd674
0c0010  mov r12,#0x8000
0c0014  mov [r9+#0xbc],r12
0c0018  mov r12,#0x1d7
0c001c  mov r13,#0x1d
0c0020  movbz r14,0xcd3a
0c0024  calls 0x0a3002
0c0028  mov r12,#0x83c
0c002c  mov r13,#0x1f
0c0030  calls 0x0a31a0
0c0034  mov 0xd3fc,r4
0c0038  mov r12,#0x844
0c003c  mov r13,#0x1f
0c0040  calls 0x0a31a0
0c0044  mov 0xd3fe,r4
0c0048  mov r12,#0x233
0c004c  mov r13,#0x1d
0c0050  movbz r14,0xcd3a
0c0054  calls 0x0a3002
0c0058  mov r12,#0x238
0c005c  mov r13,#0x1d
0c0060  movbz r14,0xc1e1
0c0064  calls 0x0a3058
0c0068  mov r12,#0x1ca4
0c006c  mov r13,#0x1d
0c0070  calls 0x0a31d8
0c0074  movb 0xc953,RL4
0c0078  mov r12,#0x1c94
0c007c  mov r13,#0x1d
0c0080  calls 0x0a31d8
0c0084  movb 0xc954,RL4
0c0088  mov r13,r6
0c008a  add r13,#0x4
0c008c  mov r12,[r13]
0c008e  movb RL1,[r12]
0c0090  movb [r8+#0x14],RL1
0c0094  mov r12,r6
0c0096  add r12,#0x6
0c0098  mov r6,[r12]
0c009a  movb RL6,[r6]
0c009c  movb [r8+#0x15],RL6
0c00a0  cmp r8,#0xd504
0c00a4  jmpr cc_NE,0x0c00b2
0c00a6  mov r6,[r13]
0c00a8  movb RL6,[r6]
0c00aa  movbz r6,RL6
0c00ac  shl r6,#0x8
0c00ae  mov [r9+#0xba],r6
0c00b2  LAB_0c00b2: cmp r8,#0xd638
0c00b6  jmpr cc_NE,0x0c00c4
0c00b8  mov r8,[r12]
0c00ba  movb RL6,[r8]
0c00bc  movbz r8,RL6
0c00be  shl r8,#0x8
0c00c0  mov [r9+#0xba],r8
0c00c4  LAB_0c00c4: cmp r9,#0xd40c
0c00c8  jmpa cc_NE,0x0c01ac
0c00cc  mov r8,0xd3fc
0c00d0  cmp r8,0xf936
0c00d4  jmpr cc_EQ,0x0c010a
0c00d6  cmp r8,#0x5
0c00d8  jmpa cc_C,0x0c01ac
0c00dc  mov 0xf936,r8
0c00e0  movb 0xcdd9,0xff1c
0c00e4  cmp r8,#0x16e
0c00e8  jmpa cc_C,0x0c0170
0c00ec  mov r4,#0x3600
0c00f0  mov r5,#0x16e
0c00f4  mov r10,r8
0c00f6  mov r11,#0x0
0c00f8  calls 0x0dfe54
0c00fc  sub r4,#0x1
0c00fe  mov 0xf934,r4
0c0102  movb 0xcdda,0xff1c
0c0106  jmpa cc_UC,0x0c018c
0c010a  LAB_0c010a: movb RL6,0xcdd9
0c010e  cmpb RL6,#0x0
0c0110  jmpr cc_EQ,0x0c0130
0c0112  mov r8,0xf934
0c0116  add r8,#0x1
0c0118  mov r12,0xd4c6
0c011c  mulu r8,r12
0c011e  mov r6,0xfe0c
0c0122  mov r8,r6
0c0124  mov r6,0xff1c
0c0128  mov 0xf932,r8
0c012c  jmpa cc_UC,0x0c01ac
0c0130  LAB_0c0130: movb RL6,0xcddc
0c0134  cmpb RL6,#0x0
0c0136  jmpr cc_EQ,0x0c0154
0c0138  mov r8,0xf934
0c013c  add r8,#0x1
0c013e  mov r12,0xd4c6
0c0142  mulu r8,r12
0c0144  mov r6,0xfe0c
0c0148  mov r8,r6
0c014a  mov r6,0xff1c
0c014e  mov 0xfe34,r8
0c0152  jmpr cc_UC,0x0c01ac
0c0154  LAB_0c0154: mov r8,0xf934
0c0158  add r8,#0x1
0c015a  mov r12,0xd4c6
0c015e  mulu r8,r12
0c0160  mov r6,0xfe0c
0c0164  mov r8,r6
0c0166  mov r6,0xff1c
0c016a  mov 0xf938,r8
0c016e  jmpr cc_UC,0x0c01ac
0c0170  LAB_0c0170: mov r4,#0xb8d8
0c0174  mov r5,#0x5
0c0176  mov r10,0xd3fc
0c017a  mov r11,#0x0
0c017c  calls 0x0dfe54
0c0180  sub r4,#0x1
0c0182  mov 0xf934,r4
0c0186  movb RL6,#0x1
0c0188  movb 0xcdda,RL6
0c018c  LAB_0c018c: mov r8,0xf934
0c0190  add r8,#0x1
0c0192  mov r12,0xd4c6
0c0196  mulu r8,r12
0c0198  mov r6,0xfe0c
0c019c  mov r8,r6
0c019e  mov r6,0xff1c
0c01a2  mov 0xf932,r8
0c01a6  movb RL6,#0x1
0c01a8  movb 0xcdd9,RL6
0c01ac  LAB_0c01ac: cmp r9,#0xd540
0c01b0  jmpa cc_NE,0x0c028a
0c01b4  mov r8,0xd3fc
0c01b8  cmp r8,0xf948
0c01bc  jmpr cc_EQ,0x0c01f2
0c01be  cmp r8,#0x5
0c01c0  jmpa cc_C,0x0c028a
0c01c4  mov 0xf948,r8
0c01c8  movb 0xcdde,0xff1c
0c01cc  cmp r8,#0x16e
0c01d0  jmpa cc_C,0x0c0250
0c01d4  mov r4,#0x3600
0c01d8  mov r5,#0x16e
0c01dc  mov r10,r8
0c01de  mov r11,#0x0
0c01e0  calls 0x0dfe54
0c01e4  sub r4,#0x1
0c01e6  mov 0xf946,r4
0c01ea  movb 0xcddf,0xff1c
0c01ee  jmpa cc_UC,0x0c026c
0c01f2  LAB_0c01f2: movb RL6,0xcdde
0c01f6  cmpb RL6,#0x0
0c01f8  jmpr cc_EQ,0x0c0214
0c01fa  mov r8,0xf946
0c01fe  add r8,#0x1
0c0200  mov r6,0xd5fa
0c0204  mulu r8,r6
0c0206  mov r8,0xfe0c
0c020a  mov r9,0xff1c
0c020e  mov 0xf944,r8
0c0212  jmpr cc_UC,0x0c028a
0c0214  LAB_0c0214: movb RL6,0xcde1
0c0218  cmpb RL6,#0x0
0c021a  jmpr cc_EQ,0x0c0236
0c021c  mov r8,0xf946
0c0220  add r8,#0x1
0c0222  mov r6,0xd5fa
0c0226  mulu r8,r6
0c0228  mov r8,0xfe0c
0c022c  mov r9,0xff1c
0c0230  mov 0xfe30,r8
0c0234  jmpr cc_UC,0x0c028a
0c0236  LAB_0c0236: mov r8,0xf946
0c023a  add r8,#0x1
0c023c  mov r6,0xd5fa
0c0240  mulu r8,r6
0c0242  mov r8,0xfe0c
0c0246  mov r9,0xff1c
0c024a  mov 0xf94a,r8
0c024e  jmpr cc_UC,0x0c028a
0c0250  LAB_0c0250: mov r4,#0xb8d8
0c0254  mov r5,#0x5
0c0256  mov r10,0xd3fc
0c025a  mov r11,#0x0
0c025c  calls 0x0dfe54
0c0260  sub r4,#0x1
0c0262  mov 0xf946,r4
0c0266  movb RL6,#0x1
0c0268  movb 0xcddf,RL6
0c026c  LAB_0c026c: mov r8,0xf946
0c0270  add r8,#0x1
0c0272  mov r6,0xd5fa
0c0276  mulu r8,r6
0c0278  mov r8,0xfe0c
0c027c  mov r9,0xff1c
0c0280  mov 0xf944,r8
0c0284  movb RL1,#0x1
0c0286  movb 0xcdde,RL1
0c028a  LAB_0c028a: mov r6,[r0+]
0c028c  mov r8,[r0+]
0c028e  mov r9,[r0+]
0c0290  rets
*/
