// diag_ae_cpid3d @ 0b9862  (66 bytes)

/* Tester $AE 3D: factory test mode on/off (FDBE.6): only faults with flag 0x10 are stored and the
   factory-only tests are unlocked. Refused on this car (E3 03 00): boot byte 0x03D00 must be 0xFF
   and is 0. Stores nothing */

void diag_ae_cpid3d(void)

{
  if (DAT_00c736 == '\a') {
    if (DAT_003d00 != -1) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      return;
    }
    v_eng_flags = v_eng_flags | 0x40;
    return;
  }
  if (DAT_00c736 != '\0') {
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
    return;
  }
  v_eng_flags = v_eng_flags & 0xffbf;
  return;
}


/* ---- disassembly ----
0b9862  movb RL1,0xc736
0b9866  cmpb RL1,#0x7
0b9868  jmpr cc_NE,0x0b988c
0b986a  extp 0x0, #0x1
0b986e  movb RL2,0x3d00
0b9872  cmpb RL2,#0xff
0b9876  jmpr cc_NE,0x0b987c
0b9878  bset 0xfdbe.0x6
0b987a  rets
0b987c  LAB_0b987c: movb RL1,#0x3
0b987e  movb 0xd0cd,RL1
0b9882  movb 0xd0ce,0xff1c
0b9886  calls 0x0ae094
0b988a  rets
0b988c  LAB_0b988c: movb RL1,0xc736
0b9890  jmpr cc_NE,0x0b9896
0b9892  bclr 0xfdbe.0x6
0b9894  rets
0b9896  LAB_0b9896: movb RL1,#0x31
0b989a  movb 0xf435,RL1
0b989e  calls 0x0b908a
0b98a2  rets
*/
