// can2_nm_cmd @ 0e3b28  (50 bytes)

/* CAN2 NM command wrapper: R12=0 sends 0x2C (start/online), R12=1 sends 0x2D (stop/offline) to
   can2_nm_sm 0e3b5a; called from sys_main when cal RAM active */

void can2_nm_cmd(short param_1)

{
  if (param_1 == 0) {
    DAT_00e6ee = 0x2c;
    can2_nm_sm(0xe6ee,0);
  }
  else if (param_1 == 1) {
    DAT_00e6ee = 0x2d;
    can2_nm_sm(0xe6ee,1);
  }
  return;
}


/* ---- disassembly ----
0e3b28  mov [-r0],r12
0e3b2a  cmp r12,#0x0
0e3b2c  jmpr cc_EQ,0x0e3b34
0e3b2e  cmp r12,#0x1
0e3b30  jmpr cc_EQ,0x0e3b46
0e3b32  jmpr cc_UC,0x0e3b56
0e3b34  LAB_0e3b34: movb RL4,#0x2c
0e3b38  movb 0xe6ee,RL4
0e3b3c  mov r12,#0xe6ee
0e3b40  calls 0x0e3b5a
0e3b44  jmpr cc_UC,0x0e3b56
0e3b46  LAB_0e3b46: movb RL4,#0x2d
0e3b4a  movb 0xe6ee,RL4
0e3b4e  mov r12,#0xe6ee
0e3b52  calls 0x0e3b5a
0e3b56  LAB_0e3b56: add r0,#0x2
0e3b58  rets
*/
