// imm_1s_lockout_timers @ 0b5616  (160 bytes)

/* 1 s decrement of retry delay 0xD7E6 (0xD7F8.4) and timed-access lockout 0xD7E5 (0xD7F8.0),
   releasing NVM locks on expiry */

void imm_1s_lockout_timers(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 auStack_2 [2];
  
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 0x10) == 0x10) {
    cVar1 = DAT_00d7e6;
    DAT_00d7e6 = cVar1 + -1;
    cVar1 = DAT_00d7e6;
    if (cVar1 == '\0') {
      bVar2 = DAT_00d7f8;
      DAT_00d7f8 = bVar2 & 0xef;
      cVar1 = v_imm_sec_mode_nvm;
      if (cVar1 == '3') {
        nvm_eeprom_write_field(0xd7e1,auStack_2,1);
        uVar3 = v_imm_ctrl_flags;
        if ((uVar3 & 4) != 0) {
          uVar3 = v_imm_ctrl_flags;
          v_imm_ctrl_flags = uVar3 & 0xfffb;
          nvm_lock_dispatch(1);
        }
      }
    }
  }
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 1) == 1) {
    cVar1 = DAT_00d7e5;
    DAT_00d7e5 = cVar1 + -1;
    cVar1 = DAT_00d7e5;
    if (cVar1 == '\0') {
      bVar2 = DAT_00d7f8;
      DAT_00d7f8 = bVar2 & 0xfe;
      uVar3 = v_imm_ctrl_flags;
      if ((uVar3 & 8) != 0) {
        uVar3 = v_imm_ctrl_flags;
        v_imm_ctrl_flags = uVar3 & 0xfff7;
        nvm_lock_dispatch(1);
      }
      imm_access_state_clr();
    }
  }
  bVar2 = DAT_00d7f8;
  if ((bVar2 & 2) == 2) {
    cVar1 = DAT_00d7e8;
    if (cVar1 == '\0') {
      bVar2 = DAT_00d7f8;
      DAT_00d7f8 = bVar2 & 0xfd;
      imm_lockout_force_clr();
    }
    else {
      cVar1 = DAT_00d7e8;
      DAT_00d7e8 = cVar1 + -1;
    }
  }
  return;
}


/* ---- disassembly ----
0b5616  sub r0,#0x2
0b5618  movbz r4,0xd7f8
0b561c  and r4,#0x10
0b5620  cmp r4,#0x10
0b5624  jmpr cc_NE,0x0b5660
0b5626  addb 0xd7e6,0xff1e
0b562a  movb RL4,0xd7e6
0b562e  cmpb RL4,#0x0
0b5630  jmpr cc_UGT,0x0b5660
0b5632  movb RL5,#0xef
0b5636  andb 0xd7f8,RL5
0b563a  movb RL3,0xd7dd
0b563e  cmpb RL3,#0x33
0b5642  jmpr cc_NE,0x0b5660
0b5644  movb RL2,#0x0
0b5646  movb [r0],RL2
0b5648  mov r12,#0xd7e1
0b564c  mov r13,r0
0b564e  mov r14,#0x1
0b5650  calls 0x09aad2
0b5654  jnb 0xfdec.0x2,0x0b5660
0b5658  bclr 0xfdec.0x2
0b565a  mov r12,#0x1
0b565c  calls 0x0e82f0
0b5660  LAB_0b5660: movbz r4,0xd7f8
0b5664  and r4,#0x1
0b5666  cmp r4,#0x1
0b5668  jmpr cc_NE,0x0b568e
0b566a  addb 0xd7e5,0xff1e
0b566e  movb RL4,0xd7e5
0b5672  cmpb RL4,#0x0
0b5674  jmpr cc_UGT,0x0b568e
0b5676  movb RL5,#0xfe
0b567a  andb 0xd7f8,RL5
0b567e  jnb 0xfdec.0x3,0x0b568a
0b5682  bclr 0xfdec.0x3
0b5684  mov r12,#0x1
0b5686  calls 0x0e82f0
0b568a  LAB_0b568a: calls 0x0b558e
0b568e  LAB_0b568e: movbz r4,0xd7f8
0b5692  and r4,#0x2
0b5694  cmp r4,#0x2
0b5696  jmpr cc_NE,0x0b56b2
0b5698  movb RL4,0xd7e8
0b569c  cmpb RL4,#0x0
0b569e  jmpr cc_UGT,0x0b56ae
0b56a0  movb RL5,#0xfd
0b56a4  andb 0xd7f8,RL5
0b56a8  calls 0x0b55e2
0b56ac  jmpr cc_UC,0x0b56b2
0b56ae  LAB_0b56ae: addb 0xd7e8,0xff1e
0b56b2  LAB_0b56b2: add r0,#0x2
0b56b4  rets
*/
