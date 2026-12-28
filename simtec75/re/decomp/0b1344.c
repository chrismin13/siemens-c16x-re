// imm_rx_0x380_eval @ 0b1344  (110 bytes)

/* immobiliser: CAN 0x380 asked for a check (byte1 bits6+7). Only when 0xCC9E.5 and immobiliser
   active 0xFD34.10: make a new challenge (imm_challenge_gen 0e0c22, once per key cycle via
   0xFD36.2), block via imm_block_engine path, start the cipher (09b138), queue the 0x480 reply
   (0b1b1a), set 0xF60A = 200 (2 s answer window). Body identical to imm_start_check (0b1274).
   Caller can_rx_380 (0b0d66) */

void imm_rx_0x380_eval(void)

{
  if (((DAT_00cc9e & 0x20) != 0) && ((DAT_00fd34 & 0x400) != 0)) {
    if ((v_can_flags & 4) == 0) {
      imm_challenge_gen();
      v_can_flags = v_can_flags | 4;
    }
    if (DAT_00cc80 != -1) {
      DAT_00fd34 = DAT_00fd34 & 0xdfff | 0x800;
      DAT_00f60a = 200;
      imm_crypto_start();
      imm_queue_tx_480();
      DAT_00cc9b = 0;
      DAT_00cc9c = 0;
      if (v_imm_state == '\0') {
        DAT_00cc9e = DAT_00cc9e & 0xf;
      }
      else {
        DAT_00cc9e = DAT_00cc9e & 0x8f | 0x80;
      }
      if (DAT_00cca3 == -0x5b) {
        DAT_00cc9e = DAT_00cc9e | 4;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b1344  movb RL1,0xcc9e
0b1348  jnb r1.0x5,0x0b13b0
0b134c  jnb 0xfd34.0xa,0x0b13b0
0b1350  jb 0xfd36.0x2,0x0b135a
0b1354  calls 0x0e0c22
0b1358  bset 0xfd36.0x2
0b135a  LAB_0b135a: movb RL1,0xcc80
0b135e  cmpb RL1,#0xff
0b1362  jmpr cc_EQ,0x0b13b0
0b1364  bset 0xfd34.0xb
0b1366  bclr 0xfd34.0xd
0b1368  mov r12,#0xc8
0b136c  mov 0xf60a,r12
0b1370  calls 0x09b138
0b1374  calls 0x0b1b1a
0b1378  movb 0xcc9b,0xff1c
0b137c  movb 0xcc9c,0xff1c
0b1380  movb RL1,#0x8f
0b1384  andb 0xcc9e,RL1
0b1388  movb RL2,0xcc9f
0b138c  jmpr cc_EQ,0x0b1398
0b138e  movb RL3,#0x80
0b1392  orb 0xcc9e,RL3
0b1396  jmpr cc_UC,0x0b13a0
0b1398  LAB_0b1398: movb RL1,#0x7f
0b139c  andb 0xcc9e,RL1
0b13a0  LAB_0b13a0: movb RL1,0xcca3
0b13a4  cmpb RL1,#0xa5
0b13a8  jmpr cc_NE,0x0b13b0
0b13aa  movb RL2,#0x4
0b13ac  orb 0xcc9e,RL2
0b13b0  LAB_0b13b0: rets
*/
