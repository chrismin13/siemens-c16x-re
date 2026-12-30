// imm_postrun_lockout_upd @ 0b5516  (48 bytes)

/* Post-run lockout check for 0xD7DD == 0xAA (arms lockout) or 'U' (clears access state) */

void imm_postrun_lockout_upd(void)

{
  char cVar1;
  ushort uVar2;
  
  cVar1 = v_imm_sec_mode_nvm;
  if (cVar1 != -0x56) {
    if (((cVar1 == 'U') && (cVar1 = DAT_00d7dc, cVar1 == '\0')) &&
       (uVar2 = v_imm_ctrl_flags, (char)((uVar2 & 2) >> 1) == '\x01')) {
      imm_access_state_clr();
    }
    return;
  }
  imm_lockout_arm();
  return;
}


/* ---- disassembly ----
0b5516  movb RL4,0xd7dd
0b551a  cmpb RL4,#0xaa
0b551e  jmpr cc_EQ,0x0b5528
0b5520  cmpb RL4,#0x55
0b5524  jmpr cc_EQ,0x0b552e
0b5526  jmpr cc_UC,0x0b5544
0b5528  LAB_0b5528: calls 0x0b5404
0b552c  rets
0b552e  LAB_0b552e: movb RL4,0xd7dc
0b5532  cmpb RL4,#0x0
0b5534  jmpr cc_NE,0x0b5544
0b5536  movb RL5,#0x0
0b5538  bmov r5.0x0,0xfdec.0x1
0b553c  cmpb RL5,#0x1
0b553e  jmpr cc_NE,0x0b5544
0b5540  calls 0x0b558e
0b5544  LAB_0b5544: rets
*/
