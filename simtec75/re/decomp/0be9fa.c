// cam_park_pos_diag @ 0be9fa  (248 bytes)

/* 100 ms cam park/range plausibility monitor -> reports id 0x61 (P0011) / 0x60 (P0014) sym 5 */

void cam_park_pos_diag(ushort *param_1)

{
  byte *pbVar1;
  byte *pbVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar5;
  
  sVar3 = v_cam_struct_ptr;
  uVar5 = 0;
  if (((((v_ubatt < c_cam_park_diag_ubatt_min) || ((v_cam_flags & 2) != 0)) ||
       (v_crk_err_weight != '\0')) || (((v_cam_flags & 0x10) != 0 || (v_cam_ctrl_state == 0)))) ||
     ((v_cam_param_ptr != -0x2afc &&
      (((v_cam_param_ptr != -0x29c8 ||
        ((c_cam_ex_flt_merge_en_a != '\0' &&
         (*(char *)((uint3)(*(ushort *)((uint3)(v_cam_struct_ptr + 0xe2U & 0x3fff) + 0x70000) &
                           0x3fff) + 0x70000) != '\0')))) ||
       ((c_cam_ex_flt_merge_en_b != '\0' &&
        (*(char *)((uint3)(*(ushort *)((uint3)(v_cam_struct_ptr + 0xe4U & 0x3fff) + 0x70000) &
                          0x3fff) + 0x70000) != '\0')))))))) goto LAB_0beada;
  if ((((v_cam_ctrl_state != 1) ||
       (*(char *)((uint3)(v_cam_struct_ptr + 0xd9U & 0x3fff) + 0x70000) != '\0')) &&
      (v_cam_ctrl_state != 4)) ||
     (bVar4 = lib_absdiff_u8(*(undefined1 *)((uint3)(v_cam_struct_ptr + 0x15U & 0x3fff) + 0x70000),
                             *(undefined1 *)
                              ((uint3)(*(ushort *)((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                      0x3fff) + 0x70000)), bVar4 <= c_cam_full_travel_band._1_1_)) {
    uVar5 = 1;
    if (v_cam_ctrl_state != 2) goto LAB_0beada;
    bVar4 = lib_s16_max0(((ushort)*(byte *)((uint3)(*(ushort *)
                                                     ((uint3)((ushort)param_1 & 0x3fff) + 0x70000) &
                                                   0x3fff) + 0x70000) -
                         (ushort)*(byte *)((uint3)(*(ushort *)
                                                    ((uint3)((ushort)(param_1 + 1) & 0x3fff) +
                                                    0x70000) & 0x3fff) + 0x70000)) -
                         (ushort)c_cam_adapt_err_lim._1_1_);
    pbVar2 = (byte *)(sVar3 + 0x12);
    pbVar1 = pbVar2;
    if ((bVar4 == *pbVar1 || bVar4 < *pbVar1) &&
       (bVar4 = lib_add_sat_u8(*(undefined1 *)((uint3)(*param_1 & 0x3fff) + 0x70000),
                               c_cam_adapt_err_lim._1_1_), uVar5 = 1, *pbVar2 <= bVar4))
    goto LAB_0beada;
  }
  uVar5 = 0x11;
LAB_0beada:
  cam_park_fault_rep(uVar5);
  *(char *)((uint3)(sVar3 + 0xd2U & 0x3fff) + 0x70000) = (char)((PSW & 0x40) >> 6);
  return;
}


/* ---- disassembly ----
0be9fa  mov [-r0],r9
0be9fc  mov [-r0],r8
0be9fe  mov [-r0],r6
0bea00  mov r9,r12
0bea02  mov r8,0xd676
0bea06  mov r12,0xd674
0bea0a  movb RL6,#0x0
0bea0c  movb RL1,0xcd3a
0bea10  cmpb RL1,0x409
0bea14  jmpa cc_C,0x0beada
0bea18  jb 0xfd50.0x1,0x0beada
0bea1c  movb RL1,0xc7bb
0bea20  jmpa cc_NE,0x0beada
0bea24  jb 0xfd50.0x4,0x0beada
0bea28  mov r13,0xd3ea
0bea2c  jmpa cc_EQ,0x0beada
0bea30  cmp r12,#0xd504
0bea34  jmpr cc_EQ,0x0bea62
0bea36  cmp r12,#0xd638
0bea3a  jmpa cc_NE,0x0beada
0bea3e  movb RL2,0x46a
0bea42  jmpr cc_EQ,0x0bea50
0bea44  mov r14,[r8+#0xe2]
0bea48  movb RL3,[r14]
0bea4a  cmpb RL3,#0x0
0bea4c  jmpa cc_NE,0x0beada
0bea50  LAB_0bea50: movb RL1,0x46e
0bea54  jmpr cc_EQ,0x0bea62
0bea56  mov r12,[r8+#0xe4]
0bea5a  movb RL2,[r12]
0bea5c  cmpb RL2,#0x0
0bea5e  jmpa cc_NE,0x0beada
0bea62  LAB_0bea62: movb RL6,#0x1
0bea64  mov r12,0xd3ea
0bea68  cmp r12,#0x1
0bea6a  jmpr cc_NE,0x0bea72
0bea6c  movb RL1,[r8+#0xd9]
0bea70  jmpr cc_EQ,0x0bea7a
0bea72  LAB_0bea72: mov r12,0xd3ea
0bea76  cmp r12,#0x4
0bea78  jmpr cc_NE,0x0bea90
0bea7a  LAB_0bea7a: movb RL1,[r8+#0x15]
0bea7e  movbz r12,RL1
0bea80  mov r13,[r9]
0bea82  movb RL1,[r13]
0bea84  movbz r13,RL1
0bea86  calls 0x0a4e82
0bea8a  cmpb RL4,0xf8
0bea8e  jmpr cc_UGT,0x0bead6
0bea90  LAB_0bea90: mov r12,0xd3ea
0bea94  cmp r12,#0x2
0bea96  jmpr cc_NE,0x0beada
0bea98  mov r13,[r9]
0bea9a  movb RL1,[r13]
0bea9c  movbz r12,RL1
0bea9e  mov r1,[r9+#0x2]
0beaa2  movb RL1,[r1]
0beaa4  movbz r13,RL1
0beaa6  sub r12,r13
0beaa8  movbz r13,0xf6
0beaac  sub r12,r13
0beaae  calls 0x0a4ca2
0beab2  mov r12,r8
0beab4  add r12,#0x12
0beab8  mov r1,r12
0beaba  cmpb RL4,[r1]
0beabc  jmpr cc_UGT,0x0bead6
0beabe  mov [-r0],r12
0beac0  mov r9,[r9]
0beac2  movb RL1,[r9]
0beac4  movbz r12,RL1
0beac6  movbz r13,0xf6
0beaca  calls 0x0a42ce
0beace  mov r12,[r0+]
0bead0  mov r1,r12
0bead2  cmpb RL4,[r1]
0bead4  jmpr cc_NC,0x0beada
0bead6  LAB_0bead6: movb RL6,#0x11
0beada  LAB_0beada: movbz r12,RL6
0beadc  calls 0x0bf340
0beae0  movb RL6,#0x0
0beae2  bmov r6.0x0,0xff10.0x6
0beae6  movb [r8+#0xd2],RL6
0beaea  mov r6,[r0+]
0beaec  mov r8,[r0+]
0beaee  mov r9,[r0+]
0beaf0  rets
*/
