// cam_drift_meas @ 0b94c4  (754 bytes)

/* Measures cam phaser hold drift over edge count and computes Q16 duty correction +0xCA (S75 twin
   0aa464) */

void cam_drift_meas(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  byte bVar9;
  undefined1 uVar10;
  undefined2 uVar11;
  ushort uVar12;
  char cVar13;
  undefined4 uVar14;
  
  cVar13 = '\0';
  sVar8 = v_cam_struct_ptr;
  sVar7 = v_cam_param_ptr;
  uVar12 = sVar8 + 0xd1;
  if (*(char *)((uint3)(uVar12 & 0x3fff) + 0xf0000) == '\0') {
    sVar2 = v_cam_ctrl_state;
    if ((sVar2 == 2) &&
       ((bVar9 = DAT_00e2d4, bVar9 <= c_cam_adapt_oil_max ||
        (bVar9 = v_rpm_u8, c_cam_adapt_rpm_thr <= bVar9)))) {
      *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0xf0000) = 1;
    }
  }
  else {
    sVar2 = v_cam_ctrl_state;
    if ((sVar2 != 2) ||
       ((bVar9 = DAT_00e2d4, c_cam_adapt_oil_max < bVar9 &&
        (bVar9 = v_rpm_u8, bVar9 < c_cam_adapt_rpm_thr)))) {
      *(undefined1 *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar12 & 0x3fff) + 0xf0000) = 0;
    }
  }
  if ((sVar7 == -0x3394) && (uVar1 = v_cam_flags_b, (uVar1 & 0x4000) == 0)) {
    cVar13 = '\x01';
  }
  if ((sVar7 == -0x327e) && (uVar1 = v_cam_flags_b, (uVar1 & 0x8000) == 0)) {
    cVar13 = '\x01';
  }
  if (*(char *)((uint3)(uVar12 & 0x3fff) + 0xf0000) == '\0') {
    return;
  }
  if (cVar13 == '\0') {
    return;
  }
  if (*(char *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) == '\0') {
    if ((*(char *)((uint3)(sVar8 + 0xcfU & 0x3fff) + 0xf0000) == '\x01') &&
       (*(short *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0xf0000) == 2)) {
      *(undefined1 *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) = 1;
      uVar11 = *(undefined2 *)((uint3)(sVar8 + 6U & 0x3fff) + 0xf0000);
      *(undefined2 *)((uint3)(sVar8 + 0xc4U & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar8 + 4U & 0x3fff) + 0xf0000);
      *(undefined2 *)((uint3)(sVar8 + 0xc6U & 0x3fff) + 0xf0000) = uVar11;
      *(undefined1 *)((uint3)(sVar8 + 0xceU & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(sVar8 + 0xcdU & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(sVar8 + 0xcaU & 0x3fff) + 0xf0000) = 0;
    }
    goto LAB_0b97a4;
  }
  if (*(char *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) == '\0') goto LAB_0b97a4;
  if (*(short *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0xf0000) == 3) {
    uVar10 = v_rpm_u8;
    bVar9 = lib_map1d_u8_x8(0x6ede,uVar10);
    if (bVar9 <= *(byte *)((uint3)(sVar8 + 0xcdU & 0x3fff) + 0xf0000)) {
      uVar5 = sVar8 + 0xc4;
      uVar12 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
      uVar6 = sVar8 + 4;
      uVar1 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
      if (*(short *)((uint3)(sVar8 + 0xc6U & 0x3fff) + 0xf0000) -
          *(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0xf0000) == (ushort)(uVar12 < uVar1) &&
          uVar12 == uVar1) {
        uVar12 = 0;
      }
      else {
        uVar12 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
        uVar3 = *(ushort *)((uint3)(sVar8 + 0xc6U & 0x3fff) + 0xf0000);
        uVar1 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
        uVar4 = *(ushort *)((uint3)(sVar8 + 6U & 0x3fff) + 0xf0000);
        if (uVar3 - uVar4 == (ushort)(uVar12 < uVar1) && uVar12 == uVar1 ||
            (uVar3 < uVar4 || uVar3 == uVar4 && uVar12 < uVar1)) {
          uVar12 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
          uVar1 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
          DAT_00cb64 = uVar12 - uVar1;
          DAT_00cb66 = (*(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0xf0000) -
                       *(short *)((uint3)(sVar8 + 0xc6U & 0x3fff) + 0xf0000)) -
                       (ushort)(uVar12 < uVar1);
        }
        else {
          sVar2 = *(short *)((uint3)(uVar5 & 0x3fff) + 0xf0000);
          uVar1 = -(sVar2 + -1) - 1;
          uVar12 = *(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000);
          DAT_00cb64 = uVar1 + uVar12;
          DAT_00cb66 = (-1 - (*(short *)((uint3)(sVar8 + 0xc6U & 0x3fff) + 0xf0000) -
                             (ushort)(sVar2 == 0))) +
                       *(short *)((uint3)(sVar8 + 6U & 0x3fff) + 0xf0000) +
                       (ushort)CARRY2(uVar1,uVar12);
        }
        uVar10 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000),
                                *(undefined1 *)((uint3)(sVar8 + 0xceU & 0x3fff) + 0xf0000));
        lib_mul_u32_u16_sat(0xb8d8,5,uVar10);
        uVar11 = DAT_00cb64;
        uVar11 = DAT_00cb66;
        uVar14 = lib_rt_div_u32();
        uVar11 = lib_u32_to_u16_sat((short)uVar14,(short)((uint)uVar14 >> 0x10));
        uVar12 = lib_u16_to_u8_sat(uVar11);
        uVar12 = uVar12 & 0xff;
      }
      uVar11 = lib_step1d_u16_x8(0x6ed6,uVar12);
      DAT_00cb62 = uVar11;
      if (sVar7 == -0x3394) {
        if (*(byte *)((uint3)(sVar8 + 0xceU & 0x3fff) + 0xf0000) <
            *(byte *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000)) {
          *(ushort *)((uint3)(sVar8 + 200U & 0x3fff) + 0xf0000) = uVar12;
        }
        else {
          *(ushort *)((uint3)(sVar8 + 200U & 0x3fff) + 0xf0000) = -uVar12;
          sVar2 = DAT_00cb62;
          DAT_00cb62 = -sVar2;
        }
      }
      if (sVar7 == -0x327e) {
        if (*(byte *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000) <
            *(byte *)((uint3)(sVar8 + 0xceU & 0x3fff) + 0xf0000)) {
          *(ushort *)((uint3)(sVar8 + 200U & 0x3fff) + 0xf0000) = uVar12;
          sVar7 = DAT_00cb62;
          DAT_00cb62 = -sVar7;
        }
        else {
          *(ushort *)((uint3)(sVar8 + 200U & 0x3fff) + 0xf0000) = -uVar12;
        }
      }
      uVar11 = DAT_00cb62;
      *(undefined2 *)((uint3)(sVar8 + 0xcaU & 0x3fff) + 0xf0000) = uVar11;
      *(undefined1 *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) = 0;
      goto LAB_0b97a4;
    }
  }
  if ((*(char *)((uint3)(sVar8 + 0xb8U & 0x3fff) + 0xf0000) == '\0') ||
     (*(short *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0xf0000) != 2)) {
    *(undefined1 *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) = 0;
    goto LAB_0b97a4;
  }
  if (sVar7 == -0x3394) {
    cVar13 = *(char *)((uint3)(sVar8 + 99U & 0x3fff) + 0xf0000);
  }
  if (sVar7 == -0x327e) {
    cVar13 = *(char *)((uint3)(sVar8 + 99U & 0x3fff) + 0xf0000) == '\0';
  }
  bVar9 = lib_sub_sat_u8(*(undefined1 *)
                          ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                          0xf0000),DAT_0f1854);
  if ((bVar9 < *(byte *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000)) || (cVar13 == '\0')) {
    uVar10 = lib_add_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0x3fff)
                             + 0xf0000),DAT_0f1854);
    bVar9 = lib_sub_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000),uVar10);
    if ((bVar9 <= *(byte *)((uint3)(sVar8 + 0x14U & 0x3fff) + 0xf0000)) && (cVar13 == '\0'))
    goto LAB_0b976a;
  }
  else {
LAB_0b976a:
    bVar9 = lib_sub_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000),DAT_0f1854);
    if (*(byte *)((uint3)(sVar7 + 4U & 0x3fff) + 0xf0000) <= bVar9) {
      uVar12 = sVar8 + 0xcd;
      if (*(char *)((uint3)(uVar12 & 0x3fff) + 0xf0000) != -1) {
        *(char *)((uint3)(uVar12 & 0x3fff) + 0xf0000) =
             *(char *)((uint3)(uVar12 & 0x3fff) + 0xf0000) + '\x01';
      }
      goto LAB_0b97a4;
    }
  }
  *(undefined1 *)((uint3)(sVar8 + 0xccU & 0x3fff) + 0xf0000) = 0;
