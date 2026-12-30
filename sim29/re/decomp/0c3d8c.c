// lam_adapt_nvm_clear @ 0c3d8c  (18 bytes)

/* Cold/NVM reset (0dde54): clear LTFT NVM accumulators 0xCE3E, 0xCE48, 0xCE4A, 0xCE54 */

void lam_adapt_nvm_clear(void)

{
  DAT_00ce3e = 0;
  DAT_00ce48 = 0;
  DAT_00ce4a = 0;
  DAT_00ce54 = 0;
  return;
}


/* ---- disassembly ----
0c3d8c  mov 0xce3e,0xff1c
0c3d90  mov 0xce48,0xff1c
0c3d94  mov 0xce4a,0xff1c
0c3d98  mov 0xce54,0xff1c
0c3d9c  rets
*/
