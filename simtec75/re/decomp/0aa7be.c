// cam_adapt_record_update @ 0aa7be  (372 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* per cam phaser (gated by 70480): tracks 0xD3EC in +0x8a; in state 2 phase +0x36==3 checks park
   tolerance 700F4 and latches position +0x88, time +0x8c, phase-step durations +0x86/+0x87 (limit
   700E9) */

void cam_adapt_record_update(ushort param_1)

{
  ushort uVar1;
  byte *pbVar2;
  ushort uVar3;
  short sVar4;
  byte bVar5;
  undefined1 uVar6;
  short sVar7;
  char unaff_RL6;
  
  sVar4 = v_cam_struct_ptr;
  sVar7 = v_cam_param_ptr;
  uVar1 = v_cam_struct_ptr + 0x8a;
  if ((*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) != v_cam_ctrl_reason) &&
     ((((_v_cam_ctrl_reason == 8 || (_v_cam_ctrl_reason == 5)) || (_v_cam_ctrl_reason == 7)) ||
      (_v_cam_ctrl_reason == 6)))) {
    *(undefined1 *)((uint3)(v_cam_struct_ptr + 0x89U & 0x3fff) + 0x70000) = 0;
  }
  *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) = v_cam_ctrl_reason;
  if (v_cam_ctrl_state != 2) {
    return;
  }
  uVar1 = sVar4 + 0x89;
  if ((*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\x02') &&
     (*(short *)((uint3)(sVar4 + 0x36U & 0x3fff) + 0x70000) == 3)) {
    if (sVar7 == -0x2afc) {
      unaff_RL6 = *(char *)((uint3)(sVar4 + 0x67U & 0x3fff) + 0x70000);
    }
    if (sVar7 == -0x29c8) {
      unaff_RL6 = *(char *)((uint3)(sVar4 + 0x67U & 0x3fff) + 0x70000) == '\0';
    }
    bVar5 = lib_sub_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                            0x70000),c_cam_err_deadband._1_1_);
    pbVar2 = (byte *)(sVar4 + 0x12);
    if ((bVar5 < *pbVar2) || (unaff_RL6 == '\0')) {
      uVar6 = lib_sub_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0x70000) & 0x3fff) +
                              0x70000),
                             *(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) & 0x3fff
                                      ) + 0x70000));
      bVar5 = lib_add_sat_u8(uVar6,c_cam_err_deadband._1_1_);
      if ((bVar5 != *pbVar2 && *pbVar2 <= bVar5) || (unaff_RL6 != '\0')) goto LAB_0aa922;
    }
    *(undefined1 *)((uint3)(sVar4 + 0x88U & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000);
    *(undefined1 *)((uint3)(sVar4 + 0x8bU & 0x3fff) + 0x70000) = 1;
    *(short *)((uint3)(sVar4 + 0x8cU & 0x3fff) + 0x70000) = v_cam_tick_10ms;
  }
  else {
    uVar3 = sVar4 + 0x8b;
    if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0') {
      if (((*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\x03') &&
          (*(short *)((uint3)(sVar4 + 0x36U & 0x3fff) + 0x70000) == 3)) &&
         ((*(char *)((uint3)(sVar4 + 0x66U & 0x3fff) + 0x70000) == '\0' &&
          (*(char *)((uint3)(sVar4 + 0x68U & 0x3fff) + 0x70000) == '\0')))) {
        sVar7 = lib_abs_s16_rt((ushort)*(byte *)((uint3)(sVar4 + 0x12U & 0x3fff) + 0x70000) -
                               (ushort)*(byte *)((uint3)(sVar4 + 0x88U & 0x3fff) + 0x70000));
        if ((short)(ushort)c_cam_react_move_min <= sVar7) {
          *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
          if (*(short *)((uint3)(sVar4 + 0x38U & 0x3fff) + 0x70000) == 1) {
            uVar6 = lib_u16_to_u8_sat(v_cam_tick_10ms -
                                      *(short *)((uint3)(sVar4 + 0x8cU & 0x3fff) + 0x70000));
            *(undefined1 *)((uint3)(sVar4 + 0x87U & 0x3fff) + 0x70000) = uVar6;
          }
          else {
            uVar6 = lib_u16_to_u8_sat(v_cam_tick_10ms -
                                      *(short *)((uint3)(sVar4 + 0x8cU & 0x3fff) + 0x70000));
            *(undefined1 *)((uint3)(sVar4 + 0x86U & 0x3fff) + 0x70000) = uVar6;
          }
        }
      }
      else {
        *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
      }
    }
  }
LAB_0aa922:
  *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
       (char)*(undefined2 *)((uint3)(sVar4 + 0x36U & 0x3fff) + 0x70000);
  return;
}


