// imm_auth_pass_unlock @ 0b5d9c  (156 bytes)

/* Unlock fuel/start (clear 0xFDFE.4, call 0x09A69E), update NVM 0xD7D9/DA, transmit CAN 0x81
   (0xD7FC=0x7F) */

void imm_auth_pass_unlock(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 auStack_2 [2];
  
  nvm_eeprom_write_field(0xd7d9,auStack_2,1);
  nvm_eeprom_write_field(0xd7da,auStack_2,1);
  DAT_00d7fd = DAT_0f196a;
  DAT_00d7f3 = DAT_0f1954;
  bVar1 = DAT_00d7f6;
  DAT_00d7f6 = bVar1 | 0x40;
  uVar2 = v_imm_ctrl_flags;
  if ((uVar2 & 0x2000) != 0) {
    uVar2 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar2 & 0xdfff;
  }
  uVar2 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar2 & 0xfdff;
  imm_dtc_report();
  uVar2 = v_imm_sec_flags;
  if ((uVar2 & 0x20) == 0) {
    sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0x7f);
  }
  v_imm_status_code = 0x7f;
  imm_can_tx_build_81();
  can_tx_send_frame(0x18);
  uVar2 = v_imm_sec_flags;
  if ((uVar2 & 0x40) == 0) {
    sys_kl15_on_run_flags();
    uVar2 = v_imm_sec_flags;
    v_imm_sec_flags = uVar2 & 0xffef;
    DAT_00e7ae = 1;
    DAT_00e7af = 2;
    uVar2 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar2 | 0x10;
    uVar2 = v_imm_sec_flags;
    v_imm_sec_flags = uVar2 | 8;
    DAT_00e7ac = 2;
    DAT_00e7ad = 3;
  }
  return;
}


/* ---- disassembly ----
0b5d9c  sub r0,#0x2
0b5d9e  movb RL4,#0x1
0b5da0  movb [r0],RL4
0b5da2  mov r12,#0xd7d9
0b5da6  mov r13,r0
0b5da8  mov r14,#0x1
0b5daa  calls 0x09aad2
0b5dae  movb [r0],0x191a
0b5db2  mov r12,#0xd7da
0b5db6  mov r13,r0
0b5db8  mov r14,#0x1
0b5dba  calls 0x09aad2
0b5dbe  movb RL4,0x196a
0b5dc2  movb 0xd7fd,RL4
0b5dc6  movb RL5,0x1954
0b5dca  movb 0xd7f3,RL5
0b5dce  movb RL3,#0x40
0b5dd2  orb 0xd7f6,RL3
0b5dd6  jnb 0xfdec.0xd,0x0b5ddc
0b5dda  bclr 0xfdec.0xd
0b5ddc  LAB_0b5ddc: bclr 0xfdec.0x9
0b5dde  calls 0x0b537a
0b5de2  jb 0xfdfe.0x5,0x0b5dfa
0b5de6  mov r12,#0xe7a9
0b5dea  mov r13,#0xe7aa
0b5dee  mov r14,#0xe7ab
0b5df2  mov r15,#0x7f
0b5df6  calls 0x09aab2
0b5dfa  LAB_0b5dfa: movb RL4,#0x7f
0b5dfe  movb 0xd7fc,RL4
0b5e02  calls 0x0b4c40
0b5e06  mov r12,#0x18
0b5e0a  calls 0x0a4ecc
0b5e0e  jb 0xfdfe.0x6,0x0b5e34
0b5e12  calls 0x09a69e
0b5e16  bclr 0xfdfe.0x4
0b5e18  movb RL4,#0x1
0b5e1a  movb 0xe7ae,RL4
0b5e1e  movb RL5,#0x2
0b5e20  movb 0xe7af,RL5
0b5e24  bset 0xfdec.0x4
0b5e26  bset 0xfdfe.0x3
0b5e28  movb RL3,#0x2
0b5e2a  movb 0xe7ac,RL3
0b5e2e  movb RL2,#0x3
0b5e30  movb 0xe7ad,RL2
0b5e34  LAB_0b5e34: add r0,#0x2
0b5e36  rets
*/
