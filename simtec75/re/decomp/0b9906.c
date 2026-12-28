// diag_ae_imm_60 @ 0b9906  (54 bytes)

/* $AE CPID 0x60 (len 7, engine stopped): AE 60 xx d1 d2 d3 d4 -> imm_diag_write_check only (code
   check) */

void diag_ae_imm_60(void)

{
  char cVar1;
  
  v_diag_ign_flags = v_diag_ign_flags | 0x20;
  DAT_00c902 = DAT_00c736;
  DAT_00c903 = DAT_00c73a;
  DAT_00c904 = DAT_00c73b;
  DAT_00c905 = DAT_00c73c;
  cVar1 = imm_diag_write_check(0xc902);
  if (cVar1 != '\0') {
    v_diag_len = 2;
  }
  return;
}


/* ---- disassembly ----
0b9906  bset 0xfd4a.0x5
0b9908  movb RL1,0xc736
0b990c  movb 0xc902,RL1
0b9910  movb RL2,0xc73a
0b9914  movb 0xc903,RL2
0b9918  movb RL3,0xc73b
0b991c  movb 0xc904,RL3
0b9920  movb RL4,0xc73c
0b9924  movb 0xc905,RL4
0b9928  mov r12,#0xc902
0b992c  calls 0x0b1f80
0b9930  cmpb RL4,#0x0
0b9932  jmpr cc_EQ,0x0b993a
0b9934  mov r12,#0x2
0b9936  mov 0xf428,r12
0b993a  LAB_0b993a: rets
*/
