// sys_wdm_answer_2 @ 0e7c18  (436 bytes)

/* WDM CPU-instruction & Q/A test function 2 (exact 1.0000 match to S75 09a676) */

short sys_wdm_answer_2(ushort param_1)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  char cVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  byte bVar12;
  byte bVar13;
  ushort uVar14;
  short sVar15;
  
  uVar1 = PSW;
  bVar12 = (byte)param_1;
  uVar11 = PSW;
  uVar14 = (short)((uint)param_1 * (uint)param_1 >> 0x10) + (short)((uint)param_1 * (uint)param_1) +
           (ushort)(byte)-bVar12;
  bVar13 = (byte)(param_1 >> 8);
  uVar6 = PSW;
  if ((uVar6 & 4) == 0) {
    uVar14 = uVar14 + CONCAT11(bVar12,bVar13) % param_1 + CONCAT11(bVar12,bVar13) / param_1;
  }
  uVar7 = PSW;
  uVar8 = PSW;
  __atomic(1);
  uVar9 = PSW;
  DAT_00d4dc = param_1 & 0xefff | ((param_1 & 0x80) >> 7) << 0xc;
  uVar2 = DAT_00d4dc;
  uVar2 = DAT_00d4dc;
  uVar2 = DAT_00d4dc;
  uVar2 = DAT_00d4dc;
  uVar10 = PSW;
  uVar1 = ((((((uVar1 & 0x1f) * 2 + (uVar11 & 0x1f)) * 2 + (uVar6 & 0x1f)) * 2 + (uVar7 & 0x1f)) * 2
           + (uVar8 & 0x1f)) * 2 + (uVar9 & 0x1f)) * 2 + (uVar10 & 0x1f);
  uVar11 = PSW;
  uVar1 = (uVar1 * 2 | uVar1 >> 0xf) + (uVar11 & 0x1f);
  uVar1 = uVar1 * 2 | uVar1 >> 0xf;
  if ((param_1 & 1) == 0) {
    uVar11 = (ushort)bVar13 << 8;
  }
  else {
    uVar11 = param_1 & 0xff;
  }
  sVar15 = (uVar14 & 0xfeff | ((uVar14 & 0x100) >> 8 ^ param_1 >> 0xf) << 8) +
           (param_1 & 0x7fff | param_1 << 0xf) + (param_1 & 0xffc3 | 0x55) + param_1 + 2 +
           (param_1 >> param_1 | param_1 << 0x10 - param_1) + uVar11;
  if ((param_1 & 0x2000) == 0) {
    uVar14 = PSW;
    uVar1 = uVar1 + (uVar14 & 0x1f);
    uVar14 = PSW;
    uVar14 = (uVar1 * 2 | uVar1 >> 0xf) + (uVar14 & 0x1f);
    uVar1 = PSW;
    uVar14 = (uVar14 * 2 | uVar14 >> 0xf) + (uVar1 & 0x1f);
    uVar1 = PSW;
    uVar14 = (uVar14 * 2 | uVar14 >> 0xf) + (uVar1 & 0x19);
    uVar14 = uVar14 * 2 | uVar14 >> 0xf;
    sVar15 = sVar15 + ((param_1 << 8 | param_1 >> 8) - param_1) +
             (ushort)(byte)(bVar12 + bVar13) * 8 + (ushort)(bVar12 | bVar13) + (param_1 >> 8);
  }
  else {
    DAT_00d4dc = param_1;
    sVar3 = DAT_00d4dc;
    uVar14 = PSW;
    uVar1 = uVar1 + (uVar14 & 0x1f);
    DAT_00e500 = param_1;
    cVar4 = DAT_00e500._1_1_;
    uVar14 = PSW;
    uVar14 = (uVar1 * 2 | uVar1 >> 0xf) + (uVar14 & 0x1f);
    DAT_00d4dc = param_1;
    bVar13 = DAT_00d4dc._1_1_;
    uVar1 = PSW;
    uVar14 = (uVar14 * 2 | uVar14 >> 0xf) + (uVar1 & 0x1f);
    DAT_00e500 = param_1;
    bVar5 = DAT_00e500._1_1_;
    uVar1 = PSW;
    uVar14 = (uVar14 * 2 | uVar14 >> 0xf) + (uVar1 & 0x19);
    uVar14 = uVar14 * 2 | uVar14 >> 0xf;
    sVar15 = sVar15 + ((param_1 << 8 | param_1 >> 8) - sVar3) + (ushort)(byte)(bVar12 + cVar4) * 8 +
             (ushort)(bVar12 | bVar13) + (ushort)bVar5;
  }
  return sVar15 + uVar14;
}


