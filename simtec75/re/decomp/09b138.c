// imm_crypto_start @ 09b138  (88 bytes)

/* immobiliser: start the answer cipher. Copies the 4 ASCII bytes "OPEL" from program
   0x93457..0x9345A into 0xCCC1..0xCCC4 (0x09b13c, cited 93457), sets crypto state 0xE002 = 1, and
   queues cipher task 0x53 into the 0xCE93 ring (0x09b162). Called from imm_task (0b1076),
   imm_start_check (0b1274) and imm_rx_0x380_eval (0b1344) */

void imm_crypto_start(void)

{
  DAT_00ccc1 = DAT_093457;
  DAT_00ccc2 = DAT_093458;
  DAT_00ccc3 = DAT_093459;
  DAT_00ccc4 = DAT_09345a;
  v_imm_crypto_state = 1;
  (&v_sched_q3)[v_sched_q3_wr] = 0x53;
  v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
  if (v_sched_q3_wr == v_sched_q3_rd) {
    v_sys_flags = v_sys_flags | 0x1000;
    v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
  }
  return;
}


/* ---- disassembly ----
09b138  movb RL1,0xb457
09b13c  movb 0xccc1,RL1
09b140  movb RL2,0xb458
09b144  movb 0xccc2,RL2
09b148  movb RL3,0xb459
09b14c  movb 0xccc3,RL3
09b150  movb RL4,0xb45a
09b154  movb 0xccc4,RL4
09b158  movb RL5,#0x1
09b15a  movb 0xe002,RL5
09b15e  movb RL1,#0x53
09b162  movbz r12,0xce12
09b166  movb [r12+#0xce93],RL1
09b16a  movb RL2,0xce12
09b16e  addb RL2,#0x1
09b170  andb RL2,#0x3f
09b174  movb 0xce12,RL2
09b178  cmpb RL2,0xce11
09b17c  jmpr cc_NE,0x09b18e
09b17e  bset 0xfd96.0xc
09b180  movb RL3,0xce11
09b184  addb RL3,#0x1
09b186  andb RL3,#0x3f
09b18a  movb 0xce11,RL3
09b18e  LAB_09b18e: rets
*/
