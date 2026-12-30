// cam_park_pos_diag @ 0bb7b4  (170 bytes)

/* 100ms park-position & operating-range plausibility check (0x92F5C in / 0x92F66 ex) ->
   cam_park_fault_rep 0bbc08 (S75 twin 0be9fa) */

void cam_park_pos_diag(ushort param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  undefined1 uVar5;
  
  sVar2 = v_cam_struct_ptr;
  uVar5 = 0;
  bVar4 = v_ubatt;
  if (((((c_cam_diag_ubatt_min <= bVar4) && (uVar3 = v_cam_flags_a, (uVar3 & 0x4000) == 0)) &&
       (uVar3 = v_cam_flags_b, (uVar3 & 2) == 0)) && (sVar1 = v_cam_ctrl_state, sVar1 != 0)) &&
     ((((uVar5 = 0x10, sVar1 == 1 || (sVar1 == 4)) &&
       (bVar4 = lib_absdiff_u8(*(undefined1 *)((uint3)(sVar2 + 0x17U & 0x3fff) + 0xf0000),
                               *(undefined1 *)
                                ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                + 0xf0000)), c_cam_park_pos_tol < bVar4)) ||
      ((sVar1 = v_cam_ctrl_state, sVar1 == 2 &&
       ((bVar4 = lib_s16_max0(((ushort)*(byte *)((uint3)(*(ushort *)
                                                          ((uint3)(param_1 & 0x3fff) + 0xf0000) &
                                                        0x3fff) + 0xf0000) -
                              (ushort)*(byte *)((uint3)(*(ushort *)
                                                         ((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) &
                                                       0x3fff) + 0xf0000)) -
                              (ushort)c_cam_range_margin),
        *(byte *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0xf0000) < bVar4 ||
        (bVar4 = lib_add_sat_u8(*(undefined1 *)
                                 ((uint3)(*(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & 0x3fff)
                                 + 0xf0000),c_cam_range_margin),
        bVar4 < *(byte *)((uint3)(sVar2 + 0x14U & 0x3fff) + 0xf0000))))))))) {
    uVar5 = 0x11;
  }
  cam_park_fault_rep(uVar5);
  uVar3 = PSW;
  *(char *)((uint3)(sVar2 + 0xe2U & 0x3fff) + 0xf0000) = (char)((uVar3 & 0x40) >> 6);
  return;
}


/* ---- disassembly ----
0bb7b4  mov [-r0],r9
0bb7b6  mov [-r0],r8
0bb7b8  mov [-r0],r6
0bb7ba  mov r8,r12
0bb7bc  mov r9,0xcdac
0bb7c0  movb RL6,#0x0
0bb7c2  movb RL4,0xe382
0bb7c6  cmpb RL4,0x2146
0bb7ca  jmpr cc_C,0x0bb846
0bb7cc  jb 0xfd40.0xe,0x0bb846
0bb7d0  jb 0xfd42.0x1,0x0bb846
0bb7d4  mov r4,0xcb58
0bb7d8  cmp r4,#0x0
0bb7da  jmpr cc_EQ,0x0bb846
0bb7dc  movb RL6,#0x10
0bb7e0  cmp r4,#0x1
0bb7e2  jmpr cc_EQ,0x0bb7e8
0bb7e4  cmp r4,#0x4
0bb7e6  jmpr cc_NE,0x0bb7fe
0bb7e8  LAB_0bb7e8: movb RL4,[r9+#0x17]
0bb7ec  movbz r12,RL4
0bb7ee  mov r4,[r8]
0bb7f0  movb RL5,[r4]
0bb7f2  movbz r13,RL5
0bb7f4  calls 0x0990e2
0bb7f8  cmpb RL4,0x1859
0bb7fc  jmpr cc_UGT,0x0bb842
0bb7fe  LAB_0bb7fe: mov r4,0xcb58
0bb802  cmp r4,#0x2
0bb804  jmpr cc_NE,0x0bb846
0bb806  mov r2,[r8+#0x2]
0bb80a  movb RL4,[r2]
0bb80c  movbz r4,RL4
0bb80e  mov r5,[r8]
0bb810  movb RL3,[r5]
0bb812  movbz r12,RL3
0bb814  sub r12,r4
0bb816  movbz r4,0x1856
0bb81a  sub r12,r4
0bb81c  calls 0x098e8e
0bb820  mov r5,r9
0bb822  add r5,#0x14
0bb826  movb RL3,[r5]
0bb828  cmpb RL3,RL4
0bb82a  jmpr cc_C,0x0bb842
0bb82c  mov r4,[r8]
0bb82e  movb RL5,[r4]
0bb830  movbz r12,RL5
0bb832  movbz r13,0x1856
0bb836  calls 0x09853e
0bb83a  movb RL5,[r9+#0x14]
0bb83e  cmpb RL5,RL4
0bb840  jmpr cc_ULE,0x0bb846
0bb842  LAB_0bb842: movb RL6,#0x11
0bb846  LAB_0bb846: movbz r12,RL6
0bb848  calls 0x0bbc08
0bb84c  movb RL4,#0x0
0bb84e  bmov r4.0x0,0xff10.0x6
0bb852  movb [r9+#0xe2],RL4
0bb856  mov r6,[r0+]
0bb858  mov r8,[r0+]
0bb85a  mov r9,[r0+]
0bb85c  rets
*/
