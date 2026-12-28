// imm_segment_check @ 0b1300  (68 bytes)

/* immobiliser: once per engine start, when 512 rpm is reached: uses up one of the free starts
   0xCC9F of an ECU that has not been secured yet (boot byte 0x3D00 = 0xFF); when none are left the
   immobiliser becomes active and the engine is blocked. Does nothing on a secured ECU */

void imm_segment_check(void)

{
  if ((DAT_00fd34 & 0x400) != 0) {
    v_can_flags = v_can_flags | 2;
    if (DAT_00cc80 == -1) {
      if ((v_imm_state != '\0') && (DAT_003d00 == -1)) {
        v_imm_state = v_imm_state + -1;
        return;
      }
      v_imm_state = '\0';
      DAT_00cc80 = '\0';
      DAT_00cc9e = DAT_00cc9e & 0x7f;
      if ((DAT_00fd34 & 0x1000) == 0) {
        imm_block_engine();
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b1300  jnb 0xfd34.0xa,0x0b1342
0b1304  bset 0xfd36.0x1
0b1306  movb RL1,0xcc80
0b130a  cmpb RL1,#0xff
0b130e  jmpr cc_NE,0x0b1342
0b1310  movb RL2,0xcc9f
0b1314  jmpr cc_EQ,0x0b132a
0b1316  extp 0x0, #0x1
0b131a  movb RL3,0x3d00
0b131e  cmpb RL3,#0xff
0b1322  jmpr cc_NE,0x0b132a
0b1324  addb 0xcc9f,0xff1e
0b1328  rets
0b132a  LAB_0b132a: movb 0xcc9f,0xff1c
0b132e  movb 0xcc80,0xff1c
0b1332  movb RL1,#0x7f
0b1336  andb 0xcc9e,RL1
0b133a  jb 0xfd34.0xc,0x0b1342
0b133e  calls 0x0b1430
0b1342  LAB_0b1342: rets
*/
