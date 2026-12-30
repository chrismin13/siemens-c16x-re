// imm_init_keyon @ 0b5908  (154 bytes)

/* Key-on PATS init (0ddb62): clear 0xFD22.10, run 0b5708 (normal) or 0b6686 (limp-restart
   0xFDFE.5), then 0b54ce */

void imm_init_keyon(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 auStack_2 [2];
  
  if (*(char *)((uint3)(DAT_000212 + 8) +
               (uint3)(DAT_000214 + (ushort)(0xfff7 < DAT_000212)) * 0x10000) == 'j') {
    v_imm_state = 5;
    nvm_eeprom_write_field(0xd7d0,auStack_2,1);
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
    sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
  }
  else {
    uVar2 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar2 & 0xfbff;
    uVar2 = v_imm_sec_flags;
    if ((uVar2 & 0x20) == 0) {
      imm_auth_reset();
      bVar1 = DAT_00d7f6;
      DAT_00d7f6 = bVar1 & 0xfe;
    }
    else {
      imm_limp_keyon_allow();
    }
    bVar1 = DAT_00d7f8;
    DAT_00d7f8 = bVar1 & 0xfe;
    imm_keyon_lockout_upd();
    v_imm_fault_mask = 0;
  }
  return;
}


/* ---- disassembly ----
0b5908  sub r0,#0x2
0b590a  extp 0x0, #0x1
0b590e  mov r4,0x212
0b5912  extp 0x0, #0x1
0b5916  mov r5,0x214
0b591a  add r4,#0x8
0b591e  addc r5,#0x0
0b5920  exts r5, #0x1
0b5922  movb RL3,[r4]
0b5924  cmpb RL3,#0x6a
0b5928  jmpr cc_NE,0x0b5976
0b592a  movb RL4,#0x5
0b592c  movb 0xd7f4,RL4
0b5930  movb RL5,#0x0
0b5932  movb [r0],RL5
0b5934  mov r12,#0xd7d0
0b5938  mov r13,r0
0b593a  mov r14,#0x1
0b593c  calls 0x09aad2
0b5940  calls 0x09a69e
0b5944  bclr 0xfdfe.0x4
0b5946  movb RL4,#0x1
0b5948  movb 0xe7ae,RL4
0b594c  movb RL5,#0x2
0b594e  movb 0xe7af,RL5
0b5952  bset 0xfdec.0x4
0b5954  bset 0xfdfe.0x3
0b5956  movb RL3,#0x2
0b5958  movb 0xe7ac,RL3
0b595c  movb RL2,#0x3
0b595e  movb 0xe7ad,RL2
0b5962  mov r12,#0xe7a9
0b5966  mov r13,#0xe7aa
0b596a  mov r14,#0xe7ab
0b596e  mov r15,#0x1
0b5970  calls 0x09aab2
0b5974  jmpr cc_UC,0x0b599e
0b5976  LAB_0b5976: bclr 0xfd22.0xa
0b5978  jb 0xfdfe.0x5,0x0b598a
0b597c  calls 0x0b5708
0b5980  movb RL4,#0xfe
0b5984  andb 0xd7f6,RL4
0b5988  jmpr cc_UC,0x0b598e
0b598a  LAB_0b598a: calls 0x0b6686
0b598e  LAB_0b598e: movb RL4,#0xfe
0b5992  andb 0xd7f8,RL4
0b5996  calls 0x0b54ce
0b599a  mov 0xd7c8,0xff1c
0b599e  LAB_0b599e: add r0,#0x2
0b59a0  rets
*/
