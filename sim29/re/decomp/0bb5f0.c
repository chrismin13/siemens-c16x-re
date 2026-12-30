// cam_deadtime_meas @ 0bb5f0  (404 bytes)

/* Measures actual hydraulic dead-time (10ms ticks) from hold->slew transition until |dAngle| >=
   0xF184C -> +0xA2/+0xA3 (gated by 0xF2253) */

void cam_deadtime_meas(ushort param_1)

{
  short sVar1;
  char cVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  byte bVar6;
  undefined1 uVar7;
  short sVar8;
  char cVar9;
  
  sVar3 = v_cam_struct_ptr;
  sVar8 = v_cam_param_ptr;
  cVar9 = '\0';
  cVar2 = v_cam_ctrl_substate._0_1_;
  if ((*(char *)((uint3)(sVar3 + 0xa6U & 0x3fff) + 0xf0000) != cVar2) &&
     ((((sVar1 = v_cam_ctrl_substate, sVar1 == 8 || (sVar1 == 5)) || (sVar1 == 7)) || (sVar1 == 6)))
     ) {
    *(undefined1 *)((uint3)(sVar3 + 0xa5U & 0x3fff) + 0xf0000) = 0;
  }
  uVar7 = v_cam_ctrl_substate._0_1_;
  *(undefined1 *)((uint3)(sVar3 + 0xa6U & 0x3fff) + 0xf0000) = uVar7;
  if ((sVar8 == -0x3394) && (uVar5 = v_cam_flags_b, (uVar5 & 0x4000) == 0)) {
    cVar9 = '\x01';
  }
  if ((sVar8 == -0x327e) && (uVar5 = v_cam_flags_b, (uVar5 & 0x8000) == 0)) {
    cVar9 = '\x01';
  }
  sVar1 = v_cam_ctrl_state;
  if (sVar1 != 2) {
    return;
  }
  if (cVar9 == '\0') {
    return;
  }
  if ((*(char *)((uint3)(sVar3 + 0xa5U & 0x3fff) + 0xf0000) == '\x02') &&
     (*(short *)((uint3)(sVar3 + 0x32U & 0x3fff) + 0xf0000) == 3)) {
    if (sVar8 == -0x3394) {
      cVar9 = *(char *)((uint3)(sVar3 + 99U & 0x3fff) + 0xf0000);
    }
    if (sVar8 == -0x327e) {
      if (*(char *)((uint3)(sVar3 + 99U & 0x3fff) + 0xf0000) == '\0') {
        cVar9 = '\x01';
      }
      else {
        cVar9 = '\0';
      }
    }
    bVar6 = lib_sub_sat_u8(*(undefined1 *)
                            ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                            0xf0000),DAT_0f1854);
    if ((bVar6 < *(byte *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000)) || (cVar9 == '\0')) {
      uVar7 = lib_sub_sat_u8(*(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff) +
                              0xf0000),
                             *(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) & 0x3fff
                                      ) + 0xf0000));
      bVar6 = lib_add_sat_u8(uVar7,DAT_0f1854);
      if ((*(byte *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000) < bVar6) || (cVar9 != '\0'))
      goto LAB_0bb772;
    }
    *(undefined1 *)((uint3)(sVar3 + 0xa4U & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000);
    *(undefined1 *)((uint3)(sVar3 + 0xa7U & 0x3fff) + 0xf0000) = 1;
    uVar4 = v_cam_tick_10ms;
    *(undefined2 *)((uint3)(sVar3 + 0xa8U & 0x3fff) + 0xf0000) = uVar4;
  }
  else if (*(char *)((uint3)(sVar3 + 0xa7U & 0x3fff) + 0xf0000) != '\0') {
    if ((((*(char *)((uint3)(sVar3 + 0xa5U & 0x3fff) + 0xf0000) == '\x03') &&
         (*(short *)((uint3)(sVar3 + 0x32U & 0x3fff) + 0xf0000) == 3)) &&
        (*(char *)((uint3)(sVar3 + 0x62U & 0x3fff) + 0xf0000) == '\0')) &&
       (*(char *)((uint3)(sVar3 + 100U & 0x3fff) + 0xf0000) == '\0')) {
      sVar8 = lib_abs_s16_rt((ushort)*(byte *)((uint3)(sVar3 + 0x14U & 0x3fff) + 0xf0000) -
                             (ushort)*(byte *)((uint3)(sVar3 + 0xa4U & 0x3fff) + 0xf0000));
      if ((short)(ushort)c_cam_dt_meas_thr <= sVar8) {
        *(undefined1 *)((uint3)(sVar3 + 0xa7U & 0x3fff) + 0xf0000) = 0;
        if (*(short *)((uint3)(sVar3 + 0x34U & 0x3fff) + 0xf0000) == 1) {
          sVar8 = v_cam_tick_10ms;
          uVar7 = lib_u16_to_u8_sat(sVar8 - *(short *)((uint3)(sVar3 + 0xa8U & 0x3fff) + 0xf0000));
          *(undefined1 *)((uint3)(sVar3 + 0xa3U & 0x3fff) + 0xf0000) = uVar7;
        }
        else {
          sVar8 = v_cam_tick_10ms;
          uVar7 = lib_u16_to_u8_sat(sVar8 - *(short *)((uint3)(sVar3 + 0xa8U & 0x3fff) + 0xf0000));
          *(undefined1 *)((uint3)(sVar3 + 0xa2U & 0x3fff) + 0xf0000) = uVar7;
        }
      }
    }
    else {
      *(undefined1 *)((uint3)(sVar3 + 0xa7U & 0x3fff) + 0xf0000) = 0;
    }
  }
