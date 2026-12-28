// imm_crypto_task @ 09b190  (392 bytes)

/* immobiliser: background task 0x53 that works out the answer the other side must send. Copies the
   stored 16-byte secret, mixes in the 4 challenge bytes bit by bit (state 2, imm_cipher_rounds_a),
   then produces the 4 expected answer bytes 0xCCC5..C8 two bits at a time (state 3,
   imm_cipher_rounds_b); 0xCCAC = 4 when ready */

void imm_crypto_task(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  
  if (v_imm_crypto_state == '\x01') {
    uVar5 = 0;
    do {
      (&v_imm_crypto_out)[uVar5] = 0;
      bVar1 = (short)uVar5 < 3;
      uVar5 = uVar5 + 1;
    } while (bVar1);
    DAT_00cce9 = DAT_00ccad;
    DAT_00cce8 = DAT_00ccae;
    DAT_00cce7 = DAT_00ccaf;
    v_imm_cipher_state = DAT_00ccb0;
    uVar3 = 0xccb1;
    uVar5 = 0xccc9;
    sVar4 = 0;
    do {
      uVar2 = uVar3 & 0x3fff;
      uVar3 = uVar3 + 1;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000);
      uVar5 = uVar5 + 1;
      bVar1 = sVar4 < 0xb;
      sVar4 = sVar4 + 1;
    } while (bVar1);
    uVar3 = 0xccc1;
    sVar4 = 0;
    do {
      uVar2 = uVar3 & 0x3fff;
      uVar3 = uVar3 + 1;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000);
      uVar5 = uVar5 + 1;
      bVar1 = sVar4 < 3;
      sVar4 = sVar4 + 1;
    } while (bVar1);
    uVar3 = 0xccb1;
    sVar4 = 0;
    do {
      uVar2 = uVar3 & 0x3fff;
      uVar3 = uVar3 + 1;
      *(undefined1 *)((uint3)(uVar5 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000);
      uVar5 = uVar5 + 1;
      bVar1 = sVar4 < 0xb;
      sVar4 = sVar4 + 1;
    } while (bVar1);
    DAT_00cce5 = DAT_00ccc1;
    DAT_00ccea = 0;
    DAT_00e003 = 0;
    DAT_00e004 = 0;
    v_imm_crypto_state = '\x02';
    goto LAB_09b2e0;
  }
  if (v_imm_crypto_state == '\x02') {
    if (DAT_00e004 == 0) {
      DAT_00cceb = (&v_imm_challenge)[DAT_00e003];
      DAT_00e004 = 8;
    }
    do {
      uVar5 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar5 << 6;
      v_sys_flags = v_sys_flags & 0xffdf | uVar5 << 5;
      imm_cipher_rounds_a();
      DAT_00e004 = DAT_00e004 - 1;
    } while ((DAT_00e004 & 1) != 0);
    if (DAT_00e004 != 0) goto LAB_09b2e0;
    if (2 < DAT_00e003) {
      DAT_00e003 = 0;
      v_imm_crypto_state = '\x03';
      goto LAB_09b2e0;
    }
  }
  else {
    if (v_imm_crypto_state != '\x03') goto LAB_09b2e0;
    if (DAT_00e004 == 0) {
      DAT_00e006 = DAT_00e003 + 0xccc5;
      DAT_00e004 = 8;
    }
    do {
      imm_cipher_rounds_b();
      *(byte *)((uint3)(DAT_00e006 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(DAT_00e006 & 0x3fff) + 0x70000) << 2 | v_imm_cipher_state >> 6;
      DAT_00e004 = DAT_00e004 - 2;
    } while ((DAT_00e004 & 1) != 0);
    if (DAT_00e004 != 0) goto LAB_09b2e0;
    if (2 < DAT_00e003) {
      DAT_00ccac = 4;
      v_imm_crypto_state = '\0';
      goto LAB_09b2e0;
    }
  }
  DAT_00e003 = DAT_00e003 + 1;
LAB_09b2e0:
  if (v_imm_crypto_state != '\0') {
    (&v_sched_q3)[v_sched_q3_wr] = 0x53;
    v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
    if (v_sched_q3_wr == v_sched_q3_rd) {
      v_sys_flags = v_sys_flags | 0x1000;
      v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
09b190  movb RL1,0xe002
09b194  cmpb RL1,#0x1
09b196  jmpr cc_EQ,0x09b1a8
09b198  cmpb RL1,#0x2
09b19a  jmpa cc_EQ,0x09b228
09b19e  cmpb RL1,#0x3
09b1a0  jmpa cc_EQ,0x09b27e
09b1a4  jmpa cc_UC,0x09b2e0
09b1a8  LAB_09b1a8: mov r13,#0x0
09b1aa  LAB_09b1aa: movb RL1,0xff1c
09b1ae  movb [r13+#0xccc5],RL1
09b1b2  cmpi1 r13,#0x3
09b1b4  jmpr cc_SLT,0x09b1aa
09b1b6  movb RL1,0xccad
09b1ba  movb 0xcce9,RL1
09b1be  movb RL2,0xccae
09b1c2  movb 0xcce8,RL2
09b1c6  movb RL3,0xccaf
09b1ca  movb 0xcce7,RL3
09b1ce  movb RL4,0xccb0
09b1d2  movb 0xcce6,RL4
09b1d6  mov r12,#0xccb1
09b1da  mov r14,#0xccc9
09b1de  mov r13,#0x0
09b1e0  LAB_09b1e0: movb RL1,[r12+]
09b1e2  movb [r14],RL1
09b1e4  add r14,#0x1
09b1e6  cmpi1 r13,#0xb
09b1e8  jmpr cc_SLT,0x09b1e0
09b1ea  mov r12,#0xccc1
09b1ee  mov r13,#0x0
09b1f0  LAB_09b1f0: movb RL1,[r12+]
09b1f2  movb [r14],RL1
09b1f4  add r14,#0x1
09b1f6  cmpi1 r13,#0x3
09b1f8  jmpr cc_SLT,0x09b1f0
09b1fa  mov r12,#0xccb1
09b1fe  mov r13,#0x0
09b200  LAB_09b200: movb RL1,[r12+]
09b202  movb [r14],RL1
09b204  add r14,#0x1
09b206  cmpi1 r13,#0xb
09b208  jmpr cc_SLT,0x09b200
09b20a  movb RL1,0xccc1
09b20e  movb 0xcce5,RL1
09b212  movb 0xccea,0xff1c
09b216  movb 0xe003,0xff1c
09b21a  movb 0xe004,0xff1c
09b21e  movb RL2,#0x2
09b220  movb 0xe002,RL2
09b224  jmpa cc_UC,0x09b2e0
09b228  LAB_09b228: movb RL1,0xe004
09b22c  jmpr cc_NE,0x09b240
09b22e  movbz r12,0xe003
09b232  movb RL2,[r12+#0xccbd]
09b236  movb 0xcceb,RL2
09b23a  movb RL3,#0x8
09b23c  movb 0xe004,RL3
09b240  LAB_09b240: movbz r12,0xe004
09b244  movb RL1,[r12+#0xb44e]
09b248  andb RL1,0xcceb
09b24c  bmovn 0xff10.0x6,0xff10.0x3
09b250  bmov 0xfd96.0x5,0xff10.0x6
09b254  calls 0x0e0a30
09b258  addb 0xe004,0xff1e
09b25c  movb RL1,0xe004
09b260  jb r1.0x0,0x09b240
09b264  cmpb RL1,#0x0
09b266  jmpa cc_NE,0x09b2e0
09b26a  movb RL2,0xe003
09b26e  cmpb RL2,#0x3
09b270  jmpr cc_C,0x09b2d0
09b272  movb 0xe003,0xff1c
09b276  movb RL2,#0x3
09b278  movb 0xe002,RL2
09b27c  jmpr cc_UC,0x09b2e0
09b27e  LAB_09b27e: movb RL1,0xe004
09b282  jmpr cc_NE,0x09b298
09b284  movbz r12,0xe003
09b288  mov r13,#0xccc5
09b28c  add r13,r12
09b28e  mov 0xe006,r13
09b292  movb RL2,#0x8
09b294  movb 0xe004,RL2
09b298  LAB_09b298: calls 0x0e0b2a
09b29c  mov r12,0xe006
09b2a0  movb RL1,[r12]
09b2a2  movbz r13,RL1
09b2a4  shl r13,#0x2
09b2a6  movb RL1,0xcce6
09b2aa  and r1,#0xc0
09b2ae  ror r1,#0x6
09b2b0  or r13,r1
09b2b2  mov r1,r13
09b2b4  movb [r12],RL1
09b2b6  movb RL1,#0x2
09b2b8  subb 0xe004,RL1
09b2bc  movb RL2,0xe004
09b2c0  jb r2.0x0,0x09b298
09b2c4  cmpb RL2,#0x0
09b2c6  jmpr cc_NE,0x09b2e0
09b2c8  movb RL3,0xe003
09b2cc  cmpb RL3,#0x3
09b2ce  jmpr cc_NC,0x09b2d6
09b2d0  LAB_09b2d0: subb 0xe003,0xff1e
09b2d4  jmpr cc_UC,0x09b2e0
09b2d6  LAB_09b2d6: movb RL1,#0x4
09b2d8  movb 0xccac,RL1
09b2dc  movb 0xe002,0xff1c
09b2e0  LAB_09b2e0: movb RL1,0xe002
09b2e4  jmpr cc_EQ,0x09b316
09b2e6  movb RL2,#0x53
09b2ea  movbz r12,0xce12
09b2ee  movb [r12+#0xce93],RL2
09b2f2  movb RL1,0xce12
09b2f6  addb RL1,#0x1
09b2f8  andb RL1,#0x3f
09b2fc  movb 0xce12,RL1
09b300  cmpb RL1,0xce11
09b304  jmpr cc_NE,0x09b316
09b306  bset 0xfd96.0xc
09b308  movb RL3,0xce11
09b30c  addb RL3,#0x1
09b30e  andb RL3,#0x3f
09b312  movb 0xce11,RL3
09b316  LAB_09b316: rets
*/
