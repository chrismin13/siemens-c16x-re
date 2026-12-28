// cam_vel_calc @ 0bf702  (340 bytes)

/* compute intake/exhaust phaser angular velocity (actual +0xF4 and target +0x36) from crank speed
    */

void cam_vel_calc(void)

{
  byte *pbVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  
  sVar3 = v_cam_struct_ptr;
  sVar2 = v_cam_param_ptr;
  pbVar1 = (byte *)(v_cam_param_ptr + 0x3a);
  if (*(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) != -1) {
    *(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) =
         *(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) + '\x01';
  }
  if (*(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) != -1) {
    *(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) =
         *(char *)((uint3)((ushort)pbVar1 & 0x3fff) + 0x70000) + '\x01';
  }
  bVar4 = lib_map2d_u8_x8y8(0x9c82,v_rpm32,v_oil_temp);
  if (bVar4 == *pbVar1 || bVar4 < *pbVar1) {
    if (sVar2 == -0x2afc) {
      uVar5 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(sVar3 + 0x20U & 0x3fff) + 0x70000),
                                  *(undefined2 *)((uint3)(sVar3 + 0xf6U & 0x3fff) + 0x70000));
      uVar6 = lib_mul_s16_u16_s32(uVar5,v_rpm);
      uVar6 = lib_shr_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),7);
      uVar5 = lib_div_s32_s16_rnd_sat
                        ((short)uVar6,(short)((uint)uVar6 >> 0x10),(ushort)bRam07153e * 0xf);
      *(undefined2 *)((uint3)(sVar3 + 0xf4U & 0x3fff) + 0x70000) = uVar5;
      uVar5 = lib_sub_u16_sat_s16(uRam07150c,uRam07153c);
      uVar6 = lib_mul_s16_u16_s32(uVar5,v_rpm);
      uVar6 = lib_shr_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),7);
      uRam07153a = lib_div_s32_s16_rnd_sat
                             ((short)uVar6,(short)((uint)uVar6 >> 0x10),(ushort)bRam07153e * 0xf);
      uRam07153c = uRam07150c;
      bRam07153e = 0;
    }
    if (sVar2 == -0x29c8) {
      uVar5 = lib_sub_u16_sat_s16(*(undefined2 *)((uint3)(sVar3 + 0xf6U & 0x3fff) + 0x70000),
                                  *(undefined2 *)((uint3)(sVar3 + 0x20U & 0x3fff) + 0x70000));
      uVar6 = lib_mul_s16_u16_s32(uVar5,v_rpm);
      uVar6 = lib_shr_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),7);
      uVar5 = lib_div_s32_s16_rnd_sat
                        ((short)uVar6,(short)((uint)uVar6 >> 0x10),(ushort)bRam071672 * 0xf);
      *(undefined2 *)((uint3)(sVar3 + 0xf4U & 0x3fff) + 0x70000) = uVar5;
      uVar5 = lib_sub_u16_sat_s16(uRam071670,uRam071640);
      uVar6 = lib_mul_s16_u16_s32(uVar5,v_rpm);
      uVar6 = lib_shr_s32((short)uVar6,(short)((uint)uVar6 >> 0x10),7);
      uRam07166e = lib_div_s32_s16_rnd_sat
                             ((short)uVar6,(short)((uint)uVar6 >> 0x10),(ushort)bRam071672 * 0xf);
      uRam071670 = uRam071640;
      bRam071672 = 0;
    }
    *(undefined2 *)((uint3)(sVar3 + 0xf6U & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(sVar3 + 0x20U & 0x3fff) + 0x70000);
  }
  return;
}