LAB_0bb772:
  *(char *)((uint3)(sVar3 + 0xa5U & 0x3fff) + 0xf0000) =
       (char)*(undefined2 *)((uint3)(sVar3 + 0x32U & 0x3fff) + 0xf0000);
  return;
}


/* ---- disassembly ----
0bb5f0  mov [-r0],r9
0bb5f2  mov [-r0],r8
0bb5f4  mov [-r0],r7
0bb5f6  mov [-r0],r6
0bb5f8  mov r7,r12
0bb5fa  mov r8,0xcdac
0bb5fe  mov r9,0xcdaa
0bb602  movb RL6,#0x0
0bb604  mov r1,r8
0bb606  add r1,#0xa6
0bb60a  movb RL4,[r1]
0bb60c  movb RL5,0xcb5a
0bb610  cmpb RL4,RL5
0bb612  jmpr cc_EQ,0x0bb630
0bb614  mov r4,0xcb5a
0bb618  cmp r4,#0x8
0bb61c  jmpr cc_EQ,0x0bb62a
0bb61e  cmp r4,#0x5
0bb620  jmpr cc_EQ,0x0bb62a
0bb622  cmp r4,#0x7
0bb624  jmpr cc_EQ,0x0bb62a
0bb626  cmp r4,#0x6
0bb628  jmpr cc_NE,0x0bb630
0bb62a  LAB_0bb62a: movb RL4,#0x0
0bb62c  movb [r8+#0xa5],RL4
0bb630  LAB_0bb630: movb RL4,0xcb5a
0bb634  movb [r1],RL4
0bb636  cmp r9,#0xcc6c
0bb63a  jmpr cc_NE,0x0bb642
0bb63c  jb 0xfd42.0xe,0x0bb642
0bb640  movb RL6,#0x1
0bb642  LAB_0bb642: cmp r9,#0xcd82
0bb646  jmpr cc_NE,0x0bb64e
0bb648  jb 0xfd42.0xf,0x0bb64e
0bb64c  movb RL6,#0x1
0bb64e  LAB_0bb64e: mov r4,0xcb58
0bb652  cmp r4,#0x2
0bb654  jmpa cc_NE,0x0bb77a
0bb658  cmpb RL6,#0x0
0bb65a  jmpa cc_EQ,0x0bb77a
0bb65e  mov r5,r8
0bb660  add r5,#0xa5
0bb664  movb RL4,[r5]
0bb666  cmpb RL4,#0x2
0bb668  jmpr cc_NE,0x0bb6f0
0bb66a  mov r4,[r8+#0x32]
0bb66e  cmp r4,#0x3
0bb670  jmpr cc_NE,0x0bb6f0
0bb672  cmp r9,#0xcc6c
0bb676  jmpr cc_NE,0x0bb67c
0bb678  movb RL6,[r8+#0x63]
0bb67c  LAB_0bb67c: cmp r9,#0xcd82
0bb680  jmpr cc_NE,0x0bb692
0bb682  movb RL4,[r8+#0x63]
0bb686  cmpb RL4,#0x0
0bb688  jmpr cc_NE,0x0bb690
0bb68a  jmpr cc_UC,0x0bb68c
0bb68c  LAB_0bb68c: movb RL6,#0x1
0bb68e  jmpr cc_UC,0x0bb692
0bb690  LAB_0bb690: movb RL6,#0x0
0bb692  LAB_0bb692: mov r4,[r7]
0bb694  movb RL5,[r4]
0bb696  movbz r12,RL5
0bb698  movbz r13,0x1854
0bb69c  calls 0x099064
0bb6a0  mov r5,r8
0bb6a2  add r5,#0x14
0bb6a6  movb RL3,[r5]
0bb6a8  cmpb RL3,RL4
0bb6aa  jmpr cc_UGT,0x0bb6b0
0bb6ac  cmpb RL6,#0x0
0bb6ae  jmpr cc_NE,0x0bb6d8
0bb6b0  LAB_0bb6b0: mov r4,[r7]
0bb6b2  movb RL5,[r4]
0bb6b4  movbz r12,RL5
0bb6b6  mov r4,[r7+#0x2]
0bb6ba  movb RL5,[r4]
0bb6bc  movbz r13,RL5
0bb6be  calls 0x099064
0bb6c2  movbz r12,RL4
0bb6c4  movbz r13,0x1854
0bb6c8  calls 0x09853e
0bb6cc  movb RL5,[r8+#0x14]
0bb6d0  cmpb RL5,RL4
0bb6d2  jmpr cc_C,0x0bb772
0bb6d4  cmpb RL6,#0x0
0bb6d6  jmpr cc_NE,0x0bb772
0bb6d8  LAB_0bb6d8: movb RL4,[r8+#0x14]
0bb6dc  movb [r8+#0xa4],RL4
0bb6e0  movb RL4,#0x1
0bb6e2  movb [r8+#0xa7],RL4
0bb6e6  mov r4,0xcdae
0bb6ea  mov [r8+#0xa8],r4
0bb6ee  jmpr cc_UC,0x0bb772
0bb6f0  LAB_0bb6f0: mov r4,r8
0bb6f2  add r4,#0xa7
0bb6f6  movb RL5,[r4]
0bb6f8  cmpb RL5,#0x0
0bb6fa  jmpr cc_EQ,0x0bb772
0bb6fc  movb RL4,[r8+#0xa5]
0bb700  cmpb RL4,#0x3
0bb702  jmpr cc_NE,0x0bb76c
0bb704  mov r4,[r8+#0x32]
0bb708  cmp r4,#0x3
0bb70a  jmpr cc_NE,0x0bb76c
0bb70c  movb RL4,[r8+#0x62]
0bb710  cmpb RL4,#0x0
0bb712  jmpr cc_NE,0x0bb76c
0bb714  movb RL4,[r8+#0x64]
0bb718  cmpb RL4,#0x0
0bb71a  jmpr cc_NE,0x0bb76c
0bb71c  movb RL4,[r8+#0x14]
0bb720  movbz r12,RL4
0bb722  movb RL4,[r8+#0xa4]
0bb726  movbz r4,RL4
0bb728  sub r12,r4
0bb72a  calls 0x0df434
0bb72e  movbz r5,0x184c
0bb732  cmp r4,r5
0bb734  jmpr cc_SLT,0x0bb772
0bb736  movb RL4,#0x0
0bb738  movb [r8+#0xa7],RL4
0bb73c  mov r4,[r8+#0x34]
0bb740  cmp r4,#0x1
0bb742  jmpr cc_NE,0x0bb758
0bb744  mov r4,[r8+#0xa8]
0bb748  mov r12,0xcdae
0bb74c  sub r12,r4
0bb74e  calls 0x098fac
0bb752  movb [r8+#0xa3],RL4
0bb756  jmpr cc_UC,0x0bb772
0bb758  LAB_0bb758: mov r4,[r8+#0xa8]
0bb75c  mov r12,0xcdae
0bb760  sub r12,r4
0bb762  calls 0x098fac
0bb766  movb [r8+#0xa2],RL4
0bb76a  jmpr cc_UC,0x0bb772
0bb76c  LAB_0bb76c: movb RL4,#0x0
0bb76e  movb [r8+#0xa7],RL4
0bb772  LAB_0bb772: mov r4,[r8+#0x32]
0bb776  movb [r8+#0xa5],RL4
0bb77a  LAB_0bb77a: mov r6,[r0+]
0bb77c  mov r7,[r0+]
0bb77e  mov r8,[r0+]
0bb780  mov r9,[r0+]
0bb782  rets
*/
