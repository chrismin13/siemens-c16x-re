// diag_ae_imm_65 @ 0b993c  (12 bytes)

/* $AE CPID 0x65 (len 2, engine stopped): queues task 0x55 (ECU sends 0x480) */

void diag_ae_imm_65(void)

{
  sys_queue_task55();
  v_diag_len = 2;
  return;
}


/* ---- disassembly ----
0b993c  calls 0x0b1ea4
0b9940  mov r12,#0x2
0b9942  mov 0xf428,r12
0b9946  rets
*/
