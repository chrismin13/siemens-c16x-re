// misf_nvm_default @ 0c6a36  (10 bytes)

/* NVM default (0dde88): clears persisted misfire counters 0xE114 and 0xE116 */

void misf_nvm_default(void)

{
  DAT_00e114 = 0;
  DAT_00e116 = 0;
  return;
}


/* ---- disassembly ----
0c6a36  mov 0xe114,0xff1c
0c6a3a  mov 0xe116,0xff1c
0c6a3e  rets
*/
