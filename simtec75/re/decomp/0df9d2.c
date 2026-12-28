// diag_sec_boot_lock @ 0df9d2  (18 bytes)

/* Locks the tester security access ($27) at start: F3BA = 1, F454 = 1, count C17E = 11. With F3BA
   not 4, $27 answers NRC 37 (0ada3e) */

void diag_sec_boot_lock(void)

{
  DAT_00f3ba = 1;
  DAT_00f454 = 1;
  v_sec_boot_delay = 0xb;
  return;
}


/* ---- disassembly ----
0df9d2  movb RL1,#0x1
0df9d4  movb 0xf3ba,RL1
0df9d8  movb 0xf454,RL1
0df9dc  mov r12,#0xb
0df9de  mov 0xc17e,r12
0df9e2  rets
*/
