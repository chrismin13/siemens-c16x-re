// diag_svc_20_exec @ 0d8fb2  (56 bytes)

/* Tester service $20, and the end of a session after the tester time-out (0ade48). NRC 12 when a
   request has more than one byte. Ends the session (FD02.10), the security access, a fault readout
   (0d90ea), the data lists (0b8812) and every tester control (0b908a), and switches normal CAN
   traffic back on */

void diag_svc_20_exec(void)

{
  v_diag_nrc = 0x12;
  if ((v_diag_len == 1) || ((DAT_00fd02 & 0x400) != 0)) {
    DAT_00fd02 = DAT_00fd02 & 0xfbff;
    diag_session_flag_clear();
    diag_security_init();
    diag_comm_enable();
    diag_a9_reset();
    diag_dpid_sched_reset();
    diag_devctl_stop_all();
    diag_init();
    v_diag_nrc = 0;
  }
  return;
}


/* ---- disassembly ----
0d8fb2  movb RL1,#0x12
0d8fb6  movb 0xf435,RL1
0d8fba  mov r12,0xf428
0d8fbe  cmp r12,#0x1
0d8fc0  jmpr cc_EQ,0x0d8fc6
0d8fc2  jnb 0xfd02.0xa,0x0d8fe8
0d8fc6  LAB_0d8fc6: bclr 0xfd02.0xa
0d8fc8  calls 0x0ad7fa
0d8fcc  calls 0x0ad9e6
0d8fd0  calls 0x0addaa
0d8fd4  calls 0x0d90ea
0d8fd8  calls 0x0b8812
0d8fdc  calls 0x0b908a
0d8fe0  calls 0x0ad4ba
0d8fe4  movb 0xf435,0xff1c
0d8fe8  LAB_0d8fe8: rets
*/
