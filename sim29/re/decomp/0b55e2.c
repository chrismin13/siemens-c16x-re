// imm_lockout_force_clr @ 0b55e2  (44 bytes)

/* Force-clear lockout flags 0xD7F8.0/.5 and NVM lock 0xFDEC.3 whenever 0xD7DD != '3' */

void imm_lockout_force_clr(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = v_imm_sec_mode_nvm;
  if (cVar1 != '3') {
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xfe;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 & 0xdf;
    uVar3 = v_imm_ctrl_flags;
    if ((uVar3 & 8) != 0) {
      uVar3 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar3 & 0xfff7;
      nvm_lock_dispatch(1);
    }
    imm_access_state_clr();
  }
  return;
}


/* ---- disassembly ----
0b55e2  movb RL4,0xd7dd
0b55e6  cmpb RL4,#0x33
0b55ea  jmpr cc_EQ,0x0b560c
0b55ec  movb RL5,#0xfe
0b55f0  andb 0xd7f8,RL5
0b55f4  movb RL3,#0xdf
0b55f8  andb 0xd7f8,RL3
0b55fc  jnb 0xfdec.0x3,0x0b5608
0b5600  bclr 0xfdec.0x3
0b5602  mov r12,#0x1
0b5604  calls 0x0e82f0
0b5608  LAB_0b5608: calls 0x0b558e
0b560c  LAB_0b560c: rets
*/
