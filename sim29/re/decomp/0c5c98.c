// lam_o2_up_diag_crank_init @ 0c5c98  (98 bytes)

/* Crank init (0ddd88): resets upstream O2 diagnostic state/counters 0xCF0A..0xCF2A, 0xCF4E,
   0xF55D..0xF55E */

void lam_o2_up_diag_crank_init(void)

{
  DAT_00cf0a = 0;
  DAT_00f55e = DAT_0f1e13;
  DAT_00f55d = DAT_0f1e19;
  DAT_00cf4e = DAT_0f1e16;
  DAT_00cf0c = 0;
  DAT_00cf1c = 0;
  DAT_00cf1a = 0;
  DAT_00cf10 = 0;
  DAT_00cf2a = 0;
  DAT_00cf28 = 0;
  DAT_00cf26 = 0;
  DAT_00cf24 = 0;
  DAT_00cf22 = 0;
  DAT_00cf20 = 0;
  DAT_00cf1e = 0;
  DAT_00cf0f = 0;
  DAT_00cf0e = 0;
  DAT_00cf18 = 0xffff;
  DAT_00cf16 = 0xffff;
  DAT_00cf14 = 0xffff;
  DAT_00cf12 = 0xffff;
  return;
}


/* ---- disassembly ----
0c5c98  mov 0xcf0a,0xff1c
0c5c9c  movb RL4,0x1e13
0c5ca0  movb 0xf55e,RL4
0c5ca4  movb RL5,0x1e19
0c5ca8  movb 0xf55d,RL5
0c5cac  mov r4,0x1e16
0c5cb0  mov 0xcf4e,r4
0c5cb4  mov 0xcf0c,0xff1c
0c5cb8  mov 0xcf1c,0xff1c
0c5cbc  mov 0xcf1a,0xff1c
0c5cc0  mov 0xcf10,0xff1c
0c5cc4  mov 0xcf2a,0xff1c
0c5cc8  mov 0xcf28,0xff1c
0c5ccc  mov 0xcf26,0xff1c
0c5cd0  mov 0xcf24,0xff1c
0c5cd4  mov 0xcf22,0xff1c
0c5cd8  mov 0xcf20,0xff1c
0c5cdc  mov 0xcf1e,0xff1c
0c5ce0  movb 0xcf0f,0xff1c
0c5ce4  movb 0xcf0e,0xff1c
0c5ce8  mov 0xcf18,0xff1e
0c5cec  mov 0xcf16,0xff1e
0c5cf0  mov 0xcf14,0xff1e
0c5cf4  mov 0xcf12,0xff1e
0c5cf8  rets
*/
