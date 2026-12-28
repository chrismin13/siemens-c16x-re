// cam_pwm_idle_hold @ 0c070e  (534 bytes)

/* task 0x77 (10 ms): drive PW2/PW0 hold or flush duty (C944) while stopped or cam_ctrl_state == 0
    */

void cam_pwm_idle_hold(short param_1)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  
  sVar3 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  if (((v_eng_flags & 1) != 0) || (param_1 = 0, v_cam_ctrl_state == 0)) {
    if (*(char *)((uint3)(v_cam_struct_ptr + 0xebU & 0x3fff) + 0x70000) == '\0') {
      if ((v_idle_cl_flags & 0x4000) == 0) {
        if (v_cam_param_ptr == -0x2afc) {
          param_1 = (ushort)bRam071518 << 8;
          *(short *)((uint3)(v_cam_struct_ptr + 0xbaU & 0x3fff) + 0x70000) = param_1;
        }
        if (sVar2 == -0x29c8) {
          *(ushort *)((uint3)(sVar3 + 0xbaU & 0x3fff) + 0x70000) = (ushort)bRam07164d << 8;
        }
      }
      else {
        *(ushort *)((uint3)(v_cam_struct_ptr + 0xbaU & 0x3fff) + 0x70000) =
             (ushort)v_cam_flush_duty << 8;
      }
    }
    else {
      *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xbaU & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(v_cam_struct_ptr + 0xecU & 0x3fff) + 0x70000);
    }
    if (sVar3 == -0x2bf4) {
      if (v_cam_pwm_freq == DAT_00f936) {
        if (DAT_00cdd9 == '\0') {
          if (DAT_00cddc == '\0') {
            DAT_00f938 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
            param_1 = 0;
          }
          else {
            PW2 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
            param_1 = 0;
          }
        }
        else {
          DAT_00f932 = (undefined2)((uint)(DAT_00f934 + 1) * (uint)v_cam_in_pwm_duty >> 0x10);
          param_1 = 0;
        }
      }
      else if (4 < v_cam_pwm_freq) {
        DAT_00f936 = v_cam_pwm_freq;
        DAT_00cdd9 = 0;
        bVar1 = 0x16d < v_cam_pwm_freq;
        if (bVar1) {
          uVar4 = lib_div_s32(param_1);
        }
        else {
          uVar4 = lib_div_s32(param_1);
        }
        DAT_00f934 = uVar4 - 1;
        DAT_00cdda = !bVar1;
        DAT_00f932 = (undefined2)((uint)uVar4 * (uint)v_cam_in_pwm_duty >> 0x10);
        param_1 = 0;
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
          uVar4 = lib_div_s32(param_1);
        }
        else {
          uVar4 = lib_div_s32(param_1);
        }
        DAT_00f946 = uVar4 - 1;
        DAT_00cddf = !bVar1;
        DAT_00f944 = (undefined2)((uint)uVar4 * (uint)v_cam_ex_pwm_duty >> 0x10);
        DAT_00cdde = '\x01';
      }
    }
  }
  return;
}


