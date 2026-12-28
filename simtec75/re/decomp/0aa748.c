// cam_rpm_oil_maps @ 0aa748  (118 bytes)

/* task 0x7B (0c0c40) in state 2: looks up four 8x8 u8 (rpm32 741EC x oil 741C9) hydraulic dead-time
   maps (10 ms/LSB) -> intake 0xD516 (7599A)/0xD517 (75A1A) and exhaust 0xD64A (7595A)/0xD64B
   (759DA) for 0bd52a Smith predictor and 0bc4b0 hold dwell */

void cam_rpm_oil_maps(void)

{
  if (v_cam_ctrl_state == 2) {
    lib_axis_set_a_u8(0x1ec,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x1c9,0x1d,v_oil_temp);
    if (v_cam_in_struct == '\0') {
      DAT_00d516 = lib_split2d_u8(0x199a,0x1d);
      DAT_00d517 = lib_split2d_u8(0x1a1a,0x1d);
    }
    if (v_cam_ex_struct == '\0') {
      DAT_00d64a = lib_split2d_u8((short)&m_fc_reentry_steps_auto,0x1d);
      DAT_00d64b = lib_split2d_u8(0x19da,0x1d);
    }
  }
  return;
}


/* ---- disassembly ----
0aa748  mov r12,0xd3ea
0aa74c  cmp r12,#0x2
0aa74e  jmpr cc_NE,0x0aa7bc
0aa750  mov r12,#0x1ec
0aa754  mov r13,#0x1d
0aa758  movbz r14,0xcada
0aa75c  calls 0x0a3002
0aa760  mov r12,#0x1c9
0aa764  mov r13,#0x1d
0aa768  movbz r14,0xcb19
0aa76c  calls 0x0a3058
0aa770  movb RL1,0xd40c
0aa774  jmpr cc_NE,0x0aa796
0aa776  mov r12,#0x199a
0aa77a  mov r13,#0x1d
0aa77e  calls 0x0a31d8
0aa782  movb 0xd516,RL4
0aa786  mov r12,#0x1a1a
0aa78a  mov r13,#0x1d
0aa78e  calls 0x0a31d8
0aa792  movb 0xd517,RL4
0aa796  LAB_0aa796: movb RL1,0xd540
0aa79a  jmpr cc_NE,0x0aa7bc
0aa79c  mov r12,#0x195a
0aa7a0  mov r13,#0x1d
0aa7a4  calls 0x0a31d8
0aa7a8  movb 0xd64a,RL4
0aa7ac  mov r12,#0x19da
0aa7b0  mov r13,#0x1d
0aa7b4  calls 0x0a31d8
0aa7b8  movb 0xd64b,RL4
0aa7bc  LAB_0aa7bc: rets
*/
