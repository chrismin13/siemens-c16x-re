// lam_o2_up_diag_boot_init @ 0c5cfa  (98 bytes)

/* Boot init (0dd90c): resets upstream O2 diagnostic state/counters (identical to 0c5c98) */

void lam_o2_up_diag_boot_init(void)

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
0c5cfa  mov 0xcf0a,0xff1c
0c5cfe  movb RL4,0x1e13
0c5d02  movb 0xf55e,RL4
0c5d06  movb RL5,0x1e19
0c5d0a  movb 0xf55d,RL5
0c5d0e  mov r4,0x1e16
0c5d12  mov 0xcf4e,r4
0c5d16  mov 0xcf0c,0xff1c
0c5d1a  mov 0xcf1c,0xff1c
0c5d1e  mov 0xcf1a,0xff1c
0c5d22  mov 0xcf10,0xff1c
0c5d26  mov 0xcf2a,0xff1c
0c5d2a  mov 0xcf28,0xff1c
0c5d2e  mov 0xcf26,0xff1c
0c5d32  mov 0xcf24,0xff1c
0c5d36  mov 0xcf22,0xff1c
0c5d3a  mov 0xcf20,0xff1c
0c5d3e  mov 0xcf1e,0xff1c
0c5d42  movb 0xcf0f,0xff1c
0c5d46  movb 0xcf0e,0xff1c
0c5d4a  mov 0xcf18,0xff1e
0c5d4e  mov 0xcf16,0xff1e
0c5d52  mov 0xcf14,0xff1e
0c5d56  mov 0xcf12,0xff1e
0c5d5a  rets
*/
