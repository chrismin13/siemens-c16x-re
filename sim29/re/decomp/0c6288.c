// lam_o2_dn_diag_crank_init @ 0c6288  (102 bytes)

/* Crank init (0ddd88): resets downstream O2 diagnostic state/counters 0xCF2C..0xCF50,
   0xF561..0xF562 */

void lam_o2_dn_diag_crank_init(void)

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
0c6288  mov 0xcf0a,0xff1c
0c628c  movb RL4,0x1e12
0c6290  movb 0xf562,RL4
0c6294  movb RL5,0x1e18
0c6298  movb 0xf561,RL5
0c629c  mov r4,0x1e14
0c62a0  mov 0xcf50,r4
0c62a4  mov 0xcf2c,0xff1c
0c62a8  movb 0xcf30,0xff1c
0c62ac  mov 0xcf3e,0xff1c
0c62b0  mov 0xcf3c,0xff1c
0c62b4  mov 0xcf32,0xff1c
0c62b8  mov 0xcf4c,0xff1c
0c62bc  mov 0xcf4a,0xff1c
0c62c0  mov 0xcf48,0xff1c
0c62c4  mov 0xcf46,0xff1c
0c62c8  mov 0xcf44,0xff1c
0c62cc  mov 0xcf42,0xff1c
0c62d0  mov 0xcf40,0xff1c
0c62d4  movb 0xcf2f,0xff1c
0c62d8  movb 0xcf2e,0xff1c
0c62dc  mov 0xcf3a,0xff1e
0c62e0  mov 0xcf38,0xff1e
0c62e4  mov 0xcf36,0xff1e
0c62e8  mov 0xcf34,0xff1e
0c62ec  rets
*/
