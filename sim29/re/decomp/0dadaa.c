// sens_vref_nvram_clear @ 0dadaa  (72 bytes)

/* NVM clear hook (0ddee4): clears 5 complement-paired fault-latch bytes 0xE7C9..0xE7D2 (1/2 pairs)
   and flags 0xFDFE.10..14 */

void sens_vref_nvram_clear(void)

{
  ushort uVar1;
  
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
  return;
}


/* ---- disassembly ----
0dadaa  bclr 0xfdfe.0xa
0dadac  movb RL4,#0x1
0dadae  movb 0xe7c9,RL4
0dadb2  movb RL5,#0x2
0dadb4  movb 0xe7ca,RL5
0dadb8  bclr 0xfdfe.0xb
0dadba  movb RL3,#0x1
0dadbc  movb 0xe7cb,RL3
0dadc0  movb RL2,#0x2
0dadc2  movb 0xe7cc,RL2
0dadc6  bclr 0xfdfe.0xc
0dadc8  movb RL1,#0x1
0dadca  movb 0xe7cd,RL1
0dadce  movb RL4,#0x2
0dadd0  movb 0xe7ce,RL4
0dadd4  bclr 0xfdfe.0xd
0dadd6  movb RL4,#0x1
0dadd8  movb 0xe7cf,RL4
0daddc  movb RL4,#0x2
0dadde  movb 0xe7d0,RL4
0dade2  bclr 0xfdfe.0xe
0dade4  movb RL4,#0x1
0dade6  movb 0xe7d1,RL4
0dadea  movb RL4,#0x2
0dadec  movb 0xe7d2,RL4
0dadf0  rets
*/
