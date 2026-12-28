// sys_wdm_answer_0 @ 09a3fe  (392 bytes)

/* WARNING: Removing unreachable block (ram,0x09a408) */
/* WARNING: Removing unreachable block (ram,0x09a50e) */
/* WARNING: Removing unreachable block (ram,0x09a504) */
/* WARNING: Removing unreachable block (ram,0x09a4da) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Processor self-test for question type 0: arithmetic, shifts, multiply, divide and flags on the
   seed of the question group. The result is the reply to the monitoring chip, so a faulty processor
   replies wrongly */

undefined4 sys_wdm_answer_0(ushort param_1)

{
  uint uVar1;
  ushort uVar2;
  byte bVar3;
  byte bVar4;
  ushort uVar5;
  byte bVar6;
  char cVar7;
  ushort uVar8;
  ushort uVar9;
  short sVar10;
  short sVar11;
  
  uVar8 = 0xe7c8;
  do {
    uVar9 = uVar8;
    uVar8 = uVar9 + 2;
  } while (*(ushort *)((uint3)(uVar9 & 0x3fff) + 0x70000) != param_1);
  uVar8 = *(ushort *)((int3)&v_wdm_seed + (uint3)(uVar9 + 0x1838));
  DAT_0727ca = (ushort)PTR_DAT_0727cc;
  DAT_00fc22 = (ushort)PTR_DAT_0727cc;
  uVar2 = DAT_00fc22;
  bVar3 = (byte)uVar8;
  DAT_00fc24 = CONCAT11(bVar3,(char)((ushort)PTR_DAT_0727cc >> 8));
  DAT_00fdf0 = (ushort)PTR_DAT_0727cc & 0xefff | 0x40 |
               ((ushort)PTR_DAT_0727cc & 1 & ((ushort)PTR_DAT_0727cc & 0x1000) >> 0xc) << 0xc;
  uVar9 = (((byte)PSW & 0x19) * -0x100 + 0x7846) - (CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f);
  if (((ushort)PTR_DAT_0727cc & 0x100) != 0) {
    uVar9 = uVar9 >> 2 | uVar9 * 0x4000;
  }
  uVar9 = (uVar9 >> 3 | uVar9 << 0xd) - (CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f);
  uVar5 = uVar8;
  while( true ) {
    while( true ) {
      uVar9 = uVar9 - (CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f);
      bVar4 = (byte)uVar5;
      if (bVar4 != bVar3) break;
      uVar5 = (ushort)(byte)(bVar4 - 1);
      uVar9 = uVar9 >> 2 | uVar9 * 0x4000;
    }
    bVar6 = (byte)param_1;
    if ((bVar3 <= bVar4) || (bVar6 == 0xff)) break;
    uVar5 = (ushort)(byte)(bVar4 + 2);
    uVar9 = uVar9 * 8 | uVar9 >> 0xd;
  }
  DAT_00e7cd = (byte)(uVar8 >> 8);
  cVar7 = (char)(param_1 >> 8);
  _DAT_00e7cc = CONCAT11(DAT_00e7cd & bVar6,bVar3 - cVar7);
  uVar8 = CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f;
  uVar9 = uVar9 - uVar8;
  DAT_00fc22._0_1_ = (byte)(ushort)PTR_DAT_0727cc;
  if ((bVar6 & (byte)DAT_00e7ca) == (byte)DAT_00fc22) {
    uVar1 = (int)(short)param_1 * (int)(short)param_1;
    DAT_00e7ca = (short)uVar1;
    uVar5 = (ushort)(uVar1 >> 0x10);
    uVar1 = uVar1 & 0xffff | (uint)uVar5 << 0x10;
    sVar11 = (short)((int)uVar1 / (int)(short)DAT_00fc24);
    sVar10 = (short)((int)uVar1 % (int)(short)DAT_00fc24);
    if (((byte)PSW & 4) != 0) {
      sVar11 = -1;
      sVar10 = 0;
    }
    uVar8 = CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f;
    DAT_00fc24 = DAT_00fc24 +
                 ~(DAT_00fc24 + (ushort)PTR_DAT_0727cc + (param_1 ^ DAT_00fc24) + sVar11 +
                   DAT_00e7ca + _DAT_00e7cc + DAT_00fdf0) + sVar10 + uVar5;
    param_1 = (((((uVar9 >> (((ushort)PTR_DAT_0727cc >> 8) >> (CONCAT11(cVar7,0x66) & 0xff9c))) -
                 (CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f)) - uVar9) -
               (CONCAT11((byte)PSW,(byte)PSW) & 0x1f1f)) - uVar8) - DAT_00fc24;
  }
  DAT_00fc22 = uVar2;
  return CONCAT22(uVar8,param_1);
}


