// diag_ae_imm_7f @ 0b99bc  (58 bytes)

/* $AE CPID 0x7F (len 7, engine stopped): code check, then imm_diag_clear_immo_dtcs (needs boot
   0x3D22 == 0xA8A8) */

void diag_ae_imm_7f(void)

{
  char cVar1;
  
  v_diag_ign_flags = v_diag_ign_flags | 0x20;
  DAT_00c902 = DAT_00c736;
  DAT_00c903 = DAT_00c73a;
  DAT_00c904 = DAT_00c73b;
  DAT_00c905 = DAT_00c73c;
  cVar1 = imm_diag_write_check(0xc902);
  if (cVar1 != '\0') {
    imm_diag_clear_immo_dtcs();
    v_diag_len = 2;
  }
  return;
}


/* ---- disassembly ----
0b99bc  bset 0xfd4a.0x5
0b99be  movb RL1,0xc736
0b99c2  movb 0xc902,RL1
0b99c6  movb RL2,0xc73a
0b99ca  movb 0xc903,RL2
0b99ce  movb RL3,0xc73b
0b99d2  movb 0xc904,RL3
0b99d6  movb RL4,0xc73c
0b99da  movb 0xc905,RL4
0b99de  mov r12,#0xc902
0b99e2  calls 0x0b1f80
0b99e6  cmpb RL4,#0x0
0b99e8  jmpr cc_EQ,0x0b99f4
0b99ea  calls 0x0b1e20
0b99ee  mov r12,#0x2
0b99f0  mov 0xf428,r12
0b99f4  LAB_0b99f4: rets
*/
