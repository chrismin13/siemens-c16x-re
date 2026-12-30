// lam_pi_ctrl_reset @ 0c3108  (110 bytes)

/* Reset lambda PI controller flags (0xFDAE, v_knk_flags_b.7/.8), bank-1 struct fields
   0xCE28..0xCE82, and osc trims 0xC32A/0xC32C if 0xF227F!=0 (boot 0c4b02 / stall 0c4ad8) */

void lam_pi_ctrl_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0xff7f;
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0xfeff;
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0xfbff;
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0x7fff;
  v_lam_bank1_struct = 0;
  DAT_00ce57 = 0;
  DAT_00ce5a = 0;
  DAT_00ce6a = 0;
  DAT_00ce32 = 0;
  DAT_00ce30 = 0;
  DAT_00ce2e = 0;
  DAT_00d006 = 1;
  DAT_00d004 = 1;
  DAT_00ce76 = 1;
  DAT_00ce78 = 1;
  DAT_00ce7d = 0;
  DAT_00ce7c = 0;
  DAT_00ce7f = 0x7f;
  DAT_00ce7e = 0x7f;
  DAT_00ce81 = 0;
  DAT_00ce80 = 0;
  DAT_00ce82 = 0;
  if (DAT_0f227f != '\0') {
    v_lam_osc_trim_rich = 0;
    v_lam_osc_trim_lean = 0;
  }
  uVar1 = v_knk_flags_b;
  v_knk_flags_b = uVar1 & 0xff7f;
  uVar1 = v_knk_flags_b;
  v_knk_flags_b = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0c3108  bclr 0xfdae.0x7
0c310a  bclr 0xfdae.0x8
0c310c  bclr 0xfdae.0xa
0c310e  bclr 0xfdae.0xf
0c3110  mov 0xce28,0xff1c
0c3114  movb 0xce57,0xff1c
0c3118  mov 0xce5a,0xff1c
0c311c  mov 0xce6a,0xff1c
0c3120  mov 0xce32,0xff1c
0c3124  mov 0xce30,0xff1c
0c3128  mov 0xce2e,0xff1c
0c312c  mov r4,#0x1
0c312e  mov 0xd006,r4
0c3132  mov 0xd004,r4
0c3136  mov r5,#0x1
0c3138  mov 0xce76,r5
0c313c  mov 0xce78,r5
0c3140  movb 0xce7d,0xff1c
0c3144  movb 0xce7c,0xff1c
0c3148  movb RL4,#0x7f
0c314c  movb 0xce7f,RL4
0c3150  movb 0xce7e,RL4
0c3154  movb 0xce81,0xff1c
0c3158  movb 0xce80,0xff1c
0c315c  movb 0xce82,0xff1c
0c3160  movb RL5,0x227f
0c3164  cmpb RL5,#0x0
0c3166  jmpr cc_EQ,0x0c3170
0c3168  mov 0xc32c,0xff1c
0c316c  mov 0xc32a,0xff1c
0c3170  LAB_0c3170: bclr 0xfd48.0x7
0c3172  bclr 0xfd48.0x8
0c3174  rets
*/
