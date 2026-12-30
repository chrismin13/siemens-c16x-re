// sens_pedal_latch_nvm_clear @ 0d0478  (44 bytes)

/* NVM freeze clear hook (0ddee4): resets redundant APP fault latches 0xFDFE.7..9 and mirrors
   0xE7BE..C3=(1,2) */

void sens_pedal_latch_nvm_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xff7f;
  v_app1_flt_mirror = 1;
  DAT_00e7bf = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xfeff;
  v_app2_flt_mirror = 1;
  DAT_00e7c1 = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xfdff;
  v_app_corr_flt_mirror = 1;
  DAT_00e7c3 = 2;
  return;
}


/* ---- disassembly ----
0d0478  bclr 0xfdfe.0x7
0d047a  movb RL4,#0x1
0d047c  movb 0xe7be,RL4
0d0480  movb RL5,#0x2
0d0482  movb 0xe7bf,RL5
0d0486  bclr 0xfdfe.0x8
0d0488  movb RL3,#0x1
0d048a  movb 0xe7c0,RL3
0d048e  movb RL2,#0x2
0d0490  movb 0xe7c1,RL2
0d0494  bclr 0xfdfe.0x9
0d0496  movb RL1,#0x1
0d0498  movb 0xe7c2,RL1
0d049c  movb RL4,#0x2
0d049e  movb 0xe7c3,RL4
0d04a2  rets
*/
