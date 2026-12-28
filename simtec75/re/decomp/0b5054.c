// drv_flare_init @ 0b5054  (10 bytes)

/* seeds flare lockout ages 0xC7F8 = 0xC7F6 = 0xFF (expired) */

void drv_flare_init(void)

{
  v_flare_lockout = 0xff;
  v_flare_arm_age = 0xff;
  return;
}


/* ---- disassembly ----
0b5054  movb 0xc7f8,0xff1e
0b5058  movb 0xc7f6,0xff1e
0b505c  rets
*/
