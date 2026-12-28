// FUN_0e79a0 @ 0e79a0  (392 bytes)

/* WARNING: Removing unreachable block (ram,0x0e79aa) */
/* WARNING: Removing unreachable block (ram,0x0e7ab0) */
/* WARNING: Removing unreachable block (ram,0x0e7aa6) */
/* WARNING: Removing unreachable block (ram,0x0e7a7c) */

undefined4 FUN_0e79a0(ushort param_1)

{
  uint uVar1;
  byte bVar3;
  undefined2 uVar4;
  short sVar5;
  char cVar6;
  short sVar7;
  short sVar8;
  short sVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  short sVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  byte bVar17;
  undefined1 uVar18;
  undefined1 uVar19;
  undefined1 uVar20;
  undefined1 uVar21;
  undefined1 uVar22;
  byte bVar23;
  ushort uVar24;
  byte bVar25;
  char cVar26;
  ushort uVar27;
  short sVar28;
  short sVar29;
  ushort uVar2;
  
  uVar24 = (ushort)&DAT_00d4da;
  do {
    uVar27 = uVar24;
    bVar3 = PSW._0_1_;
    uVar24 = uVar27 + 2;
  } while (*(ushort *)(uint3)uVar27 != param_1);
  uVar24 = *(ushort *)(uint3)uVar27;
  bVar25 = PSW._0_1_;
  Ram00d4de = uVar24;
  bVar23 = PSW._0_1_;
  uVar4 = Ram00d4de;
  DAT_00fdc0 = uVar4;
  bVar14 = PSW._0_1_;
  uVar12 = DAT_00fdc0;
  bVar15 = PSW._0_1_;
  DAT_00d4dc = uVar12;
  bVar16 = PSW._0_1_;
  uVar4 = DAT_00d4dc;
  DAT_00e500 = uVar4;
  bVar17 = PSW._0_1_;
  DAT_00e502 = uVar12 >> 8;
  cVar6 = DAT_00e502._1_1_;
  DAT_00e502._1_1_ = cVar6 + (char)uVar24;
  uVar27 = DAT_00fdc0;
  DAT_00fdc0 = uVar27 | 0x40;
  uVar18 = PSW._0_1_;
  uVar27 = DAT_00fdc0;
  uVar2 = DAT_00fdc0;
  uVar10 = DAT_00fdc0;
  DAT_00fdc0 = uVar10 & 0xefff | ((uVar27 & 0x1000) >> 0xc & uVar2 & 1) << 0xc;
  uVar19 = PSW._0_1_;
  uVar27 = (0x7846 - (CONCAT11(bVar25 ^ bVar14 ^ bVar16,bVar3 ^ bVar23 ^ bVar15 ^ bVar17) & 0x1919))
           - (CONCAT11(uVar19,uVar18) & 0x1f1f);
  uVar2 = DAT_00fdc0;
  if ((uVar2 & 0x100) != 0) {
    uVar27 = uVar27 >> 2 | uVar27 * 0x4000;
  }
  uVar18 = PSW._0_1_;
  uVar19 = PSW._0_1_;
  uVar27 = (uVar27 >> 3 | uVar27 << 0xd) - (CONCAT11(uVar19,uVar18) & 0x1f1f);
  while( true ) {
    while( true ) {
      uVar18 = PSW._0_1_;
      uVar19 = PSW._0_1_;
      uVar27 = uVar27 - (CONCAT11(uVar19,uVar18) & 0x1f1f);
      bVar3 = DAT_00e502._1_1_;
      bVar23 = (byte)uVar24;
      bVar25 = DAT_00e502._1_1_;
      if (bVar23 != bVar25) break;
      uVar24 = (ushort)(byte)(bVar23 - 1);
      uVar27 = uVar27 >> 2 | uVar27 * 0x4000;
    }
    bVar25 = (byte)param_1;
    if ((bVar3 <= bVar23) || (bVar25 == 0xff)) break;
    uVar24 = (ushort)(byte)(bVar23 + 2);
    uVar27 = uVar27 * 8 | uVar27 >> 0xd;
  }
  bVar3 = DAT_00d4df;
  DAT_00d4df = bVar3 & bVar25;
  uVar18 = PSW._0_1_;
  cVar6 = DAT_00d4de;
  cVar26 = (char)(param_1 >> 8);
  DAT_00d4de = cVar6 - cVar26;
  uVar19 = PSW._0_1_;
  uVar24 = CONCAT11(uVar19,uVar18) & 0x1f1f;
  uVar27 = uVar27 - uVar24;
  bVar3 = DAT_00d4dc._0_1_;
  bVar23 = DAT_00e500._0_1_;
  if ((bVar25 & bVar3) == bVar23) {
    uVar18 = PSW._0_1_;
    uVar19 = PSW._0_1_;
    uVar1 = (int)(short)param_1 * (int)(short)param_1;
    uVar2 = (ushort)(uVar1 >> 0x10);
    uVar20 = PSW._0_1_;
    DAT_00d4dc = (short)uVar1;
    sVar9 = DAT_00e502;
    uVar1 = uVar1 & 0xffff | (uint)uVar2 << 0x10;
    sVar29 = (short)((int)uVar1 / (int)sVar9);
    sVar28 = (short)((int)uVar1 % (int)sVar9);
    bVar3 = PSW._0_1_;
    if ((bVar3 & 4) != 0) {
      sVar29 = -1;
      sVar28 = 0;
    }
    sVar8 = DAT_00e500;
    uVar21 = PSW._0_1_;
    uVar10 = DAT_00e502;
    uVar22 = PSW._0_1_;
    uVar24 = CONCAT11(uVar22,uVar21) & 0x1f1f;
    sVar5 = DAT_00d4dc;
    sVar7 = Ram00d4de;
    sVar13 = DAT_00fdc0;
    sVar11 = DAT_00e502;
    DAT_00e502 = sVar11 + ~(sVar9 + sVar8 + (param_1 ^ uVar10) + sVar29 + sVar5 + sVar7 + sVar13) +
                          sVar28 + uVar2;
    sVar29 = DAT_00e502;
    param_1 = (((((uVar27 >> ((uVar12 >> 8) >> (CONCAT11(cVar26,0x66) & 0xff9c))) -
                 (CONCAT11(uVar19,uVar18) & 0x1f1f)) - uVar27) - (CONCAT11(bVar3,uVar20) & 0x1f1f))
              - uVar24) - sVar29;
  }
  return CONCAT22(uVar24,param_1);
}


