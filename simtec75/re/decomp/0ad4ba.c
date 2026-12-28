// diag_init @ 0ad4ba  (92 bytes)

/* clear 0xFD02/0xFD04/0xFD00, 0xF426 = 0xFF, addressing 0xF434 = 1, state 0xF433 = 1 (|2 if boot
   0x3FBE==0xFF, |4 if 0x3D00==0xFF), S3 timeout 0xF42E = 0x1FB (5.07 s) */

void diag_init(void)

{
  DAT_00fd02 = 0;
  DAT_00fd04 = 0;
  DAT_00f426 = 0xff;
  DAT_00d0ca = 0;
  DAT_00fd00 = 0;
  DAT_00f434 = 1;
  if (DAT_003fbe == -1) {
    v_diag_sec_state = 3;
  }
  else {
    v_diag_sec_state = 1;
  }
  if (DAT_003d00 == -1) {
    v_diag_sec_state = v_diag_sec_state | 4;
  }
  DAT_00f42e = 0x1fb;
  DAT_00f604 = 0;
  return;
}


/* ---- disassembly ----
0ad4ba  mov 0xfd02,0xff1c
0ad4be  mov 0xfd04,0xff1c
0ad4c2  mov r12,#0xff
0ad4c6  mov 0xf426,r12
0ad4ca  movb 0xd0ca,0xff1c
0ad4ce  mov 0xfd00,0xff1c
0ad4d2  movb RL1,#0x1
0ad4d4  movb 0xf434,RL1
0ad4d8  extp 0x0, #0x1
0ad4dc  movb RL2,0x3fbe
0ad4e0  cmpb RL2,#0xff
0ad4e4  jmpr cc_NE,0x0ad4ee
0ad4e6  movb RL3,#0x3
0ad4e8  movb 0xf433,RL3
0ad4ec  jmpr cc_UC,0x0ad4f4
0ad4ee  LAB_0ad4ee: movb RL1,#0x1
0ad4f0  movb 0xf433,RL1
0ad4f4  LAB_0ad4f4: extp 0x0, #0x1
0ad4f8  movb RL1,0x3d00
0ad4fc  cmpb RL1,#0xff
0ad500  jmpr cc_NE,0x0ad508
0ad502  movb RL2,#0x4
0ad504  orb 0xf433,RL2
0ad508  LAB_0ad508: mov r12,#0x1fb
0ad50c  mov 0xf42e,r12
0ad510  mov 0xf604,0xff1c
0ad514  rets
*/
