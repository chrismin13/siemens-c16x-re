// thr_adapt_wakeup_init @ 0d51a0  (20 bytes)

/* KL15-on init (0ddb62): clears post-off timer 0xF406 & flags 0xFD78.11/0xFD7A.11, sets ETC learn
   state 0xD300 = 2 */

void thr_adapt_wakeup_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xf7ff;
  DAT_00f406 = 0;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 & 0xf7ff;
  v_thr_adapt_state = 2;
  DAT_00f6ec = 0;
  return;
}


/* ---- disassembly ----
0d51a0  bclr 0xfd78.0xb
0d51a2  movb 0xf406,0xff1c
0d51a6  bclr 0xfd7a.0xb
0d51a8  mov r4,#0x2
0d51aa  mov 0xd300,r4
0d51ae  mov 0xf6ec,0xff1c
0d51b2  rets
*/
