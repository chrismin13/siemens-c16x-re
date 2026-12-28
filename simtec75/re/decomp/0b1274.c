// imm_start_check @ 0b1274  (140 bytes)

/* immobiliser: at the first crank tooth: if the release from the last run is still held (0xCC9E.4)
   just stops the timers, otherwise, if one is due (0xCC9E.5), starts a new challenge. It evaluates
   no answer, that is done in can_rx_488 (0b19ea) */

void imm_start_check(void)

{
  if ((DAT_00fd34 & 0x400) != 0) {
    if ((DAT_00cc9e & 0x10) != 0) {
      DAT_00f60c = 0;
      DAT_00f60a = 0;
      DAT_00cc9e = DAT_00cc9e & 0xef;
      return;
    }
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
  }
  return;
}


/* ---- disassembly ----
0b1274  jnb 0xfd34.0xa,0x0b12fe
0b1278  movb RL1,0xcc9e
0b127c  jnb r1.0x4,0x0b1292
0b1280  mov 0xf60c,0xff1c
0b1284  mov 0xf60a,0xff1c
0b1288  movb RL2,#0xef
0b128c  andb 0xcc9e,RL2
0b1290  rets
0b1292  LAB_0b1292: movb RL1,0xcc9e
0b1296  jnb r1.0x5,0x0b12fe
0b129a  jnb 0xfd34.0xa,0x0b12fe
0b129e  jb 0xfd36.0x2,0x0b12a8
0b12a2  calls 0x0e0c22
0b12a6  bset 0xfd36.0x2
0b12a8  LAB_0b12a8: movb RL1,0xcc80
0b12ac  cmpb RL1,#0xff
0b12b0  jmpr cc_EQ,0x0b12fe
0b12b2  bset 0xfd34.0xb
0b12b4  bclr 0xfd34.0xd
0b12b6  mov r12,#0xc8
0b12ba  mov 0xf60a,r12
0b12be  calls 0x09b138
0b12c2  calls 0x0b1b1a
0b12c6  movb 0xcc9b,0xff1c
0b12ca  movb 0xcc9c,0xff1c
0b12ce  movb RL1,#0x8f
0b12d2  andb 0xcc9e,RL1
0b12d6  movb RL2,0xcc9f
0b12da  jmpr cc_EQ,0x0b12e6
0b12dc  movb RL3,#0x80
0b12e0  orb 0xcc9e,RL3
0b12e4  jmpr cc_UC,0x0b12ee
0b12e6  LAB_0b12e6: movb RL1,#0x7f
0b12ea  andb 0xcc9e,RL1
0b12ee  LAB_0b12ee: movb RL1,0xcca3
0b12f2  cmpb RL1,#0xa5
0b12f6  jmpr cc_NE,0x0b12fe
0b12f8  movb RL2,#0x4
0b12fa  orb 0xcc9e,RL2
0b12fe  LAB_0b12fe: rets
*/
