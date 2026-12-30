// sens_vref_init_kl15 @ 0dadf2  (98 bytes)

/* KL15-on init (0ddb62): resets VREF state (0db242), clears 0xE7C9..0xE7D2 & 0xFDFE.10..14, zeros
   VREF delta filters 0xE4EE/0xE4F0, runs 0dae54 */

void sens_vref_init_kl15(void)

{
  ushort uVar1;
  
  sens_vref_state_reset();
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xfbff;
  DAT_00e7c9 = 1;
  DAT_00e7ca = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xf7ff;
  DAT_00e7cb = 1;
  DAT_00e7cc = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xefff;
  DAT_00e7cd = 1;
  DAT_00e7ce = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xdfff;
  DAT_00e7cf = 1;
  DAT_00e7d0 = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xbfff;
  DAT_00e7d1 = 1;
  DAT_00e7d2 = 2;
  DAT_00e4ee = 0;
  DAT_00e4f0 = 0;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0x7fff;
  uVar1 = v_sens_pwr_flags;
  v_sens_pwr_flags = uVar1 & 0xbfff;
  DAT_00e389 = 1;
  sens_vref_diag();
  return;
}


/* ---- disassembly ----
0dadf2  calla cc_UC,0x0db242
0dadf6  bclr 0xfdfe.0xa
0dadf8  movb RL4,#0x1
0dadfa  movb 0xe7c9,RL4
0dadfe  movb RL5,#0x2
0dae00  movb 0xe7ca,RL5
0dae04  bclr 0xfdfe.0xb
0dae06  movb RL3,#0x1
0dae08  movb 0xe7cb,RL3
0dae0c  movb RL2,#0x2
0dae0e  movb 0xe7cc,RL2
0dae12  bclr 0xfdfe.0xc
0dae14  movb RL1,#0x1
0dae16  movb 0xe7cd,RL1
0dae1a  movb RL4,#0x2
0dae1c  movb 0xe7ce,RL4
0dae20  bclr 0xfdfe.0xd
0dae22  movb RL4,#0x1
0dae24  movb 0xe7cf,RL4
0dae28  movb RL4,#0x2
0dae2a  movb 0xe7d0,RL4
0dae2e  bclr 0xfdfe.0xe
0dae30  movb RL4,#0x1
0dae32  movb 0xe7d1,RL4
0dae36  movb RL4,#0x2
0dae38  movb 0xe7d2,RL4
0dae3c  mov 0xe4ee,0xff1c
0dae40  mov 0xe4f0,0xff1c
0dae44  bclr 0xfd86.0xf
0dae46  bclr 0xfd86.0xe
0dae48  movb RL4,#0x1
0dae4a  movb 0xe389,RL4
0dae4e  calls 0x0dae54
0dae52  rets
*/
