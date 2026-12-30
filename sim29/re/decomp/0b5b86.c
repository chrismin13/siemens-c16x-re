// imm_state_fail_enter @ 0b5b86  (92 bytes)

/* Enter PATS state 4 (auth failed): assert fuel cut 0xFDFE.4, report DTC 0b537a, send CAN 0x01
   (0b4c6a) on obj 0x18 */

void imm_state_fail_enter(void)

{
  byte bVar1;
  ushort uVar2;
  
  v_imm_state = 4;
  uVar2 = v_imm_sec_flags;
  if ((uVar2 & 0x40) == 0) {
    sys_kl15_off_run_flags();
    uVar2 = v_imm_sec_flags;
    v_imm_sec_flags = uVar2 | 0x10;
    DAT_00e7ae = 2;
    DAT_00e7af = 3;
    uVar2 = v_imm_sec_flags;
    v_imm_sec_flags = uVar2 & 0xfff7;
    DAT_00e7ac = 1;
    DAT_00e7ad = 2;
  }
  DAT_00d7f3 = DAT_0f1954;
  bVar1 = DAT_00d7f6;
  DAT_00d7f6 = bVar1 | 0x40;
  bVar1 = DAT_00d7f6;
  DAT_00d7f6 = bVar1 & 0xdf;
  DAT_00d7f5 = 2;
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 | 0x400;
  imm_dtc_report();
  imm_can_tx_build_01();
  can_tx_send_frame(0x18);
  return;
}


/* ---- disassembly ----
0b5b86  movb RL4,#0x4
0b5b88  movb 0xd7f4,RL4
0b5b8c  jb 0xfdfe.0x6,0x0b5bb0
0b5b90  calls 0x09a690
0b5b94  bset 0xfdfe.0x4
0b5b96  movb RL4,#0x2
0b5b98  movb 0xe7ae,RL4
0b5b9c  movb RL5,#0x3
0b5b9e  movb 0xe7af,RL5
0b5ba2  bclr 0xfdfe.0x3
0b5ba4  movb RL3,#0x1
0b5ba6  movb 0xe7ac,RL3
0b5baa  movb RL2,#0x2
0b5bac  movb 0xe7ad,RL2
0b5bb0  LAB_0b5bb0: movb RL4,0x1954
0b5bb4  movb 0xd7f3,RL4
0b5bb8  movb RL5,#0x40
0b5bbc  orb 0xd7f6,RL5
0b5bc0  movb RL3,#0xdf
0b5bc4  andb 0xd7f6,RL3
0b5bc8  movb RL2,#0x2
0b5bca  movb 0xd7f5,RL2
0b5bce  bset 0xfdec.0xa
0b5bd0  calls 0x0b537a
0b5bd4  calls 0x0b4c6a
0b5bd8  mov r12,#0x18
0b5bdc  calls 0x0a4ecc
0b5be0  rets
*/