/* ---- disassembly ----
0e7c18  mov r4,r12
0e7c1a  mov r13,0xff1c
0e7c1e  mov r14,0xff1c
0e7c22  mov r3,r12
0e7c24  mulu r3,r12
0e7c26  mov r1,0xff10
0e7c2a  and r1,#0x1f
0e7c2e  add r14,r1
0e7c30  rol r14,#0x1
0e7c32  add r13,0xfe0c
0e7c36  add r13,0xfe0e
0e7c3a  mov r1,0xff1c
0e7c3e  mov r3,r12
0e7c40  movb RL1,RL3
0e7c42  negb RL1
0e7c44  mov r3,0xff10
0e7c48  and r3,#0x1f
0e7c4c  add r14,r3
0e7c4e  rol r14,#0x1
0e7c50  add r13,r1
0e7c52  mov r3,r12
0e7c54  movb RL1,RH3
0e7c56  movb RH1,RL3
0e7c58  mov 0xfe0e,r1
0e7c5c  divu r12
0e7c5e  mov r1,0xff10
0e7c62  and r1,#0x1f
0e7c66  add r14,r1
0e7c68  rol r14,#0x1
0e7c6a  jb r1.0x2,0x0e7c76
0e7c6e  add r13,0xfe0c
0e7c72  add r13,0xfe0e
0e7c76  LAB_0e7c76: bxor r13.0x8,r12.0xf
0e7c7a  mov r3,0xff10
0e7c7e  and r3,#0x1f
0e7c82  add r14,r3
0e7c84  rol r14,#0x1
0e7c86  mov r1,r12
0e7c88  bmov r1.0xf,r12.0x0
0e7c8c  mov r3,0xff10
0e7c90  and r3,#0x1f
0e7c94  add r14,r3
0e7c96  rol r14,#0x1
0e7c98  add r13,r1
0e7c9a  mov r1,r12
0e7c9c  atomic #0x1
0e7c9e  bfldl r1,#0x3c,#0x55
0e7ca2  mov r3,0xff10
0e7ca6  and r3,#0x1f
0e7caa  add r14,r3
0e7cac  rol r14,#0x1
0e7cae  add r13,r1
0e7cb0  mov r1,r12
0e7cb2  bmov r1.0xc,r12.0x7
0e7cb6  mov 0xd4dc,r1
0e7cba  mov r1,r12
0e7cbc  cmpi2 r1,0xd4dc
0e7cc0  mov r3,0xff10
0e7cc4  and r3,#0x1f
0e7cc8  add r14,r3
0e7cca  rol r14,#0x1
0e7ccc  add r13,r1
0e7cce  mov r3,r12
0e7cd0  mov r1,r12
0e7cd2  ror r1,r3
0e7cd4  mov r3,0xff10
0e7cd8  and r3,#0x1f
0e7cdc  add r14,r3
0e7cde  rol r14,#0x1
0e7ce0  add r13,r1
0e7ce2  mov r1,0xff1c
0e7ce6  mov r3,r12
0e7ce8  jb r12.0x0,0x0e7cf2
0e7cec  movb RH1,RH3
0e7cee  jmps 0x0e7cf4
0e7cf2  LAB_0e7cf2: movb RL1,RL3
0e7cf4  LAB_0e7cf4: add r13,r1
0e7cf6  jb r12.0xd,0x0e7d56
0e7cfa  mov r1,r12
0e7cfc  rol r1,#0x8
0e7cfe  sub r1,r12
0e7d00  mov r3,0xff10
0e7d04  and r3,#0x1f
0e7d08  add r14,r3
0e7d0a  rol r14,#0x1
0e7d0c  add r13,r1
0e7d0e  mov r1,0xff1c
0e7d12  mov r3,r12
0e7d14  movb RL1,RL3
0e7d16  addb RL1,RH3
0e7d18  mov r3,0xff10
0e7d1c  and r3,#0x1f
0e7d20  add r14,r3
0e7d22  rol r14,#0x1
0e7d24  shl r1,#0x3
0e7d26  add r13,r1
0e7d28  mov r1,0xff1c
0e7d2c  mov r3,r12
0e7d2e  movb RL1,RL3
0e7d30  orb RL1,RH3
0e7d32  mov r3,0xff10
0e7d36  and r3,#0x1f
0e7d3a  add r14,r3
0e7d3c  rol r14,#0x1
0e7d3e  add r13,r1
0e7d40  mov r1,r12
0e7d42  mov r3,r12
0e7d44  movbz r1,RH3
0e7d46  mov r3,0xff10
0e7d4a  and r3,#0x19
0e7d4e  add r14,r3
0e7d50  rol r14,#0x1
0e7d52  add r13,r1
0e7d54  jmpr cc_UC,0x0e7dc6
0e7d56  LAB_0e7d56: mov r1,r12
0e7d58  rol r1,#0x8
0e7d5a  mov 0xd4dc,r12
0e7d5e  sub r1,0xd4dc
0e7d62  mov r3,0xff10
0e7d66  and r3,#0x1f
0e7d6a  add r14,r3
0e7d6c  rol r14,#0x1
0e7d6e  add r13,r1
0e7d70  mov r1,0xff1c
0e7d74  mov r3,r12
0e7d76  movb RL1,RL3
0e7d78  mov 0xe500,r12
0e7d7c  addb RL1,0xe501
0e7d80  mov r3,0xff10
0e7d84  and r3,#0x1f
0e7d88  add r14,r3
0e7d8a  rol r14,#0x1
0e7d8c  shl r1,#0x3
0e7d8e  add r13,r1
0e7d90  mov r1,0xff1c
0e7d94  mov r3,r12
0e7d96  movb RL1,RL3
0e7d98  mov 0xd4dc,r12
0e7d9c  orb RL1,0xd4dd
0e7da0  mov r3,0xff10
0e7da4  and r3,#0x1f
0e7da8  add r14,r3
0e7daa  rol r14,#0x1
0e7dac  add r13,r1
0e7dae  mov r1,r12
0e7db0  mov 0xe500,r12
0e7db4  movbz r1,0xe501
0e7db8  mov r3,0xff10
0e7dbc  and r3,#0x19
0e7dc0  add r14,r3
0e7dc2  rol r14,#0x1
0e7dc4  add r13,r1
0e7dc6  LAB_0e7dc6: mov r4,r13
0e7dc8  add r4,r14
0e7dca  rets
*/
