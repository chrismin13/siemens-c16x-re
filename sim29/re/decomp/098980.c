// lib_div_u32_u16_rnd_u32 @ 098980  (52 bytes)

/* round(u32 (R13:R12) / u16 R14) -> u32 R5:R4, clamp 0xFFFFFFFF */

undefined4 lib_div_u32_u16_rnd_u32(undefined2 param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  
  uVar5 = param_2 / param_3;
  if ((param_3 != 0) &&
     (((uVar2 = CONCAT22(param_2 % param_3,param_1), sVar4 = (short)(uVar2 / param_3),
       uVar3 = (ushort)(uVar2 % (uint)param_3), uVar3 < param_3 - uVar3 ||
       (bVar1 = sVar4 != -1, sVar4 = sVar4 + 1, bVar1)) ||
      (bVar1 = uVar5 != 0xffff, uVar5 = uVar5 + 1, bVar1)))) {
    return CONCAT22(uVar5,sVar4);
  }
  return 0xffffffff;
}


/* ---- disassembly ----
098980  mov 0xfe0e,r13
098984  divu r14
098986  jmpr cc_V,0x0989aa
098988  mov r5,0xfe0e
09898c  mov 0xfe0e,r12
098990  divlu r14
098992  mov r4,0xfe0e
098996  sub r14,0xfe0c
09899a  cmp r14,0xfe0c
09899e  jmpr cc_UGT,0x0989a4
0989a0  add r4,#0x1
0989a2  jmpr cc_C,0x0989a6
0989a4  LAB_0989a4: rets
0989a6  LAB_0989a6: add r5,#0x1
0989a8  jmpr cc_NC,0x0989a4
0989aa  LAB_0989aa: mov r4,#0xffff
0989ae  mov r5,#0xffff
0989b2  rets
*/
