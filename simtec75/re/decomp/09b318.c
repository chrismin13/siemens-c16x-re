// nvm_calram_init @ 09b318  (18 bytes)

/* boot: if !0xFD84.0 and !0xF3A0.12 copies full cal (0xEFF0 bytes) to overlay RAM via 09b406 */

void nvm_calram_init(void)

{
  if (((v_nvm_flags & 1) == 0) && ((DAT_00f3a0 & 0x1000) == 0)) {
    nvm_calram_copy();
  }
  return;
}


/* ---- disassembly ----
09b318  jb 0xfd84.0x0,0x09b328
09b31c  mov r12,0xf3a0
09b320  jb r12.0xc,0x09b328
09b324  calls 0x09b406
09b328  LAB_09b328: rets
*/
