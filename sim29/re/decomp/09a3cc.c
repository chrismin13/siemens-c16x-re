// sys_rst_fallback_clear @ 09a3cc  (14 bytes)

/* Clears fallback warm-reset reason pair 0xE7F8 and 0xE7FA to 0 (called on clean
   power-down/shutdown 0d1318, 0e9a18) */

void sys_rst_fallback_clear(void)

{
  v_sys_rst_fallback = 0;
  DAT_00e7fa = 0;
  return;
}


/* ---- disassembly ----
09a3cc  mov r4,#0x0
09a3ce  mov 0xe7f8,r4
09a3d2  mov r5,#0x0
09a3d4  mov 0xe7fa,r5
09a3d8  rets
*/
