// nvm_calram_patch_check @ 09b32a  (10 bytes)

/* if 0xFD84.3 calls nvm_calram_patch_restore (09b46c) */

void nvm_calram_patch_check(void)

{
  if ((v_nvm_flags & 8) != 0) {
    nvm_calram_patch_restore();
  }
  return;
}


/* ---- disassembly ----
09b32a  jnb 0xfd84.0x3,0x09b332
09b32e  calls 0x09b46c
09b332  LAB_09b332: rets
*/
