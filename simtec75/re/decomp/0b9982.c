// diag_ae_imm_6f @ 0b9982  (58 bytes)

/* $AE CPID 0x6F (len 7, engine stopped): code check, then imm_diag_enable_learn (needs boot 0x3D22
   == 0xA8A8) */

void diag_ae_imm_6f(void)

{
  char cVar1;
  
  v_diag_ign_flags = v_diag_ign_flags | 0x20;
  DAT_00c902 = DAT_00c736;
  DAT_00c903 = DAT_00c73a;
  DAT_00c904 = DAT_00c73b;
  DAT_00c905 = DAT_00c73c;
  cVar1 = imm_diag_write_check(0xc902);
  if (cVar1 != '\0') {
    imm_diag_enable_learn();
    v_diag_len = 2;
  }
  return;
}


/* ---- disassembly ----
0b9982  bset 0xfd4a.0x5
0b9984  movb RL1,0xc736
0b9988  movb 0xc902,RL1
0b998c  movb RL2,0xc73a
0b9990  movb 0xc903,RL2
0b9994  movb RL3,0xc73b
0b9998  movb 0xc904,RL3
0b999c  movb RL4,0xc73c
0b99a0  movb 0xc905,RL4
0b99a4  mov r12,#0xc902
0b99a8  calls 0x0b1f80
0b99ac  cmpb RL4,#0x0
0b99ae  jmpr cc_EQ,0x0b99ba
0b99b0  calls 0x0b1e7c
0b99b4  mov r12,#0x2
0b99b6  mov 0xf428,r12
0b99ba  LAB_0b99ba: rets
*/
