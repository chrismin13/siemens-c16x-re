// can_nm_init_msgs @ 0b26fe  (66 bytes)

/* WARNING: Removing unreachable block (ram,0x0b2710) */
/* CAN2 start: clears the request byte 0xF7E0, then sends driver commands 2, 3 (099a22) and 12, 13
   (099822). CORRECTS the old comment in 06_0b2.tsv: 0xF7E0 is RAM, not a calibration flag at
   0x737E0 */

void can_nm_init_msgs(void)

{
  DAT_0737e0 = 0;
  can_monitor_msg_enable(2);
  can_monitor_msg_enable(3);
  DAT_00f7de = 0xc;
  can_drv_ctrl_sm(0xf7de);
  DAT_00f7de = 0xd;
  DAT_00f7e0 = 0;
  can_drv_ctrl_sm(0xf7de);
  return;
}


/* ---- disassembly ----
0b26fe  mov r12,#0xf7e0
0b2702  mov r13,#0x0
0b2704  LAB_0b2704: movb RL1,#0x0
0b2706  mov r14,r12
0b2708  add r12,#0x1
0b270a  movb [r14],RL1
0b270c  add r13,#0x1
0b270e  cmp r13,#0x1
0b2710  jmpr cc_C,0x0b2704
0b2712  mov r12,#0x2
0b2714  calls 0x099a22
0b2718  mov r12,#0x3
0b271a  calls 0x099a22
0b271e  movb RL1,#0xc
0b2720  movb 0xf7de,RL1
0b2724  mov r12,#0xf7de
0b2728  calls 0x099822
0b272c  movb RL1,#0xd
0b272e  movb 0xf7de,RL1
0b2732  movb 0xf7e0,0xff1c
0b2736  mov r12,#0xf7de
0b273a  calls 0x099822
0b273e  ret
*/
