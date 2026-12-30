// sys_adapt_reset_boot_check @ 09afea  (10 bytes)

/* Boot init (0dd90c): if triplicated warm-RAM flag 0xFDFE.0 set, calls sys_adapt_reset_all 09b054
    */

void sys_adapt_reset_boot_check(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  if ((uVar1 & 1) != 0) {
    sys_adapt_reset_all();
  }
  return;
}


/* ---- disassembly ----
09afea  jnb 0xfdfe.0x0,0x09aff2
09afee  calls 0x09b054
09aff2  LAB_09aff2: rets
*/
