// air_maf_nvm_clear @ 0c8f98  (6 bytes)

/* Cold/NVM reset (0dde54): clears 0xC342 = 0 */

void air_maf_nvm_clear(void)

{
  DAT_00c342 = 0;
  return;
}


/* ---- disassembly ----
0c8f98  mov 0xc342,0xff1c
0c8f9c  rets
*/
