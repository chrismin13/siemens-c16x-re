// diag_svc_28 @ 0addb6  (62 bytes)

/* $28 disable normal communication (0xFD02.15, stops lost-comm monitor 0xFD36.13) */

void diag_svc_28(void)

{
  if (v_diag_len != 1) {
    v_diag_nrc = 0x12;
    return;
  }
  if ((v_crk_sync_state != '\0') && (v_crk_sync_state != '\x05')) {
    v_diag_nrc = 0x22;
    return;
  }
  v_can_flags = v_can_flags & 0xdfff;
  DAT_00f642 = 0;
  DAT_00fd02 = DAT_00fd02 | 0x8400;
  DAT_00f604 = DAT_00f42e;
  v_diag_nrc = 0;
  return;
}


/* ---- disassembly ----
0addb6  mov r12,0xf428
0addba  cmp r12,#0x1
0addbc  jmpr cc_NE,0x0addea
0addbe  movb RL1,0xf3be
0addc2  jmpr cc_EQ,0x0addc8
0addc4  cmpb RL1,#0x5
0addc6  jmpr cc_NE,0x0adde0
0addc8  LAB_0addc8: bset 0xfd02.0xf
0addca  bclr 0xfd36.0xd
0addcc  mov 0xf642,0xff1c
0addd0  bset 0xfd02.0xa
0addd2  mov r12,0xf42e
0addd6  mov 0xf604,r12
0addda  movb 0xf435,0xff1c
0addde  rets
0adde0  LAB_0adde0: movb RL1,#0x22
0adde4  movb 0xf435,RL1
0adde8  rets
0addea  LAB_0addea: movb RL1,#0x12
0addee  movb 0xf435,RL1
0addf2  rets
*/
