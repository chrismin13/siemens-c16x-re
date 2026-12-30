// cam_hold_adapt_learn @ 0b937a  (286 bytes)

/* Updates 16-bin solenoid-temp hold-duty table (0xC2DE/0xC2FE) clamped to [0xF1A96,0xF1A94]
   (34..66% Q16; S75 twin 0aa368) */

void cam_hold_adapt_learn(void)

{
  short sVar1;
  short sVar2;
  undefined1 uVar3;
  ushort uVar4;
  bool bVar5;
  undefined2 uVar6;
  
  bVar5 = false;
  sVar2 = v_cam_struct_ptr;
  sVar1 = v_cam_ctrl_state;
  if (sVar1 == 2) {
    if (*(char *)((uint3)(sVar2 + 0xc2U & 0x3fff) + 0xf0000) == '\0') {
      *(undefined1 *)((uint3)(sVar2 + 0xc2U & 0x3fff) + 0xf0000) = 1;
      *(undefined1 *)((uint3)(sVar2 + 0xc1U & 0x3fff) + 0xf0000) = 1;
      *(undefined1 *)((uint3)(sVar2 + 0xc0U & 0x3fff) + 0xf0000) = 1;
    }
    if ((sVar2 == -0x3482) && (uVar4 = v_cam_flags_b, (uVar4 & 0x4000) == 0)) {
      bVar5 = true;
    }
    if ((sVar2 == -0x336c) && (uVar4 = v_cam_flags_b, (uVar4 & 0x8000) == 0)) {
      bVar5 = true;
    }
    if (bVar5) {
      uVar3 = v_cam_oil_temp;
      lib_axis_set_a_u8(0x1678,0x3d,uVar3);
      if (*(short *)((uint3)(sVar2 + 0xb4U & 0x3fff) + 0xf0000) == 0) {
        *(undefined1 *)((uint3)(sVar2 + 0xc0U & 0x3fff) + 0xf0000) = 0;
      }
      else if (*(char *)((uint3)(sVar2 + 0xc0U & 0x3fff) + 0xf0000) == '\0') {
        uVar6 = lib_add_u16_s16_sat_u16
                          (*(undefined2 *)
                            ((uint3)(*(short *)((uint3)(sVar2 + 0xbeU & 0x3fff) + 0xf0000) +
                                     (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0xf0000),
                           *(undefined2 *)((uint3)(sVar2 + 0xb4U & 0x3fff) + 0xf0000));
        uVar6 = lib_clamp_u16(uVar6,c_cam_hold_adapt_min,c_cam_hold_adapt_max);
        *(undefined2 *)
         ((uint3)(*(short *)((uint3)(sVar2 + 0xbeU & 0x3fff) + 0xf0000) +
                  (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0xf0000) = uVar6;
        *(undefined1 *)((uint3)(sVar2 + 0xc0U & 0x3fff) + 0xf0000) = 1;
      }
      if (*(short *)((uint3)(sVar2 + 0xcaU & 0x3fff) + 0xf0000) == 0) {
        *(undefined1 *)((uint3)(sVar2 + 0xc1U & 0x3fff) + 0xf0000) = 0;
      }
      else if (*(char *)((uint3)(sVar2 + 0xc1U & 0x3fff) + 0xf0000) == '\0') {
        uVar6 = lib_add_u16_s16_sat_u16
                          (*(undefined2 *)
                            ((uint3)(*(short *)((uint3)(sVar2 + 0xbeU & 0x3fff) + 0xf0000) +
                                     (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0xf0000),
                           *(undefined2 *)((uint3)(sVar2 + 0xcaU & 0x3fff) + 0xf0000));
        uVar6 = lib_clamp_u16(uVar6,c_cam_hold_adapt_min,c_cam_hold_adapt_max);
        *(undefined2 *)
         ((uint3)(*(short *)((uint3)(sVar2 + 0xbeU & 0x3fff) + 0xf0000) +
                  (ushort)v_lib_axis_a_idx * 2 & 0x3fff) + 0xf0000) = uVar6;
        *(undefined1 *)((uint3)(sVar2 + 0xc1U & 0x3fff) + 0xf0000) = 1;
      }
    }
  }
  else {
    *(undefined1 *)((uint3)(sVar2 + 0xc2U & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0b937a  mov [-r0],r9
0b937c  mov [-r0],r7
0b937e  mov [-r0],r6
0b9380  movb RL6,#0x0
0b9382  mov r9,0xcdac
0b9386  mov r4,0xcb58
0b938a  cmp r4,#0x2
0b938c  jmpa cc_NE,0x0b948a
0b9390  mov r7,r9
0b9392  add r7,#0xc2
0b9396  movb RL4,[r7]
0b9398  cmpb RL4,#0x0
0b939a  jmpr cc_NE,0x0b93a8
0b939c  movb RL4,#0x1
0b939e  movb [r7],RL4
0b93a0  movb [r9+#0xc1],RL4
0b93a4  movb [r9+#0xc0],RL4
0b93a8  LAB_0b93a8: cmp r9,#0xcb7e
0b93ac  jmpr cc_NE,0x0b93b4
0b93ae  jb 0xfd42.0xe,0x0b93b4
0b93b2  movb RL6,#0x1
0b93b4  LAB_0b93b4: cmp r9,#0xcc94
0b93b8  jmpr cc_NE,0x0b93c0
0b93ba  jb 0xfd42.0xf,0x0b93c0
0b93be  movb RL6,#0x1
0b93c0  LAB_0b93c0: cmpb RL6,#0x0
0b93c2  jmpr cc_EQ,0x0b9490
0b93c4  mov r12,#0x1678
0b93c8  mov r13,#0x3d
0b93cc  movbz r14,0xe326
0b93d0  calls 0x0973ea
0b93d4  mov r7,r9
0b93d6  add r7,#0xb4
0b93da  mov r4,[r7]
0b93dc  cmp r4,#0x0
0b93de  jmpr cc_NE,0x0b93e8
0b93e0  movb RL4,#0x0
0b93e2  movb [r9+#0xc0],RL4
0b93e6  jmpr cc_UC,0x0b942e
0b93e8  LAB_0b93e8: mov r4,r9
0b93ea  add r4,#0xc0
0b93ee  movb RL5,[r4]
0b93f0  cmpb RL5,#0x0
0b93f2  jmpr cc_NE,0x0b942e
0b93f4  mov r4,r9
0b93f6  add r4,#0xbe
0b93fa  mov r5,[r4]
0b93fc  movbz r4,0xf411
0b9400  shl r4,#0x1
0b9402  add r5,r4
0b9404  mov r12,[r5]
0b9406  mov r13,[r7]
0b9408  calls 0x0984de
0b940c  mov r12,r4
0b940e  mov r13,0x1a96
0b9412  mov r14,0x1a94
0b9416  calls 0x098a20
0b941a  mov r5,[r9+#0xbe]
0b941e  movbz r2,0xf411
0b9422  shl r2,#0x1
0b9424  add r5,r2
0b9426  mov [r5],r4
0b9428  movb RL4,#0x1
0b942a  movb [r9+#0xc0],RL4
0b942e  LAB_0b942e: mov r7,r9
0b9430  add r7,#0xca
0b9434  mov r4,[r7]
0b9436  cmp r4,#0x0
0b9438  jmpr cc_NE,0x0b9442
0b943a  movb RL4,#0x0
0b943c  movb [r9+#0xc1],RL4
0b9440  jmpr cc_UC,0x0b9490
0b9442  LAB_0b9442: mov r4,r9
0b9444  add r4,#0xc1
0b9448  movb RL5,[r4]
0b944a  cmpb RL5,#0x0
0b944c  jmpr cc_NE,0x0b9490
0b944e  mov r4,r9
0b9450  add r4,#0xbe
0b9454  mov r5,[r4]
0b9456  movbz r4,0xf411
0b945a  shl r4,#0x1
0b945c  add r5,r4
0b945e  mov r12,[r5]
0b9460  mov r13,[r7]
0b9462  calls 0x0984de
0b9466  mov r12,r4
0b9468  mov r13,0x1a96
0b946c  mov r14,0x1a94
0b9470  calls 0x098a20
0b9474  mov r5,[r9+#0xbe]
0b9478  movbz r2,0xf411
0b947c  shl r2,#0x1
0b947e  add r5,r2
0b9480  mov [r5],r4
0b9482  movb RL4,#0x1
0b9484  movb [r9+#0xc1],RL4
0b9488  jmpr cc_UC,0x0b9490
0b948a  LAB_0b948a: movb RL4,#0x0
0b948c  movb [r9+#0xc2],RL4
0b9490  LAB_0b9490: mov r6,[r0+]
0b9492  mov r7,[r0+]
0b9494  mov r9,[r0+]
0b9496  rets
*/
