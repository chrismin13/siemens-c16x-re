// imm_sec_flags_init @ 0b523e  (76 bytes)

/* Cold-boot init (0ddee4): initialize PATS security bits 0xFDFE.3..6, shadow pairs 0xE7AC..E7B3,
   and triple 0xE7A9..AB */

void imm_sec_flags_init(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 | 8;
  DAT_00e7ac = 2;
  DAT_00e7ad = 3;
  sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xffdf;
  DAT_00e7b0 = 1;
  DAT_00e7b1 = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xffbf;
  DAT_00e7b2 = 1;
  DAT_00e7b3 = 2;
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 | 0x10;
  DAT_00e7ae = 2;
  DAT_00e7af = 3;
  return;
}


/* ---- disassembly ----
0b523e  bset 0xfdfe.0x3
0b5240  movb RL4,#0x2
0b5242  movb 0xe7ac,RL4
0b5246  movb RL5,#0x3
0b5248  movb 0xe7ad,RL5
0b524c  mov r12,#0xe7a9
0b5250  mov r13,#0xe7aa
0b5254  mov r14,#0xe7ab
0b5258  mov r15,#0x1
0b525a  calls 0x09aab2
0b525e  bclr 0xfdfe.0x5
0b5260  movb RL4,#0x1
0b5262  movb 0xe7b0,RL4
0b5266  movb RL5,#0x2
0b5268  movb 0xe7b1,RL5
0b526c  bclr 0xfdfe.0x6
0b526e  movb RL3,#0x1
0b5270  movb 0xe7b2,RL3
0b5274  movb RL2,#0x2
0b5276  movb 0xe7b3,RL2
0b527a  bset 0xfdfe.0x4
0b527c  movb RL1,#0x2
0b527e  movb 0xe7ae,RL1
0b5282  movb RL4,#0x3
0b5284  movb 0xe7af,RL4
0b5288  rets
*/