/* ---- disassembly ----
0bf702  mov [-r0],r9
0bf704  mov [-r0],r8
0bf706  mov [-r0],r6
0bf708  mov r9,0xd676
0bf70c  mov r8,0xd674
0bf710  mov r6,r8
0bf712  add r6,#0x3a
0bf716  movb RL1,[r6]
0bf718  cmpb RL1,#0xff
0bf71c  jmpr cc_NC,0x0bf724
0bf71e  movb RL1,[r6]
0bf720  addb RL1,#0x1
0bf722  movb [r6],RL1
0bf724  LAB_0bf724: movb RL1,[r6]
0bf726  cmpb RL1,#0xff
0bf72a  jmpr cc_NC,0x0bf732
0bf72c  movb RL1,[r6]
0bf72e  addb RL1,#0x1
0bf730  movb [r6],RL1
0bf732  LAB_0bf732: mov r12,#0x9c82
0bf736  movbz r13,0xcada
0bf73a  movbz r14,0xcb19
0bf73e  calls 0x0a36bc
0bf742  mov r1,r6
0bf744  cmpb RL4,[r1]
0bf746  jmpa cc_UGT,0x0bf84e
0bf74a  cmp r8,#0xd504
0bf74e  jmpr cc_NE,0x0bf7c8
0bf750  mov r12,[r9+#0x20]
0bf754  mov r13,[r9+#0xf6]
0bf758  calls 0x0a4e66
0bf75c  mov r12,r4
0bf75e  mov r13,0xe15a
0bf762  calls 0x0a4a96
0bf766  mov r12,r4
0bf768  mov r13,r5
0bf76a  mov r14,#0x7
0bf76c  calls 0x0a4cbc
0bf770  mov r12,r4
0bf772  mov r13,r5
0bf774  movb RL1,[r6]
0bf776  movbz r14,RL1
0bf778  mov r15,r14
0bf77a  shl r14,#0x4
0bf77c  sub r14,r15
0bf77e  calls 0x0a4400
0bf782  mov [r9+#0xf4],r4
0bf786  mov r12,[r8+#0x8]
0bf78a  mov r13,[r8+#0x38]
0bf78e  calls 0x0a4e66
0bf792  mov r12,r4
0bf794  mov r13,0xe15a
0bf798  calls 0x0a4a96
0bf79c  mov r12,r4
0bf79e  mov r13,r5
0bf7a0  mov r14,#0x7
0bf7a2  calls 0x0a4cbc
0bf7a6  mov r12,r4
0bf7a8  mov r13,r5
0bf7aa  movb RL1,[r6]
0bf7ac  movbz r14,RL1
0bf7ae  mov r15,r14
0bf7b0  shl r14,#0x4
0bf7b2  sub r14,r15
0bf7b4  calls 0x0a4400
0bf7b8  mov [r8+#0x36],r4
0bf7bc  mov r12,[r8+#0x8]
0bf7c0  mov [r8+#0x38],r12
0bf7c4  movb RL1,#0x0
0bf7c6  movb [r6],RL1
0bf7c8  LAB_0bf7c8: cmp r8,#0xd638
0bf7cc  jmpr cc_NE,0x0bf846
0bf7ce  mov r12,[r9+#0xf6]
0bf7d2  mov r13,[r9+#0x20]
0bf7d6  calls 0x0a4e66
0bf7da  mov r12,r4
0bf7dc  mov r13,0xe15a
0bf7e0  calls 0x0a4a96
0bf7e4  mov r12,r4
0bf7e6  mov r13,r5
0bf7e8  mov r14,#0x7
0bf7ea  calls 0x0a4cbc
0bf7ee  mov r12,r4
0bf7f0  mov r13,r5
0bf7f2  movb RL1,[r6]
0bf7f4  movbz r14,RL1
0bf7f6  mov r15,r14
0bf7f8  shl r14,#0x4
0bf7fa  sub r14,r15
0bf7fc  calls 0x0a4400
0bf800  mov [r9+#0xf4],r4
0bf804  mov r12,[r8+#0x38]
0bf808  mov r13,[r8+#0x8]
0bf80c  calls 0x0a4e66
0bf810  mov r12,r4
0bf812  mov r13,0xe15a
0bf816  calls 0x0a4a96
0bf81a  mov r12,r4
0bf81c  mov r13,r5
0bf81e  mov r14,#0x7
0bf820  calls 0x0a4cbc
0bf824  mov r12,r4
0bf826  mov r13,r5
0bf828  movb RL1,[r6]
0bf82a  movbz r14,RL1
0bf82c  mov r15,r14
0bf82e  shl r14,#0x4
0bf830  sub r14,r15
0bf832  calls 0x0a4400
0bf836  mov [r8+#0x36],r4
0bf83a  mov r12,[r8+#0x8]
0bf83e  mov [r8+#0x38],r12
0bf842  movb RL1,#0x0
0bf844  movb [r6],RL1
0bf846  LAB_0bf846: mov r8,[r9+#0x20]
0bf84a  mov [r9+#0xf6],r8
0bf84e  LAB_0bf84e: mov r6,[r0+]
0bf850  mov r8,[r0+]
0bf852  mov r9,[r0+]
0bf854  rets
*/
