// sys_wdm_answer_0 @ 0e79a0  (392 bytes)

/* WARNING: Removing unreachable block (ram,0x0e79aa) */
/* WARNING: Removing unreachable block (ram,0x0e7ab0) */
/* WARNING: Removing unreachable block (ram,0x0e7aa6) */
/* WARNING: Removing unreachable block (ram,0x0e7a7c) */
/* WDM CPU-instruction & Q/A test function 0 (returns 32-bit answer in R4:R5; exact 1.0000 match to
   S75 09a3fe) */

undefined4 sys_wdm_answer_0(ushort param_1)

{
  uint uVar1;
  byte bVar3;
  short sVar4;
  char cVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  ushort uVar9;
  short sVar10;
  short sVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  undefined1 uVar16;
  undefined1 uVar17;
  undefined1 uVar18;
  undefined1 uVar19;
  undefined1 uVar20;
  byte bVar21;
  ushort uVar22;
  byte bVar23;
  char cVar24;
  ushort uVar25;
  short sVar26;
  short sVar27;
  ushort uVar2;
  
  uVar22 = 0xd4da;
  do {
    uVar25 = uVar22;
    bVar3 = PSW._0_1_;
    uVar22 = uVar25 + 2;
  } while (*(ushort *)((uint3)(uVar25 & 0x3fff) + 0xf0000) != param_1);
  uVar22 = *(ushort *)((int3)&DAT_00d4da + (uint3)(uVar25 + 0x2b26));
  bVar23 = PSW._0_1_;
  Ram00d4de = uVar22;
  bVar21 = PSW._0_1_;
  DAT_00fdc0 = DAT_0f14de;
  bVar12 = PSW._0_1_;
  DAT_0f14dc = DAT_00fdc0;
  bVar13 = PSW._0_1_;
  bVar14 = PSW._0_1_;
  DAT_00e500 = DAT_0f14dc;
  bVar15 = PSW._0_1_;
  DAT_00e502 = DAT_0f14dc >> 8;
  cVar5 = DAT_00e502._1_1_;
  DAT_00e502._1_1_ = cVar5 + (char)uVar22;
  uVar25 = DAT_00fdc0;
  DAT_00fdc0 = uVar25 | 0x40;
  uVar16 = PSW._0_1_;
  uVar25 = DAT_00fdc0;
  uVar2 = DAT_00fdc0;
  uVar9 = DAT_00fdc0;
  DAT_00fdc0 = uVar9 & 0xefff | ((uVar25 & 0x1000) >> 0xc & uVar2 & 1) << 0xc;
  uVar17 = PSW._0_1_;
  uVar25 = (0x7846 - (CONCAT11(bVar23 ^ bVar12 ^ bVar14,bVar3 ^ bVar21 ^ bVar13 ^ bVar15) & 0x1919))
           - (CONCAT11(uVar17,uVar16) & 0x1f1f);
  uVar2 = DAT_00fdc0;
  if ((uVar2 & 0x100) != 0) {
    uVar25 = uVar25 >> 2 | uVar25 * 0x4000;
  }
  uVar16 = PSW._0_1_;
  uVar17 = PSW._0_1_;
  uVar25 = (uVar25 >> 3 | uVar25 << 0xd) - (CONCAT11(uVar17,uVar16) & 0x1f1f);
  while( true ) {
    while( true ) {
      uVar16 = PSW._0_1_;
      uVar17 = PSW._0_1_;
      uVar25 = uVar25 - (CONCAT11(uVar17,uVar16) & 0x1f1f);
      bVar3 = DAT_00e502._1_1_;
      bVar21 = (byte)uVar22;
      bVar23 = DAT_00e502._1_1_;
      if (bVar21 != bVar23) break;
      uVar22 = (ushort)(byte)(bVar21 - 1);
      uVar25 = uVar25 >> 2 | uVar25 * 0x4000;
    }
    bVar23 = (byte)param_1;
    if ((bVar3 <= bVar21) || (bVar23 == 0xff)) break;
    uVar22 = (ushort)(byte)(bVar21 + 2);
    uVar25 = uVar25 * 8 | uVar25 >> 0xd;
  }
  bVar3 = DAT_00d4df;
  DAT_00d4df = bVar3 & bVar23;
  uVar16 = PSW._0_1_;
  cVar5 = DAT_00d4de;
  cVar24 = (char)(param_1 >> 8);
  DAT_00d4de = cVar5 - cVar24;
  uVar17 = PSW._0_1_;
  uVar22 = CONCAT11(uVar17,uVar16) & 0x1f1f;
  uVar25 = uVar25 - uVar22;
  bVar3 = DAT_00d4dc._0_1_;
  bVar21 = DAT_00e500._0_1_;
  if ((bVar23 & bVar3) == bVar21) {
    uVar16 = PSW._0_1_;
    uVar17 = PSW._0_1_;
    uVar1 = (int)(short)param_1 * (int)(short)param_1;
    uVar2 = (ushort)(uVar1 >> 0x10);
    uVar18 = PSW._0_1_;
    DAT_00d4dc = (short)uVar1;
    sVar8 = DAT_00e502;
    uVar1 = uVar1 & 0xffff | (uint)uVar2 << 0x10;
    sVar27 = (short)((int)uVar1 / (int)sVar8);
    sVar26 = (short)((int)uVar1 % (int)sVar8);
    bVar3 = PSW._0_1_;
    if ((bVar3 & 4) != 0) {
      sVar27 = -1;
      sVar26 = 0;
    }
    sVar7 = DAT_00e500;
    uVar19 = PSW._0_1_;
    uVar9 = DAT_00e502;
    uVar20 = PSW._0_1_;
    uVar22 = CONCAT11(uVar20,uVar19) & 0x1f1f;
    sVar4 = DAT_00d4dc;
    sVar6 = Ram00d4de;
    sVar11 = DAT_00fdc0;
    sVar10 = DAT_00e502;
    DAT_00e502 = sVar10 + ~(sVar8 + sVar7 + (param_1 ^ uVar9) + sVar27 + sVar4 + sVar6 + sVar11) +
                          sVar26 + uVar2;
    sVar27 = DAT_00e502;
    param_1 = (((((uVar25 >> ((DAT_0f14dc >> 8) >> (CONCAT11(cVar24,0x66) & 0xff9c))) -
                 (CONCAT11(uVar17,uVar16) & 0x1f1f)) - uVar25) - (CONCAT11(bVar3,uVar18) & 0x1f1f))
              - uVar22) - sVar27;
  }
  return CONCAT22(uVar22,param_1);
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
