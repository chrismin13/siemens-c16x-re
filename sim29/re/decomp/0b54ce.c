// imm_keyon_lockout_upd @ 0b54ce  (72 bytes)

/* Key-on lockout/retry update for 0xD7DD == 'U' or 0xAA (arms/releases 0xFDEC.3 NVM lock) */

void imm_keyon_lockout_upd(void)

{
  char cVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 auStack_2 [2];
  
  cVar1 = v_imm_sec_mode_nvm;
  if (cVar1 == 'U') {
    uVar2 = DAT_00d7df;
    nvm_eeprom_write_field(0xd7df,auStack_2,1);
    imm_retry_lockout_chk();
  }
  else if (cVar1 == -0x56) {
    uVar3 = DAT_00fdaa;
    if ((uVar3 & 0x4000) == 0) {
      imm_lockout_arm();
    }
    else {
      uVar3 = v_imm_ctrl_flags;
      if ((uVar3 & 8) != 0) {
        uVar3 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar3 & 0xfff7;
        nvm_lock_dispatch(1);
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b54ce  sub r0,#0x2
0b54d0  movb RL4,0xd7dd
0b54d4  cmpb RL4,#0x55
0b54d8  jmpr cc_EQ,0x0b54fa
0b54da  cmpb RL4,#0xaa
0b54de  jmpr cc_EQ,0x0b54e2
0b54e0  jmpr cc_UC,0x0b5512
0b54e2  LAB_0b54e2: jb 0xfdaa.0xe,0x0b54ec
0b54e6  calls 0x0b5404
0b54ea  jmpr cc_UC,0x0b5512
0b54ec  LAB_0b54ec: jnb 0xfdec.0x3,0x0b5512
0b54f0  bclr 0xfdec.0x3
0b54f2  mov r12,#0x1
0b54f4  calls 0x0e82f0
0b54f8  jmpr cc_UC,0x0b5512
0b54fa  LAB_0b54fa: movb RL4,0xd7df
0b54fe  subb RL4,#0x1
0b5500  movb [r0],RL4
0b5502  mov r12,#0xd7df
0b5506  mov r13,r0
0b5508  mov r14,#0x1
0b550a  calls 0x09aad2
0b550e  calls 0x0b542a
0b5512  LAB_0b5512: add r0,#0x2
0b5514  rets
*/
