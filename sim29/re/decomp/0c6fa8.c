// lam_htr2_crank_off @ 0c6fa8  (52 bytes)

/* Crank init (0ddd88): sets downstream O2 heater 2 state 0xCF52=0 and zeroes v_lam_htr2_duty
   (0xF7C2) */

int lam_htr2_crank_off(void)

{
  byte bVar1;
  
  v_lam_htr2_state = 0;
  bVar1 = DAT_00cf5c;
  v_lam_htr2_pct = bVar1;
  DAT_00cf56 = 0;
  DAT_00cf55 = 0;
  DAT_00cf57 = 0;
  DAT_00cf58 = 0;
  v_lam_htr2_duty = (short)((uint)bVar1 * 12000000 >> 0x10);
  return (uint)bVar1 * 12000000;
}


/* ---- disassembly ----
0c6fa8  mov 0xcf52,0xff1c
0c6fac  movb RL4,0xcf5c
0c6fb0  movb 0xcf54,RL4
0c6fb4  movb 0xcf56,0xff1c
0c6fb8  movb 0xcf55,0xff1c
0c6fbc  movb 0xcf57,0xff1c
0c6fc0  movb 0xcf58,0xff1c
0c6fc4  movbz r4,RL4
0c6fc6  shl r4,#0x8
0c6fc8  mov r2,#0xb71b
0c6fcc  mulu r4,r2
0c6fce  mov r5,0xfe0c
0c6fd2  mov r4,0xfe0e
0c6fd6  mov 0xf7c2,0xfe0c
0c6fda  rets
*/
