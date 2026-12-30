// lam_o2_dn_diag_boot_init @ 0c62ee  (102 bytes)

/* Boot init (0dd90c): resets downstream O2 diagnostic state/counters (identical to 0c6288) */

void lam_o2_dn_diag_boot_init(void)

{
  DAT_00cf0a = 0;
  DAT_00f562 = DAT_0f1e12;
  DAT_00f561 = DAT_0f1e18;
  DAT_00cf50 = DAT_0f1e14;
  DAT_00cf2c = 0;
  DAT_00cf30 = 0;
  DAT_00cf3e = 0;
  DAT_00cf3c = 0;
  DAT_00cf32 = 0;
  DAT_00cf4c = 0;
  DAT_00cf4a = 0;
  DAT_00cf48 = 0;
  DAT_00cf46 = 0;
  DAT_00cf44 = 0;
  DAT_00cf42 = 0;
  DAT_00cf40 = 0;
  DAT_00cf2f = 0;
  DAT_00cf2e = 0;
  DAT_00cf3a = 0xffff;
  DAT_00cf38 = 0xffff;
  DAT_00cf36 = 0xffff;
  DAT_00cf34 = 0xffff;
  return;
}


/* ---- disassembly ----
0c62ee  mov 0xcf0a,0xff1c
0c62f2  movb RL4,0x1e12
0c62f6  movb 0xf562,RL4
0c62fa  movb RL5,0x1e18
0c62fe  movb 0xf561,RL5
0c6302  mov r4,0x1e14
0c6306  mov 0xcf50,r4
0c630a  mov 0xcf2c,0xff1c
0c630e  movb 0xcf30,0xff1c
0c6312  mov 0xcf3e,0xff1c
0c6316  mov 0xcf3c,0xff1c
0c631a  mov 0xcf32,0xff1c
0c631e  mov 0xcf4c,0xff1c
0c6322  mov 0xcf4a,0xff1c
0c6326  mov 0xcf48,0xff1c
0c632a  mov 0xcf46,0xff1c
0c632e  mov 0xcf44,0xff1c
0c6332  mov 0xcf42,0xff1c
0c6336  mov 0xcf40,0xff1c
0c633a  movb 0xcf2f,0xff1c
0c633e  movb 0xcf2e,0xff1c
0c6342  mov 0xcf3a,0xff1e
0c6346  mov 0xcf38,0xff1e
0c634a  mov 0xcf36,0xff1e
0c634e  mov 0xcf34,0xff1e
0c6352  rets
*/
