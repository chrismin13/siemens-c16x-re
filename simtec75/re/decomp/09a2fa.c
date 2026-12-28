// sys_wdm_error_reset @ 09a2fa  (98 bytes)

/* Restart asked for by the monitoring: stores the reason (R12) in 0xE7E1 and adds 1 to the restart
   count 0xE7E2. Up to 7 it restarts the ECU by software (SRST); above 7 it sets FD94.3 and stays in
   emergency mode (state 0x3B) */

void sys_wdm_error_reset(undefined1 param_1)

{
  if (v_wdm_state != ';') {
    sys_pair8_write(0xe7e1,0xe7e3,param_1);
    v_rstcnt_mon = v_rstcnt_mon + 1;
    sys_pair8_write(0xe7e2,0xe7e6,v_rstcnt_mon);
    if (v_rstcnt_mon < 8) {
      v_reset_reason = 0x20;
      DAT_00e7fe = 0xffdf;
      __software_reset();
      return;
    }
    v_mon_status = v_mon_status | 8;
    v_wdm_state = ';';
  }
  return;
}


/* ---- disassembly ----
09a2fa  movb RL1,0xcf27
09a2fe  cmpb RL1,#0x3b
09a302  jmpr cc_EQ,0x09a35a
09a304  mov r13,r12
09a306  mov r12,#0xe7e1
09a30a  mov r14,r13
09a30c  mov r13,#0xe7e3
09a310  mov r2,r14
09a312  movbz r14,RL2
09a314  calls 0x099a6a
09a318  mov r12,#0xe7e2
09a31c  mov r13,#0xe7e6
09a320  subb 0xe7e2,0xff1e
09a324  movb RL1,0xe7e2
09a328  movbz r14,RL1
09a32a  calls 0x099a6a
09a32e  movb RL1,0xe7e2
09a332  cmpb RL1,#0x7
09a334  jmpr cc_UGT,0x09a350
09a336  mov r12,#0x20
09a33a  mov 0xe7fc,r12
09a33e  mov r13,0xff1e
09a342  xor r13,#0x20
09a346  mov 0xe7fe,r13
09a34a  srst
09a34e  rets
09a350  LAB_09a350: bset 0xfd94.0x3
09a352  movb RL1,#0x3b
09a356  movb 0xcf27,RL1
09a35a  LAB_09a35a: rets
*/
