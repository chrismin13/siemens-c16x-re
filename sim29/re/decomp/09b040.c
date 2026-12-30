// sys_adapt_reset_trigger @ 09b040  (20 bytes)

/* Sets triplicated adaptation-reset flag 0xFDFE.0=1 (0xE7A0=2, 0xE7A1=3) and invokes
   sys_adapt_reset_all 09b054 (called by 0d1460) */

void sys_adapt_reset_trigger(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 | 1;
  DAT_00e7a0 = 2;
  DAT_00e7a1 = 3;
  sys_adapt_reset_all();
  return;
}


/* ---- disassembly ----
09b040  bset 0xfdfe.0x0
09b042  movb RL4,#0x2
09b044  movb 0xe7a0,RL4
09b048  movb RL5,#0x3
09b04a  movb 0xe7a1,RL5
09b04e  calls 0x09b054
09b052  rets
*/
