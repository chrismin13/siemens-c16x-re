// lam_heater_diag_init @ 0d8ab6  (112 bytes)

/* init front O2 diag state 0xF4C8..0xF4F5, thresholds 0x70870/72/88 (verified) */

void lam_heater_diag_init(void)

{
  byte bVar1;
  
  DAT_00f4c8 = DAT_00f4c8 & 0xff00;
  DAT_00f4d0 = 0;
  DAT_00f4cc = 0;
  DAT_00f4ce = 0;
  DAT_00f4cd = 0;
  DAT_00f4f5 = 0xff;
  DAT_00f4d2 = c_o2_up_init_max << 6;
  DAT_00f4d4 = c_o2_up_init_min << 6;
  DAT_00f4d6 = c_o2_up_init_max;
  DAT_00f4d8 = c_o2_up_init_min;
  DAT_00f4da = c_o2_up_filt_min;
  DAT_00f4f4 = 0;
  DAT_00f4f2 = 0;
  DAT_00f4e0 = 0;
  DAT_00f4de = 0;
  DAT_00f4dc = 0;
  bVar1 = 0;
  do {
    (&DAT_00f4e6)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 6);
  return;
}


/* ---- disassembly ----
0d8ab6  mov r12,#0xff00
0d8aba  and 0xf4c8,r12
0d8abe  mov 0xf4d0,0xff1c
0d8ac2  movb 0xf4cc,0xff1c
0d8ac6  movb 0xf4ce,0xff1c
0d8aca  movb 0xf4cd,0xff1c
0d8ace  movb 0xf4f5,0xff1e
0d8ad2  mov r12,0x870
0d8ad6  shl r12,#0x6
0d8ad8  mov 0xf4d2,r12
0d8adc  mov r13,0x872
0d8ae0  shl r13,#0x6
0d8ae2  mov 0xf4d4,r13
0d8ae6  mov r14,0x870
0d8aea  mov 0xf4d6,r14
0d8aee  mov r15,0x872
0d8af2  mov 0xf4d8,r15
0d8af6  mov r1,0x888
0d8afa  mov 0xf4da,r1
0d8afe  movb 0xf4f4,0xff1c
0d8b02  mov 0xf4f2,0xff1c
0d8b06  mov 0xf4e0,0xff1c
0d8b0a  mov 0xf4de,0xff1c
0d8b0e  mov 0xf4dc,0xff1c
0d8b12  movb RL1,#0x0
0d8b14  LAB_0d8b14: mov r12,#0x0
0d8b16  movbz r13,RL1
0d8b18  shl r13,#0x1
0d8b1a  mov [r13+#0xf4e6],r12
0d8b1e  addb RL1,#0x1
0d8b20  cmpb RL1,#0x5
0d8b22  jmpr cc_ULE,0x0d8b14
0d8b24  rets
*/
