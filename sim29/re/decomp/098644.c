// lib_muldiv_u16_u32_sat @ 098644  (142 bytes)

/* WARNING: Removing unreachable block (ram,0x0986b0) */
/* floor(u16 a * u16 b / u32 c (R15:R14)) -> u16, clamp 0xFFFF */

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
098644  mulu r12,r13
098646  cmp r15,#0x0
098648  jmpr cc_EQ,0x0986ba
09864a  mov r12,0xfe0e
09864e  mov r13,0xfe0c
098652  mov r4,r12
098654  mov r5,r13
098656  cmp r15,#0x0
098658  jmpr cc_NN,0x098662
09865a  mov r4,r13
09865c  mov r5,#0x0
09865e  mov r10,r15
098660  jmpr cc_UC,0x09867a
098662  LAB_098662: prior r2,r15
098664  mov r11,r15
098666  shl r11,r2
098668  mov r3,r13
09866a  shl r3,r2
09866c  neg r2
09866e  shr r4,r2
098670  shr r5,r2
098672  or r4,r3
098674  mov r10,r14
098676  shr r10,r2
098678  or r10,r11
09867a  LAB_09867a: mov 0xfe0c,r5
09867e  jmpr cc_NE,0x098688
098680  mov 0xfe0e,r4
098684  jmpr cc_NE,0x09868c
098686  rets
098688  LAB_098688: mov 0xfe0e,r4
09868c  LAB_09868c: divlu r10
09868e  mov r4,0xfe0e
098692  mov r10,r15
098694  mulu r4,r10
098696  mov r5,0xfe0e
09869a  mov r10,r14
09869c  mulu r4,r10
09869e  mov r11,0xfe0e
0986a2  add r5,0xfe0c
0986a6  jmpr cc_C,0x0986b6
0986a8  mov r10,r13
0986aa  cmp r5,r10
0986ac  jmpr cc_UGT,0x0986b6
0986ae  jmpr cc_C,0x0986b8
0986b0  mov r10,r12
0986b2  cmp r11,r10
0986b4  jmpr cc_ULE,0x0986b8
0986b6  LAB_0986b6: sub r4,#0x1
0986b8  LAB_0986b8: rets
0986ba  LAB_0986ba: cmp r14,#0x0
0986bc  jmpr cc_EQ,0x0986cc
0986be  cmp r14,0xfe0c
0986c2  jmpr cc_ULE,0x0986cc
0986c4  divlu r14
0986c6  mov r4,0xfe0e
0986ca  rets
0986cc  LAB_0986cc: mov r4,#0xffff
0986d0  rets
*/
