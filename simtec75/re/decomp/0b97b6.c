// diag_ae_coil_test @ 0b97b6  (172 bytes)

/* Tester $AE 3C: factory test mode with chosen limits for the ignition coil check (C916 highest,
   C917 lowest, C915 filter, used in ign_coil_diag 0ba01e); also sets the radiator fan output to 0.
   Sets FDBE.6: only faults with flag 0x10 are stored and the factory-only tests are unlocked.
   Refused on this car (E3 03 00): boot byte 0x03D00 must be 0xFF and is 0. */

void diag_ae_coil_test(void)

{
  if (DAT_00c736 == '\a') {
    if (DAT_003d00 != -1) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      return;
    }
    DP8 = DP8 & 0xfffd | 2;
    DAT_00f726 = 0x493e;
    DAT_00f728 = 0;
    CC17 = T8 + 0x493e;
    __atomic(1);
    CC17IC = 0x51;
    T3IC = 0;
    __atomic(1);
    CCM4 = CCM4 & 0xff2f | 0xf0;
    P8 = P8 | 2;
    DAT_00c916 = DAT_00c73a;
    DAT_00c917 = DAT_00c73b;
    DAT_00c915 = DAT_00c73c;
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
0b97b6  movb RL1,0xc736
0b97ba  cmpb RL1,#0x7
0b97bc  jmpa cc_NE,0x0b984a
0b97c0  extp 0x0, #0x1
0b97c4  movb RL2,0x3d00
0b97c8  cmpb RL2,#0xff
0b97cc  jmpr cc_NE,0x0b983a
0b97ce  extr #0x2
0b97d0  mov 0xf162,#0x0
0b97d4  bclr 0xffd6.0x1
0b97d6  bset 0xffd4.0x1
0b97d8  bset 0xffd6.0x1
0b97da  mov r12,#0x493e
0b97de  mov 0xf726,r12
0b97e2  mov r13,0xf726
0b97e6  mov r15,#0x0
0b97e8  mulu r13,r15
0b97ea  mov r13,0xfe0c
0b97ee  mov r14,0xff1c
0b97f2  mov 0xf728,r13
0b97f6  mov r14,0xf726
0b97fa  sub r14,0xf728
0b97fe  add r14,0xf052
0b9802  mov 0xfe62,r14
0b9806  atomic #0x1
0b9808  bfldl 0xff22,#0xd0,#0xf0
0b980c  extr #0x2
0b980e  mov 0xf162,#0x51
0b9812  mov 0xff62,#0x0
0b9816  atomic #0x1
0b9818  bfldl 0xff22,#0x0,#0xf0
0b981c  bset 0xffd4.0x1
0b981e  movb RL3,0xc73a
0b9822  movb 0xc916,RL3
0b9826  movb RL4,0xc73b
0b982a  movb 0xc917,RL4
0b982e  movb RL5,0xc73c
0b9832  movb 0xc915,RL5
0b9836  bset 0xfdbe.0x6
0b9838  rets
0b983a  LAB_0b983a: movb RL1,#0x3
0b983c  movb 0xd0cd,RL1
0b9840  movb 0xd0ce,0xff1c
0b9844  calls 0x0ae094
0b9848  rets
0b984a  LAB_0b984a: movb RL1,0xc736
0b984e  jmpr cc_NE,0x0b9854
0b9850  bclr 0xfdbe.0x6
0b9852  rets
0b9854  LAB_0b9854: movb RL1,#0x31
0b9858  movb 0xf435,RL1
0b985c  calls 0x0b908a
0b9860  rets
*/