/* ---- disassembly ----
0c070e  mov [-r0],r8
0c0710  mov r8,0xd676
0c0714  mov r12,0xd674
0c0718  jb 0xfdbe.0x0,0x0c0724
0c071c  mov r13,0xd3ea
0c0720  jmpa cc_NE,0x0c0920
0c0724  LAB_0c0724: movb RL1,[r8+#0xeb]
0c0728  jmpr cc_NE,0x0c0760
0c072a  jnb 0xfd4e.0xe,0x0c073a
0c072e  movbz r12,0xc944
0c0732  shl r12,#0x8
0c0734  mov [r8+#0xba],r12
0c0738  jmpr cc_UC,0x0c0768
0c073a  LAB_0c073a: cmp r12,#0xd504
0c073e  jmpr cc_NE,0x0c074c
0c0740  movb RL1,[r12+#0x14]
0c0744  movbz r13,RL1
0c0746  shl r13,#0x8
0c0748  mov [r8+#0xba],r13
0c074c  LAB_0c074c: cmp r12,#0xd638
0c0750  jmpr cc_NE,0x0c0768
0c0752  movb RL1,[r12+#0x15]
0c0756  movbz r12,RL1
0c0758  shl r12,#0x8
0c075a  mov [r8+#0xba],r12
0c075e  jmpr cc_UC,0x0c0768
0c0760  LAB_0c0760: mov r12,[r8+#0xec]
0c0764  mov [r8+#0xba],r12
0c0768  LAB_0c0768: cmp r8,#0xd40c
0c076c  jmpa cc_NE,0x0c0846
0c0770  mov r12,0xd3fc
0c0774  cmp r12,0xf936
0c0778  jmpr cc_EQ,0x0c07ae
0c077a  cmp r12,#0x5
0c077c  jmpa cc_C,0x0c0846
0c0780  mov 0xf936,r12
0c0784  movb 0xcdd9,0xff1c
0c0788  cmp r12,#0x16e
0c078c  jmpa cc_C,0x0c080c
0c0790  mov r4,#0x3600
0c0794  mov r5,#0x16e
0c0798  mov r10,r12
0c079a  mov r11,#0x0
0c079c  calls 0x0dfe54
0c07a0  sub r4,#0x1
0c07a2  mov 0xf934,r4
0c07a6  movb 0xcdda,0xff1c
0c07aa  jmpa cc_UC,0x0c0828
0c07ae  LAB_0c07ae: movb RL1,0xcdd9
0c07b2  cmpb RL1,#0x0
0c07b4  jmpr cc_EQ,0x0c07d0
0c07b6  mov r12,0xf934
0c07ba  add r12,#0x1
0c07bc  mov r14,0xd4c6
0c07c0  mulu r12,r14
0c07c2  mov r12,0xfe0c
0c07c6  mov r13,0xff1c
0c07ca  mov 0xf932,r12
0c07ce  jmpr cc_UC,0x0c0846
0c07d0  LAB_0c07d0: movb RL1,0xcddc
0c07d4  cmpb RL1,#0x0
0c07d6  jmpr cc_EQ,0x0c07f2
0c07d8  mov r12,0xf934
0c07dc  add r12,#0x1
0c07de  mov r14,0xd4c6
0c07e2  mulu r12,r14
0c07e4  mov r12,0xfe0c
0c07e8  mov r13,0xff1c
0c07ec  mov 0xfe34,r12
0c07f0  jmpr cc_UC,0x0c0846
0c07f2  LAB_0c07f2: mov r12,0xf934
0c07f6  add r12,#0x1
0c07f8  mov r14,0xd4c6
0c07fc  mulu r12,r14
0c07fe  mov r12,0xfe0c
0c0802  mov r13,0xff1c
0c0806  mov 0xf938,r12
0c080a  jmpr cc_UC,0x0c0846
0c080c  LAB_0c080c: mov r4,#0xb8d8
0c0810  mov r5,#0x5
0c0812  mov r10,0xd3fc
0c0816  mov r11,#0x0
0c0818  calls 0x0dfe54
0c081c  sub r4,#0x1
0c081e  mov 0xf934,r4
0c0822  movb RL1,#0x1
0c0824  movb 0xcdda,RL1
0c0828  LAB_0c0828: mov r12,0xf934
0c082c  add r12,#0x1
0c082e  mov r14,0xd4c6
0c0832  mulu r12,r14
0c0834  mov r12,0xfe0c
0c0838  mov r13,0xff1c
0c083c  mov 0xf932,r12
0c0840  movb RL1,#0x1
0c0842  movb 0xcdd9,RL1
0c0846  LAB_0c0846: cmp r8,#0xd540
0c084a  jmpa cc_NE,0x0c0920
0c084e  mov r12,0xd3fc
0c0852  cmp r12,0xf948
0c0856  jmpr cc_EQ,0x0c08c4
0c0858  cmp r12,#0x5
0c085a  jmpa cc_C,0x0c0920
0c085e  mov 0xf948,r12
0c0862  movb 0xcdde,0xff1c
0c0866  cmp r12,#0x16e
0c086a  jmpr cc_C,0x0c0888
0c086c  mov r4,#0x3600
0c0870  mov r5,#0x16e
0c0874  mov r10,r12
0c0876  mov r11,#0x0
0c0878  calls 0x0dfe54
0c087c  sub r4,#0x1
0c087e  mov 0xf946,r4
0c0882  movb 0xcddf,0xff1c
0c0886  jmpr cc_UC,0x0c08a4
0c0888  LAB_0c0888: mov r4,#0xb8d8
0c088c  mov r5,#0x5
0c088e  mov r10,0xd3fc
0c0892  mov r11,#0x0
0c0894  calls 0x0dfe54
0c0898  sub r4,#0x1
0c089a  mov 0xf946,r4
0c089e  movb RL1,#0x1
0c08a0  movb 0xcddf,RL1
0c08a4  LAB_0c08a4: mov r12,0xf946
0c08a8  add r12,#0x1
0c08aa  mov r14,0xd5fa
0c08ae  mulu r12,r14
0c08b0  mov r12,0xfe0c
0c08b4  mov r13,0xff1c
0c08b8  mov 0xf944,r12
0c08bc  movb RL1,#0x1
0c08be  movb 0xcdde,RL1
0c08c2  jmpr cc_UC,0x0c0920
0c08c4  LAB_0c08c4: movb RL1,0xcdde
0c08c8  cmpb RL1,#0x0
0c08ca  jmpr cc_EQ,0x0c08e6
0c08cc  mov r12,0xf946
0c08d0  add r12,#0x1
0c08d2  mov r14,0xd5fa
0c08d6  mulu r12,r14
0c08d8  mov r12,0xfe0c
0c08dc  mov r13,0xff1c
0c08e0  mov 0xf944,r12
0c08e4  jmpr cc_UC,0x0c0920
0c08e6  LAB_0c08e6: movb RL1,0xcde1
0c08ea  cmpb RL1,#0x0
0c08ec  jmpr cc_EQ,0x0c0908
0c08ee  mov r12,0xf946
0c08f2  add r12,#0x1
0c08f4  mov r14,0xd5fa
0c08f8  mulu r12,r14
0c08fa  mov r12,0xfe0c
0c08fe  mov r13,0xff1c
0c0902  mov 0xfe30,r12
0c0906  jmpr cc_UC,0x0c0920
0c0908  LAB_0c0908: mov r12,0xf946
0c090c  add r12,#0x1
0c090e  mov r14,0xd5fa
0c0912  mulu r12,r14
0c0914  mov r12,0xfe0c
0c0918  mov r13,0xff1c
0c091c  mov 0xf94a,r12
0c0920  LAB_0c0920: mov r8,[r0+]
0c0922  rets
*/
