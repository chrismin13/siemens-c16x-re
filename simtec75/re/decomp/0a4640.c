// lib_muldiv_u16_u32_sat @ 0a4640  (142 bytes)

/* WARNING: Removing unreachable block (ram,0x0a46ac) */
/* floor(u16 a * u16 b / u32 c (R15:R14)) -> u16, clamp 0xFFFF; c=0 -> 0xFFFF */

short lib_muldiv_u16_u32_sat(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar2 = (uint)param_1 * (uint)param_2;
  uVar6 = (ushort)(uVar2 >> 0x10);
  if (param_4 == 0) {
    if ((param_3 != 0) && (uVar6 < param_3)) {
      return (short)((uVar2 & 0xffff | (uint)uVar6 << 0x10) / (uint)param_3);
    }
    return -1;
  }
  if ((short)param_4 < 0) {
    uVar7 = 0;
    uVar8 = param_4;
  }
  else {
    sVar5 = 0;
    if (param_4 != 0) {
      sVar5 = LZCOUNT(param_4);
    }
    sVar4 = -sVar5;
    uVar7 = uVar6 >> sVar4;
    uVar6 = (ushort)uVar2 >> sVar4 | uVar6 << sVar5;
    uVar8 = param_3 >> sVar4 | param_4 << sVar5;
  }
  if ((uVar7 == 0) && (uVar6 == 0)) {
    return 0;
  }
  uVar1 = CONCAT22(uVar7,uVar6) / (uint)uVar8;
  sVar5 = (short)uVar1;
  iVar3 = (uVar1 & 0xffff) * (uint)param_3;
  uVar6 = (ushort)((uint)iVar3 >> 0x10);
  if ((CARRY2(sVar5 * param_4,uVar6)) || (uVar2 < CONCAT22(sVar5 * param_4 + uVar6,(short)iVar3))) {
    sVar5 = sVar5 + -1;
  }
  return sVar5;
}


/* ---- disassembly ----
0a4640  mulu r12,r13
0a4642  cmp r15,#0x0
0a4644  jmpr cc_EQ,0x0a46b6
0a4646  mov r12,0xfe0e
0a464a  mov r13,0xfe0c
0a464e  mov r4,r12
0a4650  mov r5,r13
0a4652  cmp r15,#0x0
0a4654  jmpr cc_NN,0x0a465e
0a4656  mov r4,r13
0a4658  mov r5,#0x0
0a465a  mov r10,r15
0a465c  jmpr cc_UC,0x0a4676
0a465e  LAB_0a465e: prior r2,r15
0a4660  mov r11,r15
0a4662  shl r11,r2
0a4664  mov r3,r13
0a4666  shl r3,r2
0a4668  neg r2
0a466a  shr r4,r2
0a466c  shr r5,r2
0a466e  or r4,r3
0a4670  mov r10,r14
0a4672  shr r10,r2
0a4674  or r10,r11
0a4676  LAB_0a4676: mov 0xfe0c,r5
0a467a  jmpr cc_NE,0x0a4684
0a467c  mov 0xfe0e,r4
0a4680  jmpr cc_NE,0x0a4688
0a4682  rets
0a4684  LAB_0a4684: mov 0xfe0e,r4
0a4688  LAB_0a4688: divlu r10
0a468a  mov r4,0xfe0e
0a468e  mov r10,r15
0a4690  mulu r4,r10
0a4692  mov r5,0xfe0e
0a4696  mov r10,r14
0a4698  mulu r4,r10
0a469a  mov r11,0xfe0e
0a469e  add r5,0xfe0c
0a46a2  jmpr cc_C,0x0a46b2
0a46a4  mov r10,r13
0a46a6  cmp r5,r10
0a46a8  jmpr cc_UGT,0x0a46b2
0a46aa  jmpr cc_C,0x0a46b4
0a46ac  mov r10,r12
0a46ae  cmp r11,r10
0a46b0  jmpr cc_ULE,0x0a46b4
0a46b2  LAB_0a46b2: sub r4,#0x1
0a46b4  LAB_0a46b4: rets
0a46b6  LAB_0a46b6: cmp r14,#0x0
0a46b8  jmpr cc_EQ,0x0a46c8
0a46ba  cmp r14,0xfe0c
0a46be  jmpr cc_ULE,0x0a46c8
0a46c0  divlu r14
0a46c2  mov r4,0xfe0e
0a46c6  rets
0a46c8  LAB_0a46c8: mov r4,#0xffff
0a46cc  rets
*/