/* ---- disassembly ----
0aa7be  mov [-r0],r9
0aa7c0  mov [-r0],r8
0aa7c2  mov [-r0],r7
0aa7c4  mov [-r0],r6
0aa7c6  mov r8,0xd676
0aa7ca  mov r13,0xd674
0aa7ce  mov r14,r8
0aa7d0  add r14,#0x8a
0aa7d4  movb RL1,[r14]
0aa7d6  movb RL2,0xd3ec
0aa7da  cmpb RL1,RL2
0aa7dc  jmpr cc_EQ,0x0aa7fa
0aa7de  mov r15,0xd3ec
0aa7e2  cmp r15,#0x8
0aa7e6  jmpr cc_EQ,0x0aa7f4
0aa7e8  cmp r15,#0x5
0aa7ea  jmpr cc_EQ,0x0aa7f4
0aa7ec  cmp r15,#0x7
0aa7ee  jmpr cc_EQ,0x0aa7f4
0aa7f0  cmp r15,#0x6
0aa7f2  jmpr cc_NE,0x0aa7fa
0aa7f4  LAB_0aa7f4: movb RL7,#0x0
0aa7f6  movb [r8+#0x89],RL7
0aa7fa  LAB_0aa7fa: movb [r14],0xd3ec
0aa7fe  mov r9,0xd3ea
0aa802  cmp r9,#0x2
0aa804  jmpa cc_NE,0x0aa928
0aa808  mov r9,r8
0aa80a  add r9,#0x89
0aa80e  movb RL7,[r9]
0aa810  cmpb RL7,#0x2
0aa812  jmpa cc_NE,0x0aa8a6
0aa816  mov r7,[r8+#0x36]
0aa81a  cmp r7,#0x3
0aa81c  jmpa cc_NE,0x0aa8a6
0aa820  cmp r13,#0xd504
0aa824  jmpr cc_NE,0x0aa82a
0aa826  movb RL6,[r8+#0x67]
0aa82a  LAB_0aa82a: cmp r13,#0xd638
0aa82e  jmpr cc_NE,0x0aa83e
0aa830  movb RL7,[r8+#0x67]
0aa834  jmpr cc_NE,0x0aa83a
0aa836  movb RL7,#0x1
0aa838  jmpr cc_UC,0x0aa83c
0aa83a  LAB_0aa83a: movb RL7,#0x0
0aa83c  LAB_0aa83c: movb RL6,RL7
0aa83e  LAB_0aa83e: mov r7,r12
0aa840  mov r12,[r7]
0aa842  movb RL1,[r12]
0aa844  movbz r12,RL1
0aa846  movbz r13,0xf4
0aa84a  calls 0x0a4e94
0aa84e  mov r12,r7
0aa850  mov r7,r8
0aa852  add r7,#0x12
0aa856  mov r1,r7
0aa858  cmpb RL4,[r1]
0aa85a  jmpr cc_C,0x0aa860
0aa85c  cmpb RL6,#0x0
0aa85e  jmpr cc_NE,0x0aa88e
0aa860  LAB_0aa860: mov [-r0],r12
0aa862  mov r13,[r12]
0aa864  movb RL1,[r13]
0aa866  movbz r12,RL1
0aa868  mov r13,[r0+]
0aa86a  mov r14,[r13+#0x2]
0aa86e  movb RL1,[r14]
0aa870  movbz r13,RL1
0aa872  calls 0x0a4e94
0aa876  movbz r12,RL4
0aa878  movbz r13,0xf4
0aa87c  calls 0x0a42ce
0aa880  mov r1,r7
0aa882  cmpb RL4,[r1]
0aa884  jmpa cc_UGT,0x0aa922
0aa888  cmpb RL6,#0x0
0aa88a  jmpa cc_NE,0x0aa922
0aa88e  LAB_0aa88e: movb RL6,[r7]
0aa890  movb [r8+#0x88],RL6
0aa894  movb RL6,#0x1
0aa896  movb [r8+#0x8b],RL6
0aa89a  mov r7,0xd67a
0aa89e  mov [r8+#0x8c],r7
0aa8a2  jmpa cc_UC,0x0aa922
0aa8a6  LAB_0aa8a6: mov r12,r8
0aa8a8  add r12,#0x8b
0aa8ac  movb RL6,[r12]
0aa8ae  jmpa cc_EQ,0x0aa922
0aa8b2  movb RL6,[r9]
0aa8b4  cmpb RL6,#0x3
0aa8b6  jmpr cc_NE,0x0aa91e
0aa8b8  mov r6,[r8+#0x36]
0aa8bc  cmp r6,#0x3
0aa8be  jmpr cc_NE,0x0aa91e
0aa8c0  movb RL6,[r8+#0x66]
0aa8c4  jmpr cc_NE,0x0aa91e
0aa8c6  movb RL6,[r8+#0x68]
0aa8ca  jmpr cc_NE,0x0aa91e
0aa8cc  mov r6,r12
0aa8ce  movb RL7,[r8+#0x12]
0aa8d2  movbz r12,RL7
0aa8d4  movb RL7,[r8+#0x88]
0aa8d8  movbz r7,RL7
0aa8da  sub r12,r7
0aa8dc  calls 0x0dfe46
0aa8e0  movbz r7,0xe9
0aa8e4  mov r12,r6
0aa8e6  cmp r4,r7
0aa8e8  jmpr cc_SLT,0x0aa922
0aa8ea  movb RL6,#0x0
0aa8ec  movb [r12],RL6
0aa8ee  mov r7,[r8+#0x38]
0aa8f2  cmp r7,#0x1
0aa8f4  jmpr cc_NE,0x0aa90a
0aa8f6  mov r7,[r8+#0x8c]
0aa8fa  mov r12,0xd67a
0aa8fe  sub r12,r7
0aa900  calls 0x0a4c94
0aa904  movb [r8+#0x87],RL4
0aa908  jmpr cc_UC,0x0aa922
0aa90a  LAB_0aa90a: mov r6,[r8+#0x8c]
0aa90e  mov r12,0xd67a
0aa912  sub r12,r6
0aa914  calls 0x0a4c94
0aa918  movb [r8+#0x86],RL4
0aa91c  jmpr cc_UC,0x0aa922
0aa91e  LAB_0aa91e: movb RL6,#0x0
0aa920  movb [r12],RL6
0aa922  LAB_0aa922: mov r6,[r8+#0x36]
0aa926  movb [r9],RL6
0aa928  LAB_0aa928: mov r6,[r0+]
0aa92a  mov r7,[r0+]
0aa92c  mov r8,[r0+]
0aa92e  mov r9,[r0+]
0aa930  rets
*/
