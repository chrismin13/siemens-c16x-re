// cam_ctrl_track_diag @ 0bb85e  (908 bytes)

/* Per-rev closed-loop cam tracking & slow-response diagnostic (0x92F5C in / 0x92F66 ex) ->
   0bbd20/0bbe38 (S75 twin 0beaf2) */

void cam_ctrl_track_diag(ushort param_1)

{
  short sVar1;
  char cVar2;
  short sVar3;
  short sVar4;
  byte bVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  byte bVar9;
  undefined1 uVar10;
  ushort uVar11;
  undefined2 uVar12;
  
  sVar4 = v_cam_struct_ptr;
  sVar3 = v_cam_param_ptr;
  uVar10 = 0;
  sVar1 = v_cam_ctrl_state;
  if (((sVar1 == 2) && (*(char *)((uint3)(sVar4 + 0xe8U & 0x3fff) + 0xf0000) == '\0')) &&
     (uVar11 = v_cam_flags_b, (uVar11 & 2) == 0)) {
    if (*(char *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined2 *)((uint3)(sVar3 + 0x16U & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0xf0000) = 1;
    }
    uVar8 = lib_sub_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000),
                           *(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000) & 0x3fff)
                            + 0xf0000));
    DAT_00e1a3 = uVar8;
    bVar9 = *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000);
    bVar5 = DAT_00e1a3;
    bVar6 = DAT_00e1a3;
    if (bVar9 == bVar6 || bVar9 < bVar5) {
      *(undefined2 *)((uint3)(sVar3 + 0x16U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar11 = sVar3 + 0x16;
      if (*(ushort *)((uint3)(uVar11 & 0x3fff) + 0xf0000) < (ushort)&DAT_0f1770) {
        *(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000) =
             *(short *)((uint3)(uVar11 & 0x3fff) + 0xf0000) + 1;
      }
    }
    if (*(char *)((uint3)(sVar3 + 0xdU & 0x3fff) + 0xf0000) != '\0') {
      bVar9 = *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000);
      bVar5 = DAT_00e1a3;
      bVar6 = DAT_00e1a3;
      if (bVar9 != bVar6 && bVar5 <= bVar9) {
        bVar9 = *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000);
        bVar5 = DAT_00e1a3;
        bVar6 = DAT_00e1a3;
        if (bVar9 != bVar6 && bVar5 <= bVar9) goto LAB_0bb9f6;
        bVar9 = *(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000);
        bVar5 = DAT_00e1a3;
        bVar6 = DAT_00e1a3;
        if (bVar9 == bVar6 || bVar9 < bVar5) goto LAB_0bb9f6;
        uVar8 = v_rpm_u8;
        uVar7 = DAT_00e2d4;
        uVar11 = lib_map2d_u16_x8y8(0x6f50,uVar8,uVar7);
        if (*(ushort *)((uint3)(sVar3 + 0x16U & 0x3fff) + 0xf0000) < uVar11) goto LAB_0bb9f6;
      }
      bVar9 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000),DAT_0f1858);
      if ((bVar9 < *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000)) ||
         (bVar9 = lib_sub_sat_u8(*(undefined1 *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000),DAT_0f1858)
         , *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) < bVar9)) {
        uVar12 = v_crk_seg_period_sc;
        uVar12 = lib_muldiv_s16_u16_u16_trunc_sat
                           (*(undefined2 *)((uint3)(sVar4 + 0x38U & 0x3fff) + 0xf0000),uVar12,0x400)
        ;
        uVar12 = lib_abs_s16(uVar12);
        uVar12 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0xf0000),uVar12);
        *(undefined2 *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0xf0000) = uVar12;
      }
      else {
        *(undefined2 *)((uint3)(sVar4 + 0xd8U & 0x3fff) + 0xf0000) = 0;
        uVar12 = v_crk_seg_period_sc;
        uVar12 = lib_mul_u16_shrn_sat(uVar12,DAT_0f1858,10);
        uVar12 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar4 + 0xdaU & 0x3fff) + 0xf0000),uVar12);
        *(undefined2 *)((uint3)(sVar4 + 0xdaU & 0x3fff) + 0xf0000) = uVar12;
      }
      uVar11 = sVar4 + 0xd8;
      if (*(ushort *)((uint3)(uVar11 & 0x3fff) + 0xf0000) < DAT_0f184a) {
        if (DAT_0f184a <= *(ushort *)((uint3)(sVar4 + 0xdaU & 0x3fff) + 0xf0000)) {
          uVar10 = 0x10;
          *(undefined2 *)
           ((uint3)(*(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
          *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0;
          *(undefined2 *)((uint3)(sVar4 + 0xdaU & 0x3fff) + 0xf0000) = 0;
        }
      }
      else {
        uVar10 = 0x11;
        *(undefined2 *)
         ((uint3)(*(ushort *)((uint3)(sVar4 + 0xdeU & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000);
        *(undefined2 *)((uint3)(uVar11 & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(sVar4 + 0xdaU & 0x3fff) + 0xf0000) = 0;
      }
    }
  }
  else {
    *(undefined1 *)((uint3)(sVar4 + 0xe4U & 0x3fff) + 0xf0000) = 0;
  }
LAB_0bb9f6:
  cam_track_fault_rep(uVar10);
  uVar11 = PSW;
  *(char *)((uint3)(sVar4 + 0xe3U & 0x3fff) + 0xf0000) = (char)((uVar11 & 0x40) >> 6);
  uVar10 = 0;
  uVar11 = v_cam_flags_b;
  if ((uVar11 & 0x10) == 0) {
    uVar11 = v_cam_flags_b;
    if ((uVar11 & 2) != 0) {
      uVar11 = v_cam_flags_b;
      v_cam_flags_b = uVar11 & 0xfffd;
      DAT_00cc5e = 0;
      DAT_00cd74 = 0;
    }
  }
  else {
    switch(*(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000)) {
    case 0:
      *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0xf0000) =
           *(undefined1 *)
            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
      uVar12 = v_cam_tick_10ms;
      *(undefined2 *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0xf0000) = uVar12;
      uVar11 = v_cam_flags_b;
      v_cam_flags_b = uVar11 | 2;
      *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 1;
      break;
    case 1:
      sVar1 = v_cam_tick_10ms;
      if ((ushort)(sVar1 - *(short *)(sVar4 + 0xdc)) <
          **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000)) {
        bVar9 = lib_sub_sat_u8(*(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                + 0xf0000),DAT_0f1854);
        if (bVar9 <= *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000)) {
          *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          uVar12 = v_cam_tick_10ms;
          *(undefined2 *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0xf0000) = uVar12;
          *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 2;
        }
      }
      else {
        *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 4;
      }
      break;
    case 2:
      sVar1 = v_cam_tick_10ms;
      if ((ushort)(sVar1 - *(short *)(sVar4 + 0xdc)) <
          **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000)) {
        bVar9 = lib_add_sat_u8(*(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) &
                                        0x3fff) + 0xf0000),DAT_0f1854);
        if (*(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) <= bVar9) {
          *(undefined1 *)((uint3)(sVar3 + 0x18U & 0x3fff) + 0xf0000) =
               *(undefined1 *)
                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
          uVar12 = v_cam_tick_10ms;
          *(undefined2 *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0xf0000) = uVar12;
          *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 3;
        }
      }
      else {
        *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 4;
      }
      break;
    case 3:
      sVar1 = v_cam_tick_10ms;
      if ((ushort)(sVar1 - *(short *)((uint3)(sVar4 + 0xdcU & 0x3fff) + 0xf0000)) <
          **(ushort **)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000)) {
        bVar9 = lib_sub_sat_u8(*(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                + 0xf0000),DAT_0f1854);
        if (bVar9 <= *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000)) {
          uVar10 = 0x30;
          *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 5;
        }
      }
      else {
        *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 4;
      }
      break;
    case 4:
      uVar10 = 0x31;
      *(undefined2 *)((uint3)(sVar4 + 0xe0U & 0x3fff) + 0xf0000) = 5;
      break;
    case 5:
      sVar1 = DAT_00cc5e;
      if (((sVar1 == 5) || (cVar2 = v_cam_in_struct, cVar2 != '\0')) &&
         ((sVar1 = DAT_00cd74, sVar1 == 5 || (cVar2 = v_cam_ex_struct, cVar2 != '\0')))) {
        uVar11 = v_cam_flags_b;
        v_cam_flags_b = uVar11 & 0xfffd;
        uVar11 = v_cam_flags_b;
        v_cam_flags_b = uVar11 | 4;
      }
    }
  }
  cam_active_fault_stub(uVar10);
  uVar11 = PSW;
  *(char *)((uint3)(sVar4 + 0xe5U & 0x3fff) + 0xf0000) = (char)((uVar11 & 0x40) >> 6);
  sVar1 = v_cam_ctrl_state;
  if (sVar1 == 2) {
    uVar10 = lib_sub_sat_u8(*(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                             0xf0000),
                            *(undefined1 *)
                             ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0x3fff)
                             + 0xf0000));
    DAT_00e1a3 = uVar10;
    bVar9 = DAT_00e1a3;
    if ((*(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) < bVar9) ||
       (bVar9 = DAT_00e1a3, *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) < bVar9)) {
      *(undefined1 *)((uint3)(sVar4 + 0xe6U & 0x3fff) + 0xf0000) = 0;
    }
    else {
      uVar10 = DAT_00e1a3;
      uVar10 = lib_add_sat_u8(uVar10,DAT_0f1857);
      DAT_00e1a3 = uVar10;
      bVar9 = DAT_00e1a3;
      if ((*(byte *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) < bVar9) &&
         (bVar9 = DAT_00e1a3, *(byte *)((uint3)(sVar4 + 0x14U & 0x3fff) + 0xf0000) < bVar9)) {
        *(undefined1 *)((uint3)(sVar4 + 0xe6U & 0x3fff) + 0xf0000) = 1;
      }
      else {
        *(undefined1 *)((uint3)(sVar4 + 0xe6U & 0x3fff) + 0xf0000) = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0bb85e  mov [-r0],r9
0bb860  mov [-r0],r8
0bb862  mov [-r0],r7
0bb864  mov [-r0],r6
0bb866  mov r7,r12
0bb868  mov r8,0xcdac
0bb86c  mov r9,0xcdaa
0bb870  movb RL6,#0x0
0bb872  mov r4,0xcb58
0bb876  cmp r4,#0x2
0bb878  jmpa cc_NE,0x0bb9f0
0bb87c  movb RL4,[r8+#0xe8]
0bb880  cmpb RL4,#0x0
0bb882  jmpa cc_NE,0x0bb9f0
0bb886  jnb 0xfd42.0x1,0x0bb88e
0bb88a  jmpa cc_UC,0x0bb9f0
0bb88e  LAB_0bb88e: mov r1,r8
0bb890  add r1,#0xe4
0bb894  movb RL4,[r1]
0bb896  cmpb RL4,#0x0
0bb898  jmpr cc_NE,0x0bb8a4
0bb89a  mov r4,#0x0
0bb89c  mov [r9+#0x16],r4
0bb8a0  movb RL4,#0x1
0bb8a2  movb [r1],RL4
0bb8a4  LAB_0bb8a4: mov r4,[r7]
0bb8a6  movb RL5,[r4]
0bb8a8  movbz r12,RL5
0bb8aa  mov r4,[r7+#0x8]
0bb8ae  movb RL5,[r4]
0bb8b0  movbz r13,RL5
0bb8b2  calls 0x099064
0bb8b6  movb 0xe1a3,RL4
0bb8ba  mov r4,r9
0bb8bc  add r4,#0x4
0bb8be  movb RL5,[r4]
0bb8c0  cmpb RL5,0xe1a3
0bb8c4  jmpr cc_ULE,0x0bb8dc
0bb8c6  mov r1,r9
0bb8c8  add r1,#0x16
0bb8cc  mov r4,[r1]
0bb8ce  cmp r4,#0x1770
0bb8d2  jmpr cc_NC,0x0bb8e2
0bb8d4  mov r4,[r1]
0bb8d6  add r4,#0x1
0bb8d8  mov [r1],r4
0bb8da  jmpr cc_UC,0x0bb8e2
0bb8dc  LAB_0bb8dc: mov r4,#0x0
0bb8de  mov [r9+#0x16],r4
0bb8e2  LAB_0bb8e2: movb RL4,[r9+#0xd]
0bb8e6  cmpb RL4,#0x0
0bb8e8  jmpa cc_EQ,0x0bb9f6
0bb8ec  movb RL4,[r9+#0x4]
0bb8f0  cmpb RL4,0xe1a3
0bb8f4  jmpr cc_ULE,0x0bb926
0bb8f6  movb RL4,[r8+#0x14]
0bb8fa  cmpb RL4,0xe1a3
0bb8fe  jmpa cc_UGT,0x0bb9f6
0bb902  movb RL4,[r9+#0x4]
0bb906  cmpb RL4,0xe1a3
0bb90a  jmpa cc_ULE,0x0bb9f6
0bb90e  mov r12,#0x6f50
0bb912  movbz r13,0xe2c0
0bb916  movbz r14,0xe2d4
0bb91a  calls 0x097e3e
0bb91e  mov r5,[r9+#0x16]
0bb922  cmp r5,r4
0bb924  jmpr cc_C,0x0bb9f6
0bb926  LAB_0bb926: movb RL4,[r9+#0x4]
0bb92a  movbz r12,RL4
0bb92c  movbz r13,0x1858
0bb930  calls 0x09853e
0bb934  mov r5,r8
0bb936  add r5,#0x14
0bb93a  movb RL3,[r5]
0bb93c  cmpb RL3,RL4
0bb93e  jmpr cc_UGT,0x0bb956
0bb940  movb RL4,[r9+#0x4]
0bb944  movbz r12,RL4
0bb946  movbz r13,0x1858
0bb94a  calls 0x099064
0bb94e  movb RL5,[r8+#0x14]
0bb952  cmpb RL5,RL4
0bb954  jmpr cc_NC,0x0bb984
0bb956  LAB_0bb956: mov r12,[r8+#0x38]
0bb95a  mov r13,0xd19e
0bb95e  mov r14,#0x400
0bb962  calls 0x098b66
0bb966  mov r12,r4
0bb968  calls 0x098f44
0bb96c  mov r13,r4
0bb96e  mov r4,r8
0bb970  add r4,#0xd8
0bb974  mov r12,[r4]
0bb976  calls 0x09854e
0bb97a  mov r5,r8
0bb97c  add r5,#0xd8
0bb980  mov [r5],r4
0bb982  jmpr cc_UC,0x0bb9ae
0bb984  LAB_0bb984: mov r4,#0x0
0bb986  mov [r8+#0xd8],r4
0bb98a  mov r12,0xd19e
0bb98e  movbz r13,0x1858
0bb992  mov r14,#0xa
0bb994  calls 0x098cda
0bb998  mov r13,r4
0bb99a  mov r4,r8
0bb99c  add r4,#0xda
0bb9a0  mov r12,[r4]
0bb9a2  calls 0x09854e
0bb9a6  mov r5,r8
0bb9a8  add r5,#0xda
0bb9ac  mov [r5],r4
0bb9ae  LAB_0bb9ae: mov r1,r8
0bb9b0  add r1,#0xd8
0bb9b4  mov r4,[r1]
0bb9b6  cmp r4,0x184a
0bb9ba  jmpr cc_C,0x0bb9d0
0bb9bc  movb RL6,#0x11
0bb9c0  mov r4,[r8+#0xde]
0bb9c4  mov [r4],[r1]
0bb9c6  mov r4,#0x0
0bb9c8  mov [r1],r4
0bb9ca  mov [r8+#0xda],r4
0bb9ce  jmpr cc_UC,0x0bb9f6
0bb9d0  LAB_0bb9d0: mov r2,r8
0bb9d2  add r2,#0xda
0bb9d6  mov r4,[r2]
0bb9d8  cmp r4,0x184a
0bb9dc  jmpr cc_C,0x0bb9f6
0bb9de  movb RL6,#0x10
0bb9e2  mov r4,[r8+#0xde]
0bb9e6  mov [r4],[r1]
0bb9e8  mov r4,#0x0
0bb9ea  mov [r1],r4
0bb9ec  mov [r2],r4
0bb9ee  jmpr cc_UC,0x0bb9f6
0bb9f0  LAB_0bb9f0: movb RL4,#0x0
0bb9f2  movb [r8+#0xe4],RL4
0bb9f6  LAB_0bb9f6: movbz r12,RL6
0bb9f8  calls 0x0bbd20
0bb9fc  movb RL4,#0x0
0bb9fe  bmov r4.0x0,0xff10.0x6
0bba02  movb [r8+#0xe3],RL4
0bba06  movb RL6,#0x0
0bba08  jb 0xfd42.0x4,0x0bba10
0bba0c  jmpa cc_UC,0x0bbb50
0bba10  LAB_0bba10: mov r4,r8
0bba12  add r4,#0xe0
0bba16  mov r5,[r4]
0bba18  cmp r5,#0x5
0bba1a  jmpa cc_UGT,0x0bbb5e
0bba1e  shl r5,#0x1
0bba20  add r5,#0x6f70
0bba24  mov r5,[r5]
0bba26  switchD: jmpi cc_UC,[r5]
0bba28  caseD_0: mov r4,[r7]
0bba2a  movb RL5,[r4]
0bba2c  movb [r9+#0x18],RL5
0bba30  mov r4,0xcdae
0bba34  mov [r8+#0xdc],r4
0bba38  bset 0xfd42.0x1
0bba3a  mov r4,#0x1
0bba3c  mov [r8+#0xe0],r4
0bba40  jmpa cc_UC,0x0bbb5e
0bba44  caseD_5: mov r4,0xcc5e
0bba48  cmp r4,#0x5
0bba4a  jmpr cc_EQ,0x0bba56
0bba4c  movb RL4,0xcb7e
0bba50  cmpb RL4,#0x0
0bba52  jmpa cc_EQ,0x0bbb5e
0bba56  LAB_0bba56: mov r4,0xcd74
0bba5a  cmp r4,#0x5
0bba5c  jmpr cc_EQ,0x0bba68
0bba5e  movb RL4,0xcc94
0bba62  cmpb RL4,#0x0
0bba64  jmpa cc_EQ,0x0bbb5e
0bba68  LAB_0bba68: bclr 0xfd42.0x1
0bba6a  bset 0xfd42.0x2
0bba6c  jmpa cc_UC,0x0bbb5e
0bba70  caseD_1: mov r2,[r7+#0x6]
0bba74  mov r3,r8
0bba76  add r3,#0xdc
0bba7a  mov r4,0xcdae
0bba7e  sub r4,[r3]
0bba80  cmp r4,[r2]
0bba82  jmpr cc_NC,0x0bbab4
0bba84  mov r4,[r7]
0bba86  movb RL5,[r4]
0bba88  movbz r12,RL5
0bba8a  movbz r13,0x1854
0bba8e  calls 0x099064
0bba92  movb RL5,[r8+#0x14]
0bba96  cmpb RL5,RL4
0bba98  jmpr cc_C,0x0bbb5e
0bba9a  mov r4,[r7+#0x4]
0bba9e  movb RL5,[r4]
0bbaa0  movb [r9+#0x18],RL5
0bbaa4  mov r4,0xcdae
0bbaa8  mov [r8+#0xdc],r4
0bbaac  mov r4,#0x2
0bbaae  mov [r8+#0xe0],r4
0bbab2  jmpr cc_UC,0x0bbb5e
0bbab4  LAB_0bbab4: mov r4,#0x4
0bbab6  mov [r8+#0xe0],r4
0bbaba  jmpr cc_UC,0x0bbb5e
0bbabc  caseD_2: mov r2,[r7+#0x6]
0bbac0  mov r3,r8
0bbac2  add r3,#0xdc
0bbac6  mov r4,0xcdae
0bbaca  sub r4,[r3]
0bbacc  cmp r4,[r2]
0bbace  jmpr cc_NC,0x0bbb00
0bbad0  mov r4,[r7+#0x4]
0bbad4  movb RL5,[r4]
0bbad6  movbz r12,RL5
0bbad8  movbz r13,0x1854
0bbadc  calls 0x09853e
0bbae0  movb RL5,[r8+#0x14]
0bbae4  cmpb RL5,RL4
0bbae6  jmpr cc_UGT,0x0bbb5e
0bbae8  mov r4,[r7]
0bbaea  movb RL5,[r4]
0bbaec  movb [r9+#0x18],RL5
0bbaf0  mov r4,0xcdae
0bbaf4  mov [r8+#0xdc],r4
0bbaf8  mov r4,#0x3
0bbafa  mov [r8+#0xe0],r4
0bbafe  jmpr cc_UC,0x0bbb5e
0bbb00  LAB_0bbb00: mov r4,#0x4
0bbb02  mov [r8+#0xe0],r4
0bbb06  jmpr cc_UC,0x0bbb5e
0bbb08  caseD_3: mov r2,[r7+#0x6]
0bbb0c  mov r4,[r8+#0xdc]
0bbb10  mov r5,0xcdae
0bbb14  sub r5,r4
0bbb16  cmp r5,[r2]
0bbb18  jmpr cc_NC,0x0bbb3c
0bbb1a  mov r4,[r7]
0bbb1c  movb RL5,[r4]
0bbb1e  movbz r12,RL5
0bbb20  movbz r13,0x1854
0bbb24  calls 0x099064
0bbb28  movb RL5,[r8+#0x14]
0bbb2c  cmpb RL5,RL4
0bbb2e  jmpr cc_C,0x0bbb5e
0bbb30  movb RL6,#0x30
0bbb34  mov r4,#0x5
0bbb36  mov [r8+#0xe0],r4
0bbb3a  jmpr cc_UC,0x0bbb5e
0bbb3c  LAB_0bbb3c: mov r4,#0x4
0bbb3e  mov [r8+#0xe0],r4
0bbb42  jmpr cc_UC,0x0bbb5e
0bbb44  caseD_4: movb RL6,#0x31
0bbb48  mov r4,#0x5
0bbb4a  mov [r8+#0xe0],r4
0bbb4e  jmpr cc_UC,0x0bbb5e
0bbb50  LAB_0bbb50: jnb 0xfd42.0x1,0x0bbb5e
0bbb54  bclr 0xfd42.0x1
0bbb56  mov 0xcc5e,0xff1c
0bbb5a  mov 0xcd74,0xff1c
0bbb5e  default: movbz r12,RL6
0bbb60  calls 0x0bbe38
0bbb64  movb RL4,#0x0
0bbb66  bmov r4.0x0,0xff10.0x6
0bbb6a  movb [r8+#0xe5],RL4
0bbb6e  mov r4,0xcb58
0bbb72  cmp r4,#0x2
0bbb74  jmpr cc_NE,0x0bbbe0
0bbb76  mov r5,[r7]
0bbb78  movb RL4,[r5]
0bbb7a  movbz r12,RL4
0bbb7c  mov r4,[r7+#0x2]
0bbb80  movb RL5,[r4]
0bbb82  movbz r13,RL5
0bbb84  calls 0x099064
0bbb88  movb 0xe1a3,RL4
0bbb8c  mov r4,r9
0bbb8e  add r4,#0x4
0bbb90  movb RL5,[r4]
0bbb92  cmpb RL5,0xe1a3
0bbb96  jmpr cc_C,0x0bbbd2
0bbb98  mov r4,r8
0bbb9a  add r4,#0x14
0bbb9e  movb RL5,[r4]
0bbba0  cmpb RL5,0xe1a3
0bbba4  jmpr cc_C,0x0bbbd2
0bbba6  movbz r12,0xe1a3
0bbbaa  movbz r13,0x1857
0bbbae  calls 0x09853e
0bbbb2  movb 0xe1a3,RL4
0bbbb6  movb RL5,[r9+#0x4]
0bbbba  cmpb RL5,0xe1a3
0bbbbe  jmpr cc_NC,0x0bbbca
0bbbc0  movb RL5,[r8+#0x14]
0bbbc4  cmpb RL5,0xe1a3
0bbbc8  jmpr cc_C,0x0bbbda
0bbbca  LAB_0bbbca: movb RL4,#0x0
0bbbcc  movb [r8+#0xe6],RL4
0bbbd0  jmpr cc_UC,0x0bbbe0
0bbbd2  LAB_0bbbd2: movb RL4,#0x0
0bbbd4  movb [r8+#0xe6],RL4
0bbbd8  jmpr cc_UC,0x0bbbe0
0bbbda  LAB_0bbbda: movb RL4,#0x1
0bbbdc  movb [r8+#0xe6],RL4
0bbbe0  LAB_0bbbe0: mov r6,[r0+]
0bbbe2  mov r7,[r0+]
0bbbe4  mov r8,[r0+]
0bbbe6  mov r9,[r0+]
0bbbe8  rets
*/
