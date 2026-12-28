// can2_nm_cmd @ 09bf90  (38 bytes)

/* CAN2 on (R12 = 0, code 0x2C) or off (R12 = 1, code 0x2D) through can2_nm_sm (09bf90). On from
   sys_main 097a4c, off from sys_hw_shutdown 097bc6 */

void can2_nm_cmd(short param_1)

{
  if (param_1 == 0) {
    DAT_00fb8e = 0x2c;
  }
  else {
    if (param_1 != 1) {
      return;
    }
    DAT_00fb8e = 0x2d;
  }
  can2_nm_sm(0xfb8e);
  return;
}


/* ---- disassembly ----
09bf90  cmp r12,#0x0
09bf92  jmpr cc_EQ,0x09bf9a
09bf94  cmp r12,#0x1
09bf96  jmpr cc_EQ,0x09bfa4
09bf98  jmpr cc_UC,0x09bfb4
09bf9a  LAB_09bf9a: movb RL1,#0x2c
09bf9e  movb 0xfb8e,RL1
09bfa2  jmpr cc_UC,0x09bfac
09bfa4  LAB_09bfa4: movb RL1,#0x2d
09bfa8  movb 0xfb8e,RL1
09bfac  LAB_09bfac: mov r12,#0xfb8e
09bfb0  calls 0x09bfb6
09bfb4  LAB_09bfb4: rets
*/
