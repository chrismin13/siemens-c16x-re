// sens_pedal_diag_kl15_init @ 0d0448  (48 bytes)

/* KL15 init (0ddb62): calls 0d09b6 and resets redundant APP fault latches 0xFDFE.7..9 and mirrors
   0xE7BE..C3=(1,2) */

void sens_pedal_diag_kl15_init(void)

{
  ushort uVar1;
  
  sens_pedal_diag_reset();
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
0d0448  calla cc_UC,0x0d09b6
0d044c  bclr 0xfdfe.0x7
0d044e  movb RL4,#0x1
0d0450  movb 0xe7be,RL4
0d0454  movb RL5,#0x2
0d0456  movb 0xe7bf,RL5
0d045a  bclr 0xfdfe.0x8
0d045c  movb RL3,#0x1
0d045e  movb 0xe7c0,RL3
0d0462  movb RL2,#0x2
0d0464  movb 0xe7c1,RL2
0d0468  bclr 0xfdfe.0x9
0d046a  movb RL1,#0x1
0d046c  movb 0xe7c2,RL1
0d0470  movb RL4,#0x2
0d0472  movb 0xe7c3,RL4
0d0476  rets
*/
