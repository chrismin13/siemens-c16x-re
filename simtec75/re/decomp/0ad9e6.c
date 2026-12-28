// diag_security_init @ 0ad9e6  (70 bytes)

/* 0xF433 = 1 (|2 if boot 0x3FBE == 0xFF, |4 if 0x3D00 == 0xFF or 0xC8A1 == 0), 0xF454 = 1/2 */

void diag_security_init(void)

{
  if (DAT_003fbe == -1) {
    v_diag_sec_state = 3;
  }
  else {
    v_diag_sec_state = 1;
  }
  if ((DAT_003d00 != -1) && (v_prog_counter == '\0')) {
    DAT_00f454 = 1;
    return;
  }
  v_diag_sec_state = v_diag_sec_state | 4;
  DAT_00f454 = 2;
  return;
}


/* ---- disassembly ----
0ad9e6  extp 0x0, #0x1
0ad9ea  movb RL1,0x3fbe
0ad9ee  cmpb RL1,#0xff
0ad9f2  jmpr cc_NE,0x0ad9fc
0ad9f4  movb RL2,#0x3
0ad9f6  movb 0xf433,RL2
0ad9fa  jmpr cc_UC,0x0ada02
0ad9fc  LAB_0ad9fc: movb RL1,#0x1
0ad9fe  movb 0xf433,RL1
0ada02  LAB_0ada02: extp 0x0, #0x1
0ada06  movb RL1,0x3d00
0ada0a  cmpb RL1,#0xff
0ada0e  jmpr cc_EQ,0x0ada16
0ada10  movb RL2,0xc8a1
0ada14  jmpr cc_EQ,0x0ada24
0ada16  LAB_0ada16: movb RL1,#0x4
0ada18  orb 0xf433,RL1
0ada1c  caseD_61: movb RL2,#0x2
0ada1e  movb 0xf454,RL2
0ada22  rets
0ada24  LAB_0ada24: movb RL1,#0x1
0ada26  movb 0xf454,RL1
0ada2a  rets
*/
