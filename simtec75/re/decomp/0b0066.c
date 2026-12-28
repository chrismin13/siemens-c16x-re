// can_tx_sched_task @ 0b0066  (40 bytes)

/* task 0x5E (10 ms): when CAN up, run can_tx_sched over the 7 periodic messages */

void can_tx_sched_task(void)

{
  if (((((v_flt_active_50 & 4) == 0) && ((v_can_rx_flags & 4) == 0)) && (v_can_busoff_hold == '\0'))
     && (((DAT_00fd02 & 0x8000) == 0 && ((v_pwr_flags & 0x800) != 0)))) {
    DAT_00d12e = 0xc759;
    DAT_00d12c = 0;
    can_tx_sched();
  }
  return;
}


/* ---- disassembly ----
0b0066  jb 0xfda8.0x2,0x0b008c
0b006a  jb 0xfd38.0x2,0x0b008c
0b006e  movb RL1,0xc7ae
0b0072  jmpr cc_NE,0x0b008c
0b0074  jb 0xfd02.0xf,0x0b008c
0b0078  jnb 0xfd8a.0xb,0x0b008c
0b007c  mov r12,#0xc759
0b0080  mov 0xd12e,r12
0b0084  mov 0xd12c,0xff1c
0b0088  calls 0x0b008e
0b008c  LAB_0b008c: rets
*/
