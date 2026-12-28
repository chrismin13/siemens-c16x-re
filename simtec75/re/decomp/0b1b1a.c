// imm_queue_tx_480 @ 0b1b1a  (102 bytes)

/* immobiliser: queue task 0x55 (imm_tx_480) into the 0xCE93 ring when CAN is up (KL15 0xFD8A.11,
   not sleeping 0xFDA8.2, not bus-off 0xFD38.2 / 0xC7AE == 0), 0x0b1b2c. Separately, unless a 0x480
   send is already pending (0xF60A != 0) or no code is stored/unsecured (0xCCF2.0 or boot 0x3D00 ==
   0xFF, 0x0b1b6a), loads the 0xF60E timer = 10 */

void imm_queue_tx_480(void)

{
  if (((((v_pwr_flags & 0x800) != 0) && ((v_flt_active_50 & 4) == 0)) && ((v_can_rx_flags & 4) == 0)
      ) && (v_can_busoff_hold == '\0')) {
    (&v_sched_q3)[v_sched_q3_wr] = 0x55;
    v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
    if (v_sched_q3_wr == v_sched_q3_rd) {
      v_sys_flags = v_sys_flags | 0x1000;
      v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
    }
  }
  if (((DAT_00f60a != 0) || ((DAT_00ccf2 & 1) != 0)) || (DAT_003d00 == -1)) {
    DAT_00f60e = 10;
  }
  return;
}


/* ---- disassembly ----
0b1b1a  jnb 0xfd8a.0xb,0x0b1b5c
0b1b1e  jb 0xfda8.0x2,0x0b1b5c
0b1b22  jb 0xfd38.0x2,0x0b1b5c
0b1b26  movb RL1,0xc7ae
0b1b2a  jmpr cc_NE,0x0b1b5c
0b1b2c  movb RL2,#0x55
0b1b30  movbz r12,0xce12
0b1b34  movb [r12+#0xce93],RL2
0b1b38  movb RL1,0xce12
0b1b3c  addb RL1,#0x1
0b1b3e  andb RL1,#0x3f
0b1b42  movb 0xce12,RL1
0b1b46  cmpb RL1,0xce11
0b1b4a  jmpr cc_NE,0x0b1b5c
0b1b4c  bset 0xfd96.0xc
0b1b4e  movb RL3,0xce11
0b1b52  addb RL3,#0x1
0b1b54  andb RL3,#0x3f
0b1b58  movb 0xce11,RL3
0b1b5c  LAB_0b1b5c: mov r12,0xf60a
0b1b60  jmpr cc_NE,0x0b1b78
0b1b62  mov r13,0xccf2
0b1b66  jb r13.0x0,0x0b1b78
0b1b6a  extp 0x0, #0x1
0b1b6e  movb RL1,0x3d00
0b1b72  cmpb RL1,#0xff
0b1b76  jmpr cc_NE,0x0b1b7e
0b1b78  LAB_0b1b78: mov r12,#0xa
0b1b7a  mov 0xf60e,r12
0b1b7e  LAB_0b1b7e: rets
*/