/* ---- disassembly ----
09a3fe  mov r4,r12
09a400  mov r5,r12
09a402  sub r5,r12
09a404  jmpa cc_EQ,0x09a40c
09a408  pop 0xfe10
09a40a  rets
09a40c  LAB_09a40c: mov r14,#0x7846
09a410  mov r1,#0xe7c8
09a414  LAB_09a414: mov r3,[r1+]
09a416  movb RL5,0xff10
09a41a  sub r3,r12
09a41c  jmpa cc_NE,0x09a414
09a420  sub r1,#0xe7ca
09a424  mov r3,[r1+#0xe7c8]
09a428  movb RH5,0xff10
09a42c  mov r1,#0xe7cc
09a430  mov r2,#0xfc22
09a434  mov 0xe7cc,r3
09a438  xorb RL5,0xff10
09a43c  mov 0xfdf0,[r1]
09a440  xorb RH5,0xff10
09a444  mov r13,0xfdf0
09a448  xorb RL5,0xff10
09a44c  mov [-r1],r13
09a44e  xorb RH5,0xff10
09a452  mov 0xfc22,[r1]
09a456  xorb RL5,0xff10
09a45a  and r5,#0x1919
09a45e  sub r14,r5
09a460  shr r13,#0x8
09a462  mov 0xfc24,r13
09a466  addb 0xfc25,RL3
09a46a  bset 0xfdf0.0x6
09a46c  movb RL5,0xff10
09a470  band 0xfdf0.0xc,0xfdf0.0x0
09a474  movb RH5,0xff10
09a478  and r5,#0x1f1f
09a47c  sub r14,r5
09a47e  jnb 0xfdf0.0x8,0x09a484
09a482  ror r14,#0x2
09a484  LAB_09a484: ror r14,#0x3
09a486  cmpb RL4,RH3
09a488  movb RL5,0xff10
09a48c  cmpb RL3,#0xa5
09a490  movb RH5,0xff10
09a494  and r5,#0x1f1f
09a498  sub r14,r5
09a49a  LAB_09a49a: cmpb RL3,[r1+]
09a49c  movb RL5,0xff10
09a4a0  cmpb RH3,[r1]
09a4a2  movb RH5,0xff10
09a4a6  sub r1,#0x1
09a4a8  and r5,#0x1f1f
09a4ac  sub r14,r5
09a4ae  cmpb RL3,0xfc25
09a4b2  jmpa cc_NE,0x09a4c0
09a4b6  subb RL3,#0x1
09a4b8  subb RH3,#0x1
09a4ba  ror r14,#0x2
09a4bc  jmpa cc_UC,0x09a49a
09a4c0  LAB_09a4c0: jmpa cc_NC,0x09a4d6
09a4c4  cmpb RL4,#0xff
09a4c8  jmpa cc_EQ,0x09a4de
09a4cc  addb RL3,#0x2
09a4ce  addb RH3,#0x2
09a4d0  rol r14,#0x3
09a4d2  jmpa cc_UC,0x09a49a
09a4d6  LAB_09a4d6: jmpa cc_UGT,0x09a4de
09a4da  jmpa cc_UC,0x09a584
09a4de  LAB_09a4de: mov r3,r12
09a4e0  andb 0xe7cd,RL4
09a4e4  movb RL5,0xff10
09a4e8  subb 0xe7cc,RH4
09a4ec  movb RH5,0xff10
09a4f0  and r5,#0x1f1f
09a4f4  sub r14,r5
09a4f6  andb RL3,[r1]
09a4f8  subb RL3,0xfc22
09a4fc  jmpa cc_NE,0x09a584
09a500  subb RL3,#0x9a
09a504  jmpa cc_NC,0x09a584
09a508  andb RL3,#0x9c
09a50c  cmpb RL3,#0x4
09a50e  jmpa cc_NE,0x09a584
09a512  shr r13,r3
09a514  movb RL5,0xff10
09a518  mov r3,r14
09a51a  shr r14,r13
09a51c  movb RH5,0xff10
09a520  and r5,#0x1f1f
09a524  sub r14,r5
09a526  sub r14,r3
09a528  mul r4,r12
09a52a  movb RL5,0xff10
09a52e  mov 0xe7ca,0xfe0e
09a532  mov r13,0xfe0c
09a536  mov r3,0xfc24
09a53a  divl r3
09a53c  movb RH5,0xff10
09a540  jnb r5.0xa,0x09a54c
09a544  mov 0xfe0e,0xff1e
09a548  mov 0xfe0c,0xff1c
09a54c  LAB_09a54c: and r5,#0x1f1f
09a550  sub r14,r5
09a552  add r3,[r2+]
09a554  movb RL5,0xff10
09a558  xor r12,0xfc24
09a55c  movb RH5,0xff10
09a560  and r5,#0x1f1f
09a564  sub r14,r5
09a566  add r3,r12
09a568  add r3,0xfe0e
09a56c  add r3,[r1+]
09a56e  add r3,[r1]
09a570  add r3,0xfdf0
09a574  cpl r3
09a576  add r3,0xfe0c
09a57a  add r3,r13
09a57c  add 0xfc24,r3
09a580  sub r14,[r2]
09a582  mov r4,r14
09a584  LAB_09a584: rets
*/
