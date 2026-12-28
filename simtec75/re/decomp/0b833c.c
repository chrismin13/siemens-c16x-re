// diag_3b_didA8 @ 0b833c  (10 bytes)

/* Tester write $3B A8: overwrites the whole engine oil life record with 40 bytes from the tester
   (0cb752: E42C, E42E, E698-E69F, E41A, C901, CB1B). Needs security level 2 */

void diag_3b_didA8(void)

{
  sys_ols_diag_write(v_diag_req_ptr);
  return;
}


/* ---- disassembly ----
0b833c  mov r12,0xf422
0b8340  calls 0x0cb752
0b8344  rets
*/
