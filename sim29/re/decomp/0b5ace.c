// imm_crank_recheck_arm @ 0b5ace  (10 bytes)

/* Crank/run hook (0ddcb2): when engine synced (0xFDAA.12), arm running re-verify timer via 0b67ba
    */

void imm_crank_recheck_arm(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    imm_reverify_timer_arm();
  }
  return;
}


/* ---- disassembly ----
0b5ace  jnb 0xfdaa.0xc,0x0b5ad6
0b5ad2  calls 0x0b67ba
0b5ad6  LAB_0b5ad6: rets
*/
