// imm_queue_tx_490 @ 0b1bec  (68 bytes)

/* immobiliser: queue task 0x56 (imm_tx_490, the secret export) into the 0xCE53 ring when CAN is up
   (same gates as imm_queue_tx_480: 0xFD8A.11, 0xFDA8.2, 0xFD38.2, 0xC7AE == 0), 0x0b1bfe. Called by
   can_rx_488 (0b149e) after an accepted $3B 6C export request */

void imm_queue_tx_490(void)

{
  if (((((v_pwr_flags & 0x800) != 0) && ((v_flt_active_50 & 4) == 0)) && ((v_can_rx_flags & 4) == 0)
      ) && (v_can_busoff_hold == '\0')) {
    (&v_sched_q2)[v_sched_q2_wr] = 0x56;
    v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
    if (v_sched_q2_wr == v_sched_q2_rd) {
      v_sys_flags = v_sys_flags | 0x800;
      v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0b1bec  jnb 0xfd8a.0xb,0x0b1c2e
0b1bf0  jb 0xfda8.0x2,0x0b1c2e
0b1bf4  jb 0xfd38.0x2,0x0b1c2e
0b1bf8  movb RL1,0xc7ae
0b1bfc  jmpr cc_NE,0x0b1c2e
0b1bfe  movb RL2,#0x56
0b1c02  movbz r12,0xce10
0b1c06  movb [r12+#0xce53],RL2
0b1c0a  movb RL1,0xce10
0b1c0e  addb RL1,#0x1
0b1c10  andb RL1,#0x3f
0b1c14  movb 0xce10,RL1
0b1c18  cmpb RL1,0xce0f
0b1c1c  jmpr cc_NE,0x0b1c2e
0b1c1e  bset 0xfd96.0xb
0b1c20  movb RL3,0xce0f
0b1c24  addb RL3,#0x1
0b1c26  andb RL3,#0x3f
0b1c2a  movb 0xce0f,RL3
0b1c2e  LAB_0b1c2e: rets
*/