/* ---- disassembly ----
0e79a0  mov r4,r12
0e79a2  mov r5,r12
0e79a4  sub r5,r12
0e79a6  jmpa cc_EQ,0x0e79ae
0e79aa  pop 0xfe10
0e79ac  rets
0e79ae  LAB_0e79ae: mov r14,#0x7846
0e79b2  mov r1,#0xd4da
0e79b6  LAB_0e79b6: mov r3,[r1+]
0e79b8  movb RL5,0xff10
0e79bc  sub r3,r12
0e79be  jmpa cc_NE,0x0e79b6
0e79c2  sub r1,#0xd4dc
0e79c6  mov r3,[r1+#0xd4da]
0e79ca  movb RH5,0xff10
0e79ce  mov r1,#0xd4de
0e79d2  mov r2,#0xe500
0e79d6  mov 0xd4de,r3
0e79da  xorb RL5,0xff10
0e79de  mov 0xfdc0,[r1]
0e79e2  xorb RH5,0xff10
0e79e6  mov r13,0xfdc0
0e79ea  xorb RL5,0xff10
0e79ee  mov [-r1],r13
0e79f0  xorb RH5,0xff10
0e79f4  mov 0xe500,[r1]
0e79f8  xorb RL5,0xff10
0e79fc  and r5,#0x1919
0e7a00  sub r14,r5
0e7a02  shr r13,#0x8
0e7a04  mov 0xe502,r13
0e7a08  addb 0xe503,RL3
0e7a0c  bset 0xfdc0.0x6
0e7a0e  movb RL5,0xff10
0e7a12  band 0xfdc0.0xc,0xfdc0.0x0
0e7a16  movb RH5,0xff10
0e7a1a  and r5,#0x1f1f
0e7a1e  sub r14,r5
0e7a20  jnb 0xfdc0.0x8,0x0e7a26
0e7a24  ror r14,#0x2
0e7a26  LAB_0e7a26: ror r14,#0x3
0e7a28  cmpb RL4,RH3
0e7a2a  movb RL5,0xff10
0e7a2e  cmpb RL3,#0xa5
0e7a32  movb RH5,0xff10
0e7a36  and r5,#0x1f1f
0e7a3a  sub r14,r5
0e7a3c  LAB_0e7a3c: cmpb RL3,[r1+]
0e7a3e  movb RL5,0xff10
0e7a42  cmpb RH3,[r1]
0e7a44  movb RH5,0xff10
0e7a48  sub r1,#0x1
0e7a4a  and r5,#0x1f1f
0e7a4e  sub r14,r5
0e7a50  cmpb RL3,0xe503
0e7a54  jmpa cc_NE,0x0e7a62
0e7a58  subb RL3,#0x1
0e7a5a  subb RH3,#0x1
0e7a5c  ror r14,#0x2
0e7a5e  jmpa cc_UC,0x0e7a3c
0e7a62  LAB_0e7a62: jmpa cc_NC,0x0e7a78
0e7a66  cmpb RL4,#0xff
0e7a6a  jmpa cc_EQ,0x0e7a80
0e7a6e  addb RL3,#0x2
0e7a70  addb RH3,#0x2
0e7a72  rol r14,#0x3
0e7a74  jmpa cc_UC,0x0e7a3c
0e7a78  LAB_0e7a78: jmpa cc_UGT,0x0e7a80
0e7a7c  jmpa cc_UC,0x0e7b26
0e7a80  LAB_0e7a80: mov r3,r12
0e7a82  andb 0xd4df,RL4
0e7a86  movb RL5,0xff10
0e7a8a  subb 0xd4de,RH4
0e7a8e  movb RH5,0xff10
0e7a92  and r5,#0x1f1f
0e7a96  sub r14,r5
0e7a98  andb RL3,[r1]
0e7a9a  subb RL3,0xe500
0e7a9e  jmpa cc_NE,0x0e7b26
0e7aa2  subb RL3,#0x9a
0e7aa6  jmpa cc_NC,0x0e7b26
0e7aaa  andb RL3,#0x9c
0e7aae  cmpb RL3,#0x4
0e7ab0  jmpa cc_NE,0x0e7b26
0e7ab4  shr r13,r3
0e7ab6  movb RL5,0xff10
0e7aba  mov r3,r14
0e7abc  shr r14,r13
0e7abe  movb RH5,0xff10
0e7ac2  and r5,#0x1f1f
0e7ac6  sub r14,r5
0e7ac8  sub r14,r3
0e7aca  mul r4,r12
0e7acc  movb RL5,0xff10
0e7ad0  mov 0xd4dc,0xfe0e
0e7ad4  mov r13,0xfe0c
0e7ad8  mov r3,0xe502
0e7adc  divl r3
0e7ade  movb RH5,0xff10
0e7ae2  jnb r5.0xa,0x0e7aee
0e7ae6  mov 0xfe0e,0xff1e
0e7aea  mov 0xfe0c,0xff1c
0e7aee  LAB_0e7aee: and r5,#0x1f1f
0e7af2  sub r14,r5
0e7af4  add r3,[r2+]
0e7af6  movb RL5,0xff10
0e7afa  xor r12,0xe502
0e7afe  movb RH5,0xff10
0e7b02  and r5,#0x1f1f
0e7b06  sub r14,r5
0e7b08  add r3,r12
0e7b0a  add r3,0xfe0e
0e7b0e  add r3,[r1+]
0e7b10  add r3,[r1]
0e7b12  add r3,0xfdc0
0e7b16  cpl r3
0e7b18  add r3,0xfe0c
0e7b1c  add r3,r13
0e7b1e  add 0xe502,r3
0e7b22  sub r14,[r2]
0e7b24  mov r4,r14
0e7b26  LAB_0e7b26: rets
*/
