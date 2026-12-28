// diag_ae_cpid7a @ 0b9a06  (10 bytes)

/* Tester $AE 7A: resets the engine oil life to 100 % (request FD4A.6 with C901 = 0xFF, done in the
   1 s task 0cba82). Engine stopped. Stored: kept in the ECU memory at the next save (+0xE4) */

void diag_ae_cpid7a(void)

{
  v_diag_len = 2;
  v_diag_ign_flags = v_diag_ign_flags | 0x40;
  return;
}


/* ---- disassembly ----
0b9a06  mov r12,#0x2
0b9a08  mov 0xf428,r12
0b9a0c  bset 0xfd4a.0x6
0b9a0e  rets
*/
