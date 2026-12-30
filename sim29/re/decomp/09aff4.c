// sys_adapt_reset_flag_clear @ 09aff4  (16 bytes)

/* Clears triplicated adaptation-reset flag 0xFDFE.0=0 with check bytes 0xE7A0=1, 0xE7A1=2 (called
   by 0ddee4) */

void sys_adapt_reset_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xfffe;
  DAT_00e7a0 = 1;
  DAT_00e7a1 = 2;
  return;
}


/* ---- disassembly ----
09aff4  bclr 0xfdfe.0x0
09aff6  movb RL4,#0x1
09aff8  movb 0xe7a0,RL4
09affc  movb RL5,#0x2
09affe  movb 0xe7a1,RL5
09b002  rets
*/
