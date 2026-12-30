// lam_htr1_stall_off @ 0c68c4  (50 bytes)

/* Stall init (0c4ad8): clears upstream O2 heater 1 state 0xD03A..0xD040 and sets v_lam_htr1_duty =
   0 */

int lam_htr1_stall_off(void)

{
  byte bVar1;
  
  v_lam_htr1_state = 0;
  DAT_00d03d = 0;
  DAT_00d040 = 0;
  DAT_00d03f = 0;
  DAT_00d03e = 0;
  v_lam_htr1_pct = 0;
  bVar1 = v_lam_htr1_pct;
  v_lam_htr1_duty = (short)((uint)bVar1 * 12000000 >> 0x10);
  return (uint)bVar1 * 12000000;
}


/* ---- disassembly ----
0c68c4  mov 0xd03a,0xff1c
0c68c8  movb 0xd03d,0xff1c
0c68cc  movb 0xd040,0xff1c
0c68d0  movb 0xd03f,0xff1c
0c68d4  movb 0xd03e,0xff1c
0c68d8  movb 0xd03c,0xff1c
0c68dc  movbz r4,0xd03c
0c68e0  shl r4,#0x8
0c68e2  mov r2,#0xb71b
0c68e6  mulu r4,r2
0c68e8  mov r5,0xfe0c
0c68ec  mov r4,0xfe0e
0c68f0  mov 0xf7c0,0xfe0c
0c68f4  rets
*/
