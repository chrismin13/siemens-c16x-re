// diag_proc_fault_nvm_clr @ 09f37a  (4 bytes)

/* NVM adapt-clear hook (0dde54): clears ECM processor fault latch 0xFDF2.3 */

void diag_proc_fault_nvm_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 & 0xfff7;
  return;
}


/* ---- disassembly ----
09f37a  bclr 0xfdf2.0x3
09f37c  rets
*/
