// cam_drift_meas @ 0aa464  (708 bytes)

/* per cam phaser in state 2 (0xD3EA==2): after >= m_cam_drift_min_cnt(9098C) edges in phase
   +0x36==3, computes |+0x12 - +0xb6|/dt (0dfe7e), maps drift speed via 90984 (78322, 0..2.0% Q16
   duty) -> 0xCC6A -> signed hold-duty step +0xb2 (input to 0aa368); enabled while oil <= 703C7 (160
   C) or rpm >= 7024C (0) */

void cam_drift_meas(ushort param_1)

{
  byte *pbVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  short sVar9;
  short sVar10;
  byte bVar11;
  undefined1 uVar12;
  undefined2 uVar13;
  ushort uVar14;
  char cVar15;
  undefined4 uVar16;
  
  sVar10 = v_cam_struct_ptr;
  sVar9 = v_cam_param_ptr;
  cVar15 = '\0';
  uVar6 = v_cam_struct_ptr + 0xb9;
  if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) == '\0') {
    if ((v_cam_ctrl_state == 2) &&
       ((v_oil_temp <= c_cam_adapt_oil_max || (c_cam_adapt_rpm_min <= v_rpm32)))) {
      *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 1;
    }
  }
  else if ((v_cam_ctrl_state != 2) ||
          ((c_cam_adapt_oil_max < v_oil_temp && (v_rpm32 < c_cam_adapt_rpm_min)))) {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0xb4U & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 0;
  }
  if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) == '\0') {
    return;
  }
  uVar6 = sVar10 + 0xb4;
  if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) == '\0') {
    if ((*(char *)((uint3)(sVar10 + 0xb7U & 0x3fff) + 0x70000) == '\x01') &&
       (*(short *)((uint3)(sVar10 + 0x36U & 0x3fff) + 0x70000) == 2)) {
      *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 1;
      uVar13 = *(undefined2 *)((uint3)(sVar10 + 4U & 0x3fff) + 0x70000);
      *(undefined2 *)((uint3)(sVar10 + 0xaeU & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar10 + 6U & 0x3fff) + 0x70000);
      *(undefined2 *)((uint3)(sVar10 + 0xacU & 0x3fff) + 0x70000) = uVar13;
      *(undefined1 *)((uint3)(sVar10 + 0xb6U & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(sVar10 + 0x12U & 0x3fff) + 0x70000);
      *(undefined1 *)((uint3)(sVar10 + 0xb5U & 0x3fff) + 0x70000) = 0;
      *(undefined2 *)((uint3)(sVar10 + 0xb2U & 0x3fff) + 0x70000) = 0;
    }
    goto LAB_0aa714;
  }
  if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) == '\0') goto LAB_0aa714;
  if ((*(short *)((uint3)(sVar10 + 0x36U & 0x3fff) + 0x70000) == 3) &&
     (bVar11 = lib_map1d_u8_x8(0x898c,v_rpm32),
     bVar11 <= *(byte *)((uint3)(sVar10 + 0xb5U & 0x3fff) + 0x70000))) {
    uVar7 = sVar10 + 0xac;
    uVar14 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000);
    uVar8 = sVar10 + 4;
    uVar2 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
    if (*(short *)((uint3)(sVar10 + 0xaeU & 0x3fff) + 0x70000) -
        *(short *)((uint3)(sVar10 + 6U & 0x3fff) + 0x70000) == (ushort)(uVar14 < uVar2) &&
        uVar14 == uVar2) {
      uVar14 = 0;
    }
    else {
      uVar14 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000);
      uVar4 = *(ushort *)((uint3)(sVar10 + 0xaeU & 0x3fff) + 0x70000);
      uVar2 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
      uVar5 = *(ushort *)((uint3)(sVar10 + 6U & 0x3fff) + 0x70000);
      if (uVar4 - uVar5 == (ushort)(uVar14 < uVar2) && uVar14 == uVar2 ||
          (uVar4 < uVar5 || uVar4 == uVar5 && uVar14 < uVar2)) {
        uVar14 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
        uVar2 = *(ushort *)((uint3)(uVar7 & 0x3fff) + 0x70000);
        DAT_00cc6c = uVar14 - uVar2;
        DAT_00cc6e = (*(short *)((uint3)(sVar10 + 6U & 0x3fff) + 0x70000) -
                     *(short *)((uint3)(sVar10 + 0xaeU & 0x3fff) + 0x70000)) -
                     (ushort)(uVar14 < uVar2);
      }
      else {
        sVar3 = *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000);
        uVar2 = -(sVar3 + -1) - 1;
        uVar14 = *(ushort *)((uint3)(uVar8 & 0x3fff) + 0x70000);
        DAT_00cc6c = uVar2 + uVar14;
        DAT_00cc6e = (-1 - (*(short *)((uint3)(sVar10 + 0xaeU & 0x3fff) + 0x70000) -
                           (ushort)(sVar3 == 0))) +
                     *(short *)((uint3)(sVar10 + 6U & 0x3fff) + 0x70000) +
                     (ushort)CARRY2(uVar2,uVar14);
      }
      uVar12 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar10 + 0x12U & 0x3fff) + 0x70000),
                              *(undefined1 *)((uint3)(sVar10 + 0xb6U & 0x3fff) + 0x70000));
      lib_mul_u32_u16_sat(0xdc6c,2,uVar12);
      uVar16 = lib_div_u32();
      uVar13 = lib_u32_to_u16_sat((short)uVar16,(short)((uint)uVar16 >> 0x10));
      uVar14 = lib_u16_to_u8_sat(uVar13);
      uVar14 = uVar14 & 0xff;
    }
    v_cam_drift_corr = lib_step1d_u16_x8(0x8984,uVar14);
    if (sVar9 == -0x2afc) {
      if (*(byte *)((uint3)(sVar10 + 0xb6U & 0x3fff) + 0x70000) <
          *(byte *)((uint3)(sVar10 + 0x12U & 0x3fff) + 0x70000)) {
        *(ushort *)((uint3)(sVar10 + 0xb0U & 0x3fff) + 0x70000) = uVar14;
      }
      else {
        *(ushort *)((uint3)(sVar10 + 0xb0U & 0x3fff) + 0x70000) = -uVar14;
        v_cam_drift_corr = -v_cam_drift_corr;
      }
    }
    if (sVar9 == -0x29c8) {
      if (*(byte *)((uint3)(sVar10 + 0x12U & 0x3fff) + 0x70000) <
          *(byte *)((uint3)(sVar10 + 0xb6U & 0x3fff) + 0x70000)) {
        *(ushort *)((uint3)(sVar10 + 0xb0U & 0x3fff) + 0x70000) = uVar14;
        v_cam_drift_corr = -v_cam_drift_corr;
      }
      else {
        *(ushort *)((uint3)(sVar10 + 0xb0U & 0x3fff) + 0x70000) = -uVar14;
      }
    }
    *(short *)((uint3)(sVar10 + 0xb2U & 0x3fff) + 0x70000) = v_cam_drift_corr;
  }
  else if ((*(char *)((uint3)(sVar10 + 0xa0U & 0x3fff) + 0x70000) != '\0') &&
          (*(short *)(sVar10 + 0x36U) == 2)) {
    if (sVar9 == -0x2afc) {
      cVar15 = *(char *)((uint3)(sVar10 + 0x67U & 0x3fff) + 0x70000);
    }
    if (sVar9 == -0x29c8) {
      cVar15 = *(char *)((uint3)(sVar10 + 0x67U & 0x3fff) + 0x70000) == '\0';
    }
    bVar11 = lib_sub_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                             0x70000),c_cam_err_deadband._1_1_);
    if ((bVar11 < *(byte *)(sVar10 + 0x12)) || (cVar15 == '\0')) {
      uVar12 = lib_add_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) &
                                       0x3fff) + 0x70000),c_cam_err_deadband._1_1_);
      bVar11 = lib_sub_sat_u8(*(undefined1 *)
                               ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                               0x70000),uVar12);
      pbVar1 = (byte *)(sVar10 + 0x12);
      if ((bVar11 != *pbVar1 && *pbVar1 <= bVar11) || (cVar15 != '\0')) goto LAB_0aa710;
    }
    bVar11 = lib_sub_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                             0x70000),c_cam_err_deadband._1_1_);
    if (*(byte *)((uint3)(sVar9 + 4U & 0x3fff) + 0x70000) <= bVar11) {
      uVar6 = sVar10 + 0xb5;
      if (*(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) != -1) {
        *(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar6 & 0x3fff) + 0x70000) + '\x01';
      }
      goto LAB_0aa714;
    }
  }
