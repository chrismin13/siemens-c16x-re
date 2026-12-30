// imm_postrun_handler @ 0b59a2  (270 bytes)

/* Key-off/post-run PATS handler (0ddc80): evaluate limp-restart 0b66d8, re-arm fuel cut 0xFDFE.4,
   update NVM & lockout 0b5516 */

void imm_postrun_handler(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  undefined1 auStack_2 [2];
  
  if (*(char *)((uint3)(DAT_000212 + 8) +
               (uint3)(DAT_000214 + (ushort)(0xfff7 < DAT_000212)) * 0x10000) == 'j') {
    v_imm_state = 5;
    nvm_eeprom_write_field(0xd7d0,auStack_2,1);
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
    sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
  }
  else {
    imm_limp_postrun_eval();
    sys_kl15_off_run_flags();
    uVar4 = v_imm_sec_flags;
    v_imm_sec_flags = uVar4 | 0x10;
    DAT_00e7ae = 2;
    DAT_00e7af = 3;
    uVar4 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar4 & 0xffef;
    uVar4 = v_imm_sec_flags;
    v_imm_sec_flags = uVar4 | 8;
    DAT_00e7ac = 2;
    DAT_00e7ad = 3;
    sys_triple8_write(0xe7a9,0xe7aa,0xe7ab,1);
    uVar5 = v_imm_ctrl_flags;
    if (((byte)((ushort)uVar5 >> 8) & 8) == 8) {
      sVar1 = DAT_00c2c6;
      DAT_00c2c6 = sVar1 + 1;
      uVar4 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar4 & 0xf7ff;
    }
    uVar5 = v_imm_ctrl_flags;
    if (((byte)((ushort)uVar5 >> 8) & 0x10) == 0x10) {
      sVar1 = DAT_00c2c8;
      DAT_00c2c8 = sVar1 + 1;
      uVar4 = v_imm_ctrl_flags;
      v_imm_ctrl_flags = uVar4 & 0xefff;
    }
    sVar1 = DAT_00c2ca;
    DAT_00c2ca = sVar1 + 1;
    imm_postrun_lockout_upd();
    uVar4 = v_imm_ctrl_flags;
    v_imm_ctrl_flags = uVar4 & 0xfbff;
    bVar3 = DAT_00d7f6;
    DAT_00d7f6 = bVar3 & 0x80;
    bVar3 = DAT_00d7f7;
    DAT_00d7f7 = bVar3 & 2;
    cVar2 = DAT_00d7e6;
    if (cVar2 == '\0') {
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 & 2;
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 | 1;
    }
    else {
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 & 2;
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 | 1;
      bVar3 = DAT_00d7f8;
      DAT_00d7f8 = bVar3 | 0x10;
    }
    uVar4 = v_mon_flags_fd22;
    v_mon_flags_fd22 = uVar4 | 0x400;
  }
  return;
}


/* ---- disassembly ----
0b59a2  sub r0,#0x2
0b59a4  extp 0x0, #0x1
0b59a8  mov r4,0x212
0b59ac  extp 0x0, #0x1
0b59b0  mov r5,0x214
0b59b4  add r4,#0x8
0b59b8  addc r5,#0x0
0b59ba  exts r5, #0x1
0b59bc  movb RL3,[r4]
0b59be  cmpb RL3,#0x6a
0b59c2  jmpr cc_NE,0x0b5a10
0b59c4  movb RL4,#0x5
0b59c6  movb 0xd7f4,RL4
0b59ca  movb RL5,#0x0
0b59cc  movb [r0],RL5
0b59ce  mov r12,#0xd7d0
0b59d2  mov r13,r0
0b59d4  mov r14,#0x1
0b59d6  calls 0x09aad2
0b59da  calls 0x09a69e
0b59de  bclr 0xfdfe.0x4
0b59e0  movb RL4,#0x1
0b59e2  movb 0xe7ae,RL4
0b59e6  movb RL5,#0x2
0b59e8  movb 0xe7af,RL5
0b59ec  bset 0xfdec.0x4
0b59ee  bset 0xfdfe.0x3
0b59f0  movb RL3,#0x2
0b59f2  movb 0xe7ac,RL3
0b59f6  movb RL2,#0x3
0b59f8  movb 0xe7ad,RL2
0b59fc  mov r12,#0xe7a9
0b5a00  mov r13,#0xe7aa
0b5a04  mov r14,#0xe7ab
0b5a08  mov r15,#0x1
0b5a0a  calls 0x09aab2
0b5a0e  jmpr cc_UC,0x0b5aac
0b5a10  LAB_0b5a10: calls 0x0b66d8
0b5a14  calls 0x09a690
0b5a18  bset 0xfdfe.0x4
0b5a1a  movb RL4,#0x2
0b5a1c  movb 0xe7ae,RL4
0b5a20  movb RL5,#0x3
0b5a22  movb 0xe7af,RL5
0b5a26  bclr 0xfdec.0x4
0b5a28  bset 0xfdfe.0x3
0b5a2a  movb RL3,#0x2
0b5a2c  movb 0xe7ac,RL3
0b5a30  movb RL2,#0x3
0b5a32  movb 0xe7ad,RL2
0b5a36  mov r12,#0xe7a9
0b5a3a  mov r13,#0xe7aa
0b5a3e  mov r14,#0xe7ab
0b5a42  mov r15,#0x1
0b5a44  calls 0x09aab2
0b5a48  movb RL4,#0x0
0b5a4a  bmov r4.0x0,0xfdec.0xb
0b5a4e  cmpb RL4,#0x1
0b5a50  jmpr cc_NE,0x0b5a58
0b5a52  sub 0xc2c6,0xff1e
0b5a56  bclr 0xfdec.0xb
0b5a58  LAB_0b5a58: movb RL4,#0x0
0b5a5a  bmov r4.0x0,0xfdec.0xc
0b5a5e  cmpb RL4,#0x1
0b5a60  jmpr cc_NE,0x0b5a68
0b5a62  sub 0xc2c8,0xff1e
0b5a66  bclr 0xfdec.0xc
0b5a68  LAB_0b5a68: sub 0xc2ca,0xff1e
0b5a6c  calls 0x0b5516
0b5a70  bclr 0xfdec.0xa
0b5a72  movb RL4,#0x80
0b5a76  andb 0xd7f6,RL4
0b5a7a  movb RL4,#0x2
0b5a7c  andb 0xd7f7,RL4
0b5a80  movb RL4,0xd7e6
0b5a84  cmpb RL4,#0x0
0b5a86  jmpr cc_ULE,0x0b5a9e
0b5a88  movb RL5,#0x2
0b5a8a  andb 0xd7f8,RL5
0b5a8e  movb RL3,#0x1
0b5a90  orb 0xd7f8,RL3
0b5a94  movb RL2,#0x10
0b5a98  orb 0xd7f8,RL2
0b5a9c  jmpr cc_UC,0x0b5aaa
0b5a9e  LAB_0b5a9e: movb RL4,#0x2
0b5aa0  andb 0xd7f8,RL4
0b5aa4  movb RL4,#0x1
0b5aa6  orb 0xd7f8,RL4
0b5aaa  LAB_0b5aaa: bset 0xfd22.0xa
0b5aac  LAB_0b5aac: add r0,#0x2
0b5aae  rets
*/
