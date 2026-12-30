// imm_state_challenge_send @ 0b5c48  (216 bytes)

/* Enter PATS state 2: generate 32-bit challenge (0b5ec8), compute expected response (0b601c),
   transmit CAN 0x07 (0b4bfa) */

void imm_state_challenge_send(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined4 uVar7;
  undefined1 auStack_6 [2];
  
  cVar1 = DAT_00d7da;
  if (cVar1 == '\0') {
    uVar4 = v_imm_sec_flags;
    if (((uVar4 & 0x40) == 0) && (uVar4 = v_imm_sec_flags, (uVar4 & 0x20) == 0)) {
      sys_kl15_off_run_flags();
      uVar4 = v_imm_sec_flags;
      v_imm_sec_flags = uVar4 | 0x10;
      DAT_00e7ae = 2;
      DAT_00e7af = 3;
      uVar4 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar4 & 0xffef;
      uVar4 = v_imm_sec_flags;
      v_imm_sec_flags = uVar4 & 0xfff7;
      DAT_00e7ac = 1;
      DAT_00e7ad = 2;
    }
  }
  else {
    uVar4 = v_imm_sec_flags;
    v_imm_sec_flags = uVar4 & 0xffbf;
    DAT_00e7b2 = 1;
    DAT_00e7b3 = 2;
    sys_kl15_on_run_flags();
    uVar4 = v_imm_sec_flags;
    v_imm_sec_flags = uVar4 & 0xffef;
    DAT_00e7ae = 1;
    DAT_00e7af = 2;
    uVar4 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar4 | 0x10;
    uVar4 = v_imm_sec_flags;
    v_imm_sec_flags = uVar4 | 8;
    DAT_00e7ac = 2;
    DAT_00e7ad = 3;
    uVar2 = DAT_00d7da;
    nvm_eeprom_write_field(0xd7da,auStack_6,1);
  }
  uVar7 = imm_rand32();
  uVar6 = (undefined2)((uint)uVar7 >> 0x10);
  uVar5 = (undefined2)uVar7;
  DAT_00d7cc = uVar5;
  DAT_00d7ce = uVar6;
  imm_challenge_cipher(uVar5,uVar6);
  imm_can_tx_build_07(uVar5,uVar6);
  can_tx_send_frame(0x18);
  DAT_00d7f5 = 2;
  uVar4 = v_imm_ctrl_flags;
  v_imm_ctrl_flags = uVar4 | 0x400;
  DAT_00d7f0 = DAT_0f1951;
  DAT_00d7f1 = DAT_0f1952;
  bVar3 = DAT_00d7f6;
  DAT_00d7f6 = bVar3 | 8;
  bVar3 = DAT_00d7f6;
  DAT_00d7f6 = bVar3 | 1;
  bVar3 = DAT_00d7f6;
  DAT_00d7f6 = bVar3 | 2;
  return;
}


/* ---- disassembly ----
0b5c48  mov [-r0],r9
0b5c4a  mov [-r0],r8
0b5c4c  sub r0,#0x2
0b5c4e  movb RL4,0xd7da
0b5c52  cmpb RL4,#0x0
0b5c54  jmpr cc_ULE,0x0b5c9c
0b5c56  bclr 0xfdfe.0x6
0b5c58  movb RL5,#0x1
0b5c5a  movb 0xe7b2,RL5
0b5c5e  movb RL3,#0x2
0b5c60  movb 0xe7b3,RL3
0b5c64  calls 0x09a69e
0b5c68  bclr 0xfdfe.0x4
0b5c6a  movb RL4,#0x1
0b5c6c  movb 0xe7ae,RL4
0b5c70  movb RL5,#0x2
0b5c72  movb 0xe7af,RL5
0b5c76  bset 0xfdec.0x4
0b5c78  bset 0xfdfe.0x3
0b5c7a  movb RL3,#0x2
0b5c7c  movb 0xe7ac,RL3
0b5c80  movb RL2,#0x3
0b5c82  movb 0xe7ad,RL2
0b5c86  movb RL1,0xd7da
0b5c8a  subb RL1,#0x1
0b5c8c  movb [r0],RL1
0b5c8e  mov r12,#0xd7da
0b5c92  mov r13,r0
0b5c94  mov r14,#0x1
0b5c96  calls 0x09aad2
0b5c9a  jmpr cc_UC,0x0b5cc6
0b5c9c  LAB_0b5c9c: jb 0xfdfe.0x6,0x0b5cc6
0b5ca0  jb 0xfdfe.0x5,0x0b5cc6
0b5ca4  calls 0x09a690
0b5ca8  bset 0xfdfe.0x4
0b5caa  movb RL4,#0x2
0b5cac  movb 0xe7ae,RL4
0b5cb0  movb RL5,#0x3
0b5cb2  movb 0xe7af,RL5
0b5cb6  bclr 0xfdec.0x4
0b5cb8  bclr 0xfdfe.0x3
0b5cba  movb RL3,#0x1
0b5cbc  movb 0xe7ac,RL3
0b5cc0  movb RL2,#0x2
0b5cc2  movb 0xe7ad,RL2
0b5cc6  LAB_0b5cc6: calls 0x0b5ec8
0b5cca  mov r8,r4
0b5ccc  mov r9,r5
0b5cce  mov 0xd7cc,r8
0b5cd2  mov 0xd7ce,r9
0b5cd6  mov r12,r8
0b5cd8  mov r13,r9
0b5cda  calls 0x0b601c
0b5cde  mov r12,r8
0b5ce0  mov r13,r9
0b5ce2  calls 0x0b4bfa
0b5ce6  mov r12,#0x18
0b5cea  calls 0x0a4ecc
0b5cee  movb RL4,#0x2
0b5cf0  movb 0xd7f5,RL4
0b5cf4  bset 0xfdec.0xa
0b5cf6  movb RL5,0x1951
0b5cfa  movb 0xd7f0,RL5
0b5cfe  movb RL3,0x1952
0b5d02  movb 0xd7f1,RL3
0b5d06  movb RL2,#0x8
0b5d08  orb 0xd7f6,RL2
0b5d0c  movb RL1,#0x1
0b5d0e  orb 0xd7f6,RL1
0b5d12  movb RL4,#0x2
0b5d14  orb 0xd7f6,RL4
0b5d18  add r0,#0x2
0b5d1a  mov r8,[r0+]
0b5d1c  mov r9,[r0+]
0b5d1e  rets
*/