LAB_0aa710:
  *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 0;
LAB_0aa714:
  *(char *)((uint3)(sVar10 + 0xb7U & 0x3fff) + 0x70000) =
       (char)*(undefined2 *)((uint3)(sVar10 + 0x36U & 0x3fff) + 0x70000);
  return;
}


/* ---- disassembly ----
0aa464  mov [-r0],r9
0aa466  mov [-r0],r8
0aa468  mov [-r0],r7
0aa46a  mov [-r0],r6
0aa46c  mov r8,#0x0
0aa46e  mov r6,0xd676
0aa472  mov r9,0xd674
0aa476  mov r13,r6
0aa478  add r13,#0xb9
0aa47c  movb RL1,[r13]
0aa47e  jmpr cc_NE,0x0aa4a2
0aa480  mov r14,0xd3ea
0aa484  cmp r14,#0x2
0aa486  jmpr cc_NE,0x0aa4c6
0aa488  movb RL1,0xcb19
0aa48c  cmpb RL1,0x3c7
0aa490  jmpr cc_ULE,0x0aa49c
0aa492  movb RL2,0xcada
0aa496  cmpb RL2,0x24c
0aa49a  jmpr cc_C,0x0aa4c6
0aa49c  LAB_0aa49c: movb RL7,#0x1
0aa49e  movb [r13],RL7
0aa4a0  jmpr cc_UC,0x0aa4c6
0aa4a2  LAB_0aa4a2: mov r7,0xd3ea
0aa4a6  cmp r7,#0x2
0aa4a8  jmpr cc_NE,0x0aa4be
0aa4aa  movb RL1,0xcb19
0aa4ae  cmpb RL1,0x3c7
0aa4b2  jmpr cc_ULE,0x0aa4c6
0aa4b4  movb RL2,0xcada
0aa4b8  cmpb RL2,0x24c
0aa4bc  jmpr cc_NC,0x0aa4c6
0aa4be  LAB_0aa4be: movb RL7,#0x0
0aa4c0  movb [r6+#0xb4],RL7
0aa4c4  movb [r13],RL7
0aa4c6  LAB_0aa4c6: movb RL7,[r13]
0aa4c8  jmpa cc_EQ,0x0aa71e
0aa4cc  mov r7,r6
0aa4ce  add r7,#0xb4
0aa4d2  movb RL1,[r7]
0aa4d4  jmpr cc_NE,0x0aa51a
0aa4d6  movb RL1,[r6+#0xb7]
0aa4da  cmpb RL1,#0x1
0aa4dc  jmpa cc_NE,0x0aa714
0aa4e0  mov r8,[r6+#0x36]
0aa4e4  cmp r8,#0x2
0aa4e6  jmpa cc_NE,0x0aa714
0aa4ea  movb RL1,#0x1
0aa4ec  movb [r7],RL1
0aa4ee  mov r8,r6
0aa4f0  add r8,#0x4
0aa4f2  mov r9,[r8+]
0aa4f4  mov r7,[r8]
0aa4f6  mov r8,r6
0aa4f8  add r8,#0xac
0aa4fc  mov [r8+#0x2],r7
0aa500  mov [r8],r9
0aa502  movb RL7,[r6+#0x12]
0aa506  movb [r6+#0xb6],RL7
0aa50a  movb RL7,#0x0
0aa50c  movb [r6+#0xb5],RL7
0aa510  mov r8,#0x0
0aa512  mov [r6+#0xb2],r8
0aa516  jmpa cc_UC,0x0aa714
0aa51a  LAB_0aa51a: movb RL1,[r7]
0aa51c  jmpa cc_EQ,0x0aa714
0aa520  mov r13,r6
0aa522  add r13,#0x36
0aa526  mov r14,[r13]
0aa528  cmp r14,#0x3
0aa52a  jmpa cc_NE,0x0aa652
0aa52e  mov [-r0],r12
0aa530  mov [-r0],r13
0aa532  mov r12,#0x898c
0aa536  movbz r13,0xcada
0aa53a  calls 0x0a349a
0aa53e  movb RL1,[r6+#0xb5]
0aa542  mov r13,[r0+]
0aa544  mov r12,[r0+]
0aa546  cmpb RL4,RL1
0aa548  jmpa cc_UGT,0x0aa652
0aa54c  mov r13,r6
0aa54e  add r13,#0xac
0aa552  mov r8,[r13]
0aa554  mov r14,[r13+#0x2]
0aa558  mov r12,r6
0aa55a  add r12,#0x4
0aa55c  mov r15,[r12]
0aa55e  mov r1,[r12+#0x2]
0aa562  sub r8,r15
0aa564  subc r14,r1
0aa566  jmpr cc_NE,0x0aa56e
0aa568  mov r8,#0x0
0aa56a  jmpa cc_UC,0x0aa5f2
0aa56e  LAB_0aa56e: mov r8,[r13]
0aa570  mov r14,[r13+#0x2]
0aa574  mov r15,[r12]
0aa576  mov r1,[r12+#0x2]
0aa57a  sub r8,r15
0aa57c  subc r14,r1
0aa57e  jmpr cc_ULE,0x0aa5a6
0aa580  mov r8,[r13+]
0aa582  mov r14,[r13]
0aa584  sub r8,#0x1
0aa586  subc r14,#0x0
0aa588  mov r13,#0xffff
0aa58c  mov r15,#0xffff
0aa590  sub r13,r8
0aa592  subc r15,r14
0aa594  mov r8,[r12+]
0aa596  mov r14,[r12]
0aa598  add r13,r8
0aa59a  addc r15,r14
0aa59c  mov 0xcc6c,r13
0aa5a0  mov 0xcc6e,r15
0aa5a4  jmpr cc_UC,0x0aa5ba
0aa5a6  LAB_0aa5a6: mov r8,[r12+]
0aa5a8  mov r14,[r12]
0aa5aa  mov r12,[r13+]
0aa5ac  mov r15,[r13]
0aa5ae  sub r8,r12
0aa5b0  subc r14,r15
0aa5b2  mov 0xcc6c,r8
0aa5b6  mov 0xcc6e,r14
0aa5ba  LAB_0aa5ba: movb RL1,[r6+#0x12]
0aa5be  movbz r12,RL1
0aa5c0  movb RL1,[r6+#0xb6]
0aa5c4  movbz r13,RL1
0aa5c6  calls 0x0a4e82
0aa5ca  movbz r14,RL4
0aa5cc  mov r12,#0xdc6c
0aa5d0  mov r13,#0x2
0aa5d2  calls 0x0a4b96
0aa5d6  mov r10,0xcc6c
0aa5da  mov r11,0xcc6e
0aa5de  calls 0x0dfe7e
0aa5e2  mov r12,r4
0aa5e4  mov r13,r5
0aa5e6  calls 0x0a4cae
0aa5ea  mov r12,r4
0aa5ec  calls 0x0a4c94
0aa5f0  movbz r8,RL4
0aa5f2  LAB_0aa5f2: mov r12,#0x8984
0aa5f6  mov r13,r8
0aa5f8  calls 0x0a404a
0aa5fc  mov 0xcc6a,r4
0aa600  cmp r9,#0xd504
0aa604  jmpr cc_NE,0x0aa62a
0aa606  movb RL1,[r6+#0x12]
0aa60a  movb RL2,[r6+#0xb6]
0aa60e  cmpb RL1,RL2
0aa610  jmpr cc_ULE,0x0aa618
0aa612  mov [r6+#0xb0],r8
0aa616  jmpr cc_UC,0x0aa62a
0aa618  LAB_0aa618: mov r12,r8
0aa61a  neg r12
0aa61c  mov [r6+#0xb0],r12
0aa620  mov r12,0xcc6a
0aa624  neg r12
0aa626  mov 0xcc6a,r12
0aa62a  LAB_0aa62a: cmp r9,#0xd638
0aa62e  jmpa cc_NE,0x0aa708
0aa632  movb RL1,[r6+#0x12]
0aa636  movb RL2,[r6+#0xb6]
0aa63a  cmpb RL1,RL2
0aa63c  jmpa cc_NC,0x0aa702
0aa640  mov [r6+#0xb0],r8
0aa644  mov r8,0xcc6a
0aa648  neg r8
0aa64a  mov 0xcc6a,r8
0aa64e  jmpa cc_UC,0x0aa708
0aa652  LAB_0aa652: movb RL1,[r6+#0xa0]
0aa656  jmpa cc_EQ,0x0aa710
0aa65a  mov r13,[r13]
0aa65c  cmp r13,#0x2
0aa65e  jmpa cc_NE,0x0aa710
0aa662  cmp r9,#0xd504
0aa666  jmpr cc_NE,0x0aa66e
0aa668  movb RL1,[r6+#0x67]
0aa66c  movbz r8,RL1
0aa66e  LAB_0aa66e: cmp r9,#0xd638
0aa672  jmpr cc_NE,0x0aa682
0aa674  movb RL1,[r6+#0x67]
0aa678  jmpr cc_NE,0x0aa67e
0aa67a  mov r13,#0x1
0aa67c  jmpr cc_UC,0x0aa680
0aa67e  LAB_0aa67e: mov r13,#0x0
0aa680  LAB_0aa680: mov r8,r13
0aa682  LAB_0aa682: mov [-r0],r12
0aa684  mov r13,[r12]
0aa686  movb RL1,[r13]
0aa688  movbz r12,RL1
0aa68a  movbz r13,0xf4
0aa68e  calls 0x0a4e94
0aa692  mov r13,r6
0aa694  add r13,#0x12
0aa698  mov r1,r13
0aa69a  mov r12,[r0+]
0aa69c  cmpb RL4,[r1]
0aa69e  jmpr cc_C,0x0aa6a4
0aa6a0  cmp r8,#0x0
0aa6a2  jmpr cc_NE,0x0aa6d6
0aa6a4  LAB_0aa6a4: mov [-r0],r12
0aa6a6  mov [-r0],r13
0aa6a8  mov r14,[r12+#0x2]
0aa6ac  movb RL1,[r14]
0aa6ae  movbz r12,RL1
0aa6b0  movbz r13,0xf4
0aa6b4  calls 0x0a42ce
0aa6b8  movbz r13,RL4
0aa6ba  mov r12,[r0+#0x2]
0aa6be  mov r14,[r12]
0aa6c0  movb RL1,[r14]
0aa6c2  movbz r12,RL1
0aa6c4  calls 0x0a4e94
0aa6c8  mov r13,[r0+]
0aa6ca  mov r1,r13
0aa6cc  mov r12,[r0+]
0aa6ce  cmpb RL4,[r1]
0aa6d0  jmpr cc_UGT,0x0aa710
0aa6d2  cmp r8,#0x0
0aa6d4  jmpr cc_NE,0x0aa710
0aa6d6  LAB_0aa6d6: mov r8,[r12]
0aa6d8  movb RL1,[r8]
0aa6da  movbz r12,RL1
0aa6dc  movbz r13,0xf4
0aa6e0  calls 0x0a4e94
0aa6e4  movb RL1,[r9+#0x4]
0aa6e8  cmpb RL4,RL1
0aa6ea  jmpr cc_C,0x0aa710
0aa6ec  mov r12,r6
0aa6ee  add r12,#0xb5
0aa6f2  movb RL7,[r12]
0aa6f4  cmpb RL7,#0xff
0aa6f8  jmpr cc_NC,0x0aa714
0aa6fa  movb RL7,[r12]
0aa6fc  addb RL7,#0x1
0aa6fe  movb [r12],RL7
0aa700  jmpr cc_UC,0x0aa714
0aa702  LAB_0aa702: neg r8
0aa704  mov [r6+#0xb0],r8
0aa708  LAB_0aa708: mov r8,0xcc6a
0aa70c  mov [r6+#0xb2],r8
0aa710  LAB_0aa710: movb RL1,#0x0
0aa712  movb [r7],RL1
0aa714  LAB_0aa714: mov r8,[r6+#0x36]
0aa718  mov r7,r8
0aa71a  movb [r6+#0xb7],RL7
0aa71e  LAB_0aa71e: mov r6,[r0+]
0aa720  mov r7,[r0+]
0aa722  mov r8,[r0+]
0aa724  mov r9,[r0+]
0aa726  rets
*/
