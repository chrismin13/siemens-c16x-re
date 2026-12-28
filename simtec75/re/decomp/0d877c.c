// lam_o2_down_diag_init @ 0d877c  (102 bytes)

/* init rear O2 diag state 0xF4F6..0xF51E, thresholds 0x70860/62/6C, 0xCBF7=0xCBF8=10 (verified) */

void lam_o2_down_diag_init(void)

{
  byte bVar1;
  
  DAT_00f4f6 = DAT_00f4f6 & 0xfff0;
  DAT_00f500 = c_o2_dn_init_min << 6;
  DAT_00f502 = c_o2_dn_init_max << 6;
  DAT_00f4fc = c_o2_dn_init_min;
  DAT_00f4fe = c_o2_dn_init_max;
  DAT_00f504 = c_o2_dn_filt_min;
  DAT_00f512 = 0;
  DAT_00f510 = 0;
  DAT_00f50a = 0;
  DAT_00f508 = 0;
  DAT_00f506 = 0;
  bVar1 = 0;
  do {
    (&DAT_00f514)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 6);
  DAT_00cbf8 = 10;
  DAT_00cbf7 = 10;
  return;
}


/* ---- disassembly ----
0d877c  mov r12,#0xfff0
0d8780  and 0xf4f6,r12
0d8784  mov r12,0x860
0d8788  shl r12,#0x6
0d878a  mov 0xf500,r12
0d878e  mov r13,0x862
0d8792  shl r13,#0x6
0d8794  mov 0xf502,r13
0d8798  mov r14,0x860
0d879c  mov 0xf4fc,r14
0d87a0  mov r15,0x862
0d87a4  mov 0xf4fe,r15
0d87a8  mov r1,0x86c
0d87ac  mov 0xf504,r1
0d87b0  movb 0xf512,0xff1c
0d87b4  mov 0xf510,0xff1c
0d87b8  mov 0xf50a,0xff1c
0d87bc  mov 0xf508,0xff1c
0d87c0  mov 0xf506,0xff1c
0d87c4  movb RL1,#0x0
0d87c6  LAB_0d87c6: mov r12,#0x0
0d87c8  movbz r13,RL1
0d87ca  shl r13,#0x1
0d87cc  mov [r13+#0xf514],r12
0d87d0  addb RL1,#0x1
0d87d2  cmpb RL1,#0x5
0d87d4  jmpr cc_ULE,0x0d87c6
0d87d6  movb RL1,#0xa
0d87d8  movb 0xcbf8,RL1
0d87dc  movb 0xcbf7,RL1
0d87e0  rets
*/