LAB_0b97a4:
  *(char *)((uint3)(sVar8 + 0xcfU & 0x3fff) + 0xf0000) =
       (char)*(undefined2 *)((uint3)(sVar8 + 0x32U & 0x3fff) + 0xf0000);
  return;
}


/* ---- disassembly ----
0b94c4  mov [-r0],r9
0b94c6  mov [-r0],r8
0b94c8  mov [-r0],r7
0b94ca  mov [-r0],r6
0b94cc  mov r6,r12
0b94ce  mov r7,#0x0
0b94d0  mov r8,0xcdac
0b94d4  mov r9,0xcdaa
0b94d8  mov r1,r8
0b94da  add r1,#0xd1
0b94de  movb RL4,[r1]
0b94e0  cmpb RL4,#0x0
0b94e2  jmpr cc_NE,0x0b9506
0b94e4  mov r4,0xcb58
0b94e8  cmp r4,#0x2
0b94ea  jmpr cc_NE,0x0b952a
0b94ec  movb RL4,0xe2d4
0b94f0  cmpb RL4,0x2023
0b94f4  jmpr cc_ULE,0x0b9500
0b94f6  movb RL5,0xe2c0
0b94fa  cmpb RL5,0x1c85
0b94fe  jmpr cc_C,0x0b952a
0b9500  LAB_0b9500: movb RL4,#0x1
0b9502  movb [r1],RL4
0b9504  jmpr cc_UC,0x0b952a
0b9506  LAB_0b9506: mov r4,0xcb58
0b950a  cmp r4,#0x2
0b950c  jmpr cc_NE,0x0b9522
0b950e  movb RL4,0xe2d4
0b9512  cmpb RL4,0x2023
0b9516  jmpr cc_ULE,0x0b952a
0b9518  movb RL5,0xe2c0
0b951c  cmpb RL5,0x1c85
0b9520  jmpr cc_NC,0x0b952a
0b9522  LAB_0b9522: movb RL4,#0x0
0b9524  movb [r8+#0xcc],RL4
0b9528  movb [r1],RL4
0b952a  LAB_0b952a: cmp r9,#0xcc6c
0b952e  jmpr cc_NE,0x0b9536
0b9530  jb 0xfd42.0xe,0x0b9536
0b9534  mov r7,#0x1
0b9536  LAB_0b9536: cmp r9,#0xcd82
0b953a  jmpr cc_NE,0x0b9542
0b953c  jb 0xfd42.0xf,0x0b9542
0b9540  mov r7,#0x1
0b9542  LAB_0b9542: movb RL4,[r1]
0b9544  cmpb RL4,#0x0
0b9546  jmpa cc_EQ,0x0b97ac
0b954a  cmp r7,#0x0
0b954c  jmpa cc_EQ,0x0b97ac
0b9550  mov r4,r8
0b9552  add r4,#0xcc
0b9556  movb RL5,[r4]
0b9558  cmpb RL5,#0x0
0b955a  jmpr cc_NE,0x0b959e
0b955c  movb RL4,[r8+#0xcf]
0b9560  cmpb RL4,#0x1
0b9562  jmpa cc_NE,0x0b97a4
0b9566  mov r4,[r8+#0x32]
0b956a  cmp r4,#0x2
0b956c  jmpa cc_NE,0x0b97a4
0b9570  movb RL4,#0x1
0b9572  movb [r8+#0xcc],RL4
0b9576  mov r4,[r8+#0x4]
0b957a  mov r5,[r8+#0x6]
0b957e  mov [r8+#0xc4],r4
0b9582  mov [r8+#0xc6],r5
0b9586  movb RL4,[r8+#0x14]
0b958a  movb [r8+#0xce],RL4
0b958e  movb RL4,#0x0
0b9590  movb [r8+#0xcd],RL4
0b9594  mov r4,#0x0
0b9596  mov [r8+#0xca],r4
0b959a  jmpa cc_UC,0x0b97a4
0b959e  LAB_0b959e: movb RL4,[r8+#0xcc]
0b95a2  cmpb RL4,#0x0
0b95a4  jmpa cc_EQ,0x0b97a4
0b95a8  mov r4,r8
0b95aa  add r4,#0x32
0b95ae  mov r5,[r4]
0b95b0  cmp r5,#0x3
0b95b2  jmpa cc_NE,0x0b96f0
0b95b6  mov r12,#0x6ede
0b95ba  movbz r13,0xe2c0
0b95be  calls 0x0979ca
0b95c2  movb RL5,[r8+#0xcd]
0b95c6  cmpb RL5,RL4
0b95c8  jmpa cc_C,0x0b96f0
0b95cc  mov r1,r8
0b95ce  add r1,#0xc4
0b95d2  mov r4,[r1]
0b95d4  mov r5,[r1+#0x2]
0b95d8  mov r2,r8
0b95da  add r2,#0x4
0b95dc  mov r10,[r2]
0b95de  mov r11,[r2+#0x2]
0b95e2  sub r4,r10
0b95e4  subc r5,r11
0b95e6  jmpr cc_NE,0x0b95ec
0b95e8  mov r7,#0x0
0b95ea  jmpr cc_UC,0x0b9678
0b95ec  LAB_0b95ec: mov r4,[r1]
0b95ee  mov r5,[r1+#0x2]
0b95f2  mov r10,[r2]
0b95f4  mov r11,[r2+#0x2]
0b95f8  sub r4,r10
0b95fa  subc r5,r11
0b95fc  jmpr cc_ULE,0x0b9628
0b95fe  mov r4,[r1]
0b9600  mov r5,[r1+#0x2]
0b9604  sub r4,#0x1
0b9606  subc r5,#0x0
0b9608  mov r10,#0xffff
0b960c  mov r11,#0xffff
0b9610  sub r10,r4
0b9612  subc r11,r5
0b9614  mov r4,[r2]
0b9616  mov r5,[r2+#0x2]
0b961a  add r10,r4
0b961c  addc r11,r5
0b961e  mov 0xcb64,r10
0b9622  mov 0xcb66,r11
0b9626  jmpr cc_UC,0x0b9640
0b9628  LAB_0b9628: mov r4,[r2]
0b962a  mov r5,[r2+#0x2]
0b962e  mov r10,[r1]
0b9630  mov r11,[r1+#0x2]
0b9634  sub r4,r10
0b9636  subc r5,r11
0b9638  mov 0xcb64,r4
0b963c  mov 0xcb66,r5
0b9640  LAB_0b9640: movb RL4,[r8+#0x14]
0b9644  movbz r12,RL4
0b9646  movb RL4,[r8+#0xce]
0b964a  movbz r13,RL4
0b964c  calls 0x0990e2
0b9650  movbz r14,RL4
0b9652  mov r12,#0xb8d8
0b9656  mov r13,#0x5
0b9658  calls 0x098e44
0b965c  mov r10,0xcb64
0b9660  mov r11,0xcb66
0b9664  calls 0x0df670
0b9668  mov r12,r4
0b966a  mov r13,r5
0b966c  calls 0x098f4e
0b9670  mov r12,r4
0b9672  calls 0x098fac
0b9676  movbz r7,RL4
0b9678  LAB_0b9678: mov r12,#0x6ed6
0b967c  mov r4,r7
0b967e  movbz r13,RL4
0b9680  calls 0x098332
0b9684  mov 0xcb62,r4
0b9688  cmp r9,#0xcc6c
0b968c  jmpr cc_NE,0x0b96b4
0b968e  movb RL4,[r8+#0x14]
0b9692  movb RL5,[r8+#0xce]
0b9696  cmpb RL4,RL5
0b9698  jmpr cc_ULE,0x0b96a2
0b969a  mov r4,r7
0b969c  mov [r8+#0xc8],r4
0b96a0  jmpr cc_UC,0x0b96b4
0b96a2  LAB_0b96a2: mov r4,r7
0b96a4  neg r4
0b96a6  mov [r8+#0xc8],r4
0b96aa  mov r4,0xcb62
0b96ae  neg r4
0b96b0  mov 0xcb62,r4
0b96b4  LAB_0b96b4: cmp r9,#0xcd82
0b96b8  jmpr cc_NE,0x0b96e0
0b96ba  movb RL4,[r8+#0x14]
0b96be  movb RL5,[r8+#0xce]
0b96c2  cmpb RL4,RL5
0b96c4  jmpr cc_NC,0x0b96d8
0b96c6  mov r4,r7
0b96c8  mov [r8+#0xc8],r4
0b96cc  mov r4,0xcb62
0b96d0  neg r4
0b96d2  mov 0xcb62,r4
0b96d6  jmpr cc_UC,0x0b96e0
0b96d8  LAB_0b96d8: mov r4,r7
0b96da  neg r4
0b96dc  mov [r8+#0xc8],r4
0b96e0  LAB_0b96e0: mov r4,0xcb62
0b96e4  mov [r8+#0xca],r4
0b96e8  movb RL4,#0x0
0b96ea  movb [r8+#0xcc],RL4
0b96ee  jmpr cc_UC,0x0b97a4
0b96f0  LAB_0b96f0: movb RL4,[r8+#0xb8]
0b96f4  cmpb RL4,#0x0
0b96f6  jmpr cc_EQ,0x0b979e
0b96f8  mov r4,[r8+#0x32]
0b96fc  cmp r4,#0x2
0b96fe  jmpr cc_NE,0x0b979e
0b9700  cmp r9,#0xcc6c
0b9704  jmpr cc_NE,0x0b970c
0b9706  movb RL4,[r8+#0x63]
0b970a  movbz r7,RL4
0b970c  LAB_0b970c: cmp r9,#0xcd82
0b9710  jmpr cc_NE,0x0b9724
0b9712  movb RL4,[r8+#0x63]
0b9716  cmpb RL4,#0x0
0b9718  jmpr cc_NE,0x0b9720
0b971a  jmpr cc_UC,0x0b971c
0b971c  LAB_0b971c: mov r4,#0x1
0b971e  jmpr cc_UC,0x0b9722
0b9720  LAB_0b9720: mov r4,#0x0
0b9722  LAB_0b9722: mov r7,r4
0b9724  LAB_0b9724: mov r4,[r6]
0b9726  movb RL5,[r4]
0b9728  movbz r12,RL5
0b972a  movbz r13,0x1854
0b972e  calls 0x099064
0b9732  mov r5,r8
0b9734  add r5,#0x14
0b9738  movb RL3,[r5]
0b973a  cmpb RL3,RL4
0b973c  jmpr cc_UGT,0x0b9742
0b973e  cmp r7,#0x0
0b9740  jmpr cc_NE,0x0b976a
0b9742  LAB_0b9742: mov r4,[r6+#0x2]
0b9746  movb RL5,[r4]
0b9748  movbz r12,RL5
0b974a  movbz r13,0x1854
0b974e  calls 0x09853e
0b9752  movbz r13,RL4
0b9754  mov r4,[r6]
0b9756  movb RL5,[r4]
0b9758  movbz r12,RL5
0b975a  calls 0x099064
0b975e  movb RL5,[r8+#0x14]
0b9762  cmpb RL5,RL4
0b9764  jmpr cc_C,0x0b9796
0b9766  cmp r7,#0x0
0b9768  jmpr cc_NE,0x0b9796
0b976a  LAB_0b976a: mov r4,[r6]
0b976c  movb RL5,[r4]
0b976e  movbz r12,RL5
0b9770  movbz r13,0x1854
0b9774  calls 0x099064
0b9778  movb RL5,[r9+#0x4]
0b977c  cmpb RL5,RL4
0b977e  jmpr cc_UGT,0x0b9796
0b9780  mov r1,r8
0b9782  add r1,#0xcd
0b9786  movb RL4,[r1]
0b9788  cmpb RL4,#0xff
0b978c  jmpr cc_NC,0x0b97a4
0b978e  movb RL4,[r1]
0b9790  addb RL4,#0x1
0b9792  movb [r1],RL4
0b9794  jmpr cc_UC,0x0b97a4
0b9796  LAB_0b9796: movb RL4,#0x0
0b9798  movb [r8+#0xcc],RL4
0b979c  jmpr cc_UC,0x0b97a4
0b979e  LAB_0b979e: movb RL4,#0x0
0b97a0  movb [r8+#0xcc],RL4
0b97a4  LAB_0b97a4: mov r4,[r8+#0x32]
0b97a8  movb [r8+#0xcf],RL4
0b97ac  LAB_0b97ac: mov r6,[r0+]
0b97ae  mov r7,[r0+]
0b97b0  mov r8,[r0+]
0b97b2  mov r9,[r0+]
0b97b4  rets
*/
