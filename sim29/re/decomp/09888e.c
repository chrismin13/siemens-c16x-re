// lib_div_u32_u16_rnd_sat @ 09888e  (40 bytes)

/* round(u32 (R13:R12) / u16 R14) -> u16, clamp 0xFFFF */

short lib_div_u32_u16_rnd_sat(undefined2 param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  
  if ((param_2 < param_3) &&
     ((sVar3 = (short)(CONCAT22(param_2,param_1) / (uint)param_3),
      uVar2 = (ushort)(CONCAT22(param_2,param_1) % (uint)param_3), uVar2 < param_3 - uVar2 ||
      (bVar1 = sVar3 != -1, sVar3 = sVar3 + 1, bVar1)))) {
    return sVar3;
  }
  return -1;
}


/* ---- disassembly ----
09888e  cmp r14,r13
098890  jmpr cc_ULE,0x0988b0
098892  mov 0xfe0e,r12
098896  mov 0xfe0c,r13
09889a  divlu r14
09889c  mov r4,0xfe0e
0988a0  sub r14,0xfe0c
0988a4  cmp r14,0xfe0c
0988a8  jmpr cc_UGT,0x0988ae
0988aa  add r4,#0x1
0988ac  jmpr cc_C,0x0988b0
0988ae  LAB_0988ae: rets
0988b0  LAB_0988b0: mov r4,#0xffff
0988b4  rets
*/
