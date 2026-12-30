// imm_response_verify @ 0b5d20  (124 bytes)

/* Compare received 4-byte CAN response 0xF3DA..DD against expected 0xD7ED..EA; pass ->
   0b5d9c/0b5c0e, fail -> 0b5b86 (0xD7FC=0x81) */

void imm_response_verify(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  
  bVar3 = DAT_00d7f6;
  DAT_00d7f6 = bVar3 & 0xfd;
  cVar2 = DAT_00d7ed;
  if ((((DAT_00f3da == cVar2) && (cVar2 = DAT_00d7ec, DAT_00f3db == cVar2)) &&
      (cVar2 = DAT_00d7eb, DAT_00f3dc == cVar2)) && (cVar2 = DAT_00d7ea, DAT_00f3dd == cVar2)) {
    uVar1 = v_imm_sec_flags;
    if ((uVar1 & 0x20) != 0) {
      uVar1 = v_imm_sec_flags;
      v_imm_sec_flags = uVar1 & 0xffdf;
      DAT_00e7b0 = 1;
      DAT_00e7b1 = 2;
      nvm_lock_dispatch(1);
    }
    DAT_00d7ff = 0;
    imm_auth_pass_unlock();
    imm_state_pass_enter();
    return;
  }
  uVar1 = v_imm_fault_mask;
  v_imm_fault_mask = uVar1 | 8;
  uVar1 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar1 | 0x80;
  uVar1 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar1 | 0x800;
  uVar1 = v_imm_sec_flags;
  if ((uVar1 & 0x20) == 0) {
    v_imm_status_code = 0x81;
    imm_state_fail_enter();
    return;
  }
  imm_auth_pass_unlock();
  imm_state_pass_enter();
  return;
}


/* ---- disassembly ----
0b5d20  movb RL4,#0xfd
0b5d24  andb 0xd7f6,RL4
0b5d28  movb RL4,0xf3da
0b5d2c  cmpb RL4,0xd7ed
0b5d30  jmpr cc_NE,0x0b5d76
0b5d32  movb RL5,0xf3db
0b5d36  cmpb RL5,0xd7ec
0b5d3a  jmpr cc_NE,0x0b5d76
0b5d3c  movb RL3,0xf3dc
0b5d40  cmpb RL3,0xd7eb
0b5d44  jmpr cc_NE,0x0b5d76
0b5d46  movb RL2,0xf3dd
0b5d4a  cmpb RL2,0xd7ea
0b5d4e  jmpr cc_NE,0x0b5d76
0b5d50  jnb 0xfdfe.0x5,0x0b5d68
0b5d54  bclr 0xfdfe.0x5
0b5d56  movb RL1,#0x1
0b5d58  movb 0xe7b0,RL1
0b5d5c  movb RL4,#0x2
0b5d5e  movb 0xe7b1,RL4
0b5d62  mov r12,#0x1
0b5d64  calls 0x0e82f0
0b5d68  LAB_0b5d68: movb 0xd7ff,0xff1c
0b5d6c  calls 0x0b5d9c
0b5d70  calls 0x0b5c0e
0b5d74  rets
0b5d76  LAB_0b5d76: mov r4,#0x8
0b5d78  or 0xd7c8,r4
0b5d7c  bset 0xfdec.0x7
0b5d7e  bset 0xfdec.0xb
0b5d80  jb 0xfdfe.0x5,0x0b5d92
0b5d84  movb RL4,#0x81
0b5d88  movb 0xd7fc,RL4
0b5d8c  calls 0x0b5b86
0b5d90  rets
0b5d92  LAB_0b5d92: calls 0x0b5d9c
0b5d96  calls 0x0b5c0e
0b5d9a  rets
*/
