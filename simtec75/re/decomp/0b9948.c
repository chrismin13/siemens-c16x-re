// diag_ae_imm_6e @ 0b9948  (58 bytes)

/* $AE CPID 0x6E (len 7, engine stopped): AE 6E xx d1 d2 d3 d4 -> imm_diag_write_check, then
   imm_secret_clear = IMMOBILISER RESET with this ECU's Car Pass (no $27 needed) */

void diag_ae_imm_6e(void)

{
  char cVar1;
  
  v_diag_ign_flags = v_diag_ign_flags | 0x20;
  DAT_00c902 = DAT_00c736;
  DAT_00c903 = DAT_00c73a;
  DAT_00c904 = DAT_00c73b;
  DAT_00c905 = DAT_00c73c;
  cVar1 = imm_diag_write_check(0xc902);
  if (cVar1 != '\0') {
    imm_secret_clear();
    v_diag_len = 2;
  }
  return;
}


/* ---- disassembly ----
0b9948  bset 0xfd4a.0x5
0b994a  movb RL1,0xc736
0b994e  movb 0xc902,RL1
0b9952  movb RL2,0xc73a
0b9956  movb 0xc903,RL2
0b995a  movb RL3,0xc73b
0b995e  movb 0xc904,RL3
0b9962  movb RL4,0xc73c
0b9966  movb 0xc905,RL4
0b996a  mov r12,#0xc902
0b996e  calls 0x0b1f80
0b9972  cmpb RL4,#0x0
0b9974  jmpr cc_EQ,0x0b9980
0b9976  calls 0x0b1dfe
0b997a  mov r12,#0x2
0b997c  mov 0xf428,r12
0b9980  LAB_0b9980: rets
*/
