// imm_auth_fail_zero @ 0b4680  (36 bytes)

/* PATS auth fail on 0x00 status: set 0xE7A9=0, set fault bit 0xD7C8.0 & 0xFDEC.11, 0xD7FC=0, enter
   fail state 0b5b86 */

void imm_auth_fail_zero(void)

{
  ushort uVar1;
  
  sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,0);
  uVar1 = v_imm_fault_mask;
  v_imm_fault_mask = uVar1 | 1;
  uVar1 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar1 | 0x800;
  v_imm_status_code = 0;
  imm_state_fail_enter();
  return;
}


/* ---- disassembly ----
0b4680  mov r12,#0xe7a9
0b4684  mov r13,#0xe7aa
0b4688  mov r14,#0xe7ab
0b468c  mov r15,#0x0
0b468e  calls 0x09aab2
0b4692  mov r4,#0x1
0b4694  or 0xd7c8,r4
0b4698  bset 0xfdec.0xb
0b469a  movb 0xd7fc,0xff1c
0b469e  calls 0x0b5b86
0b46a2  rets
*/
