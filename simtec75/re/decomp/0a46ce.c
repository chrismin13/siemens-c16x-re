// lib_div_u32_u16_rnd_u32 @ 0a46ce  (52 bytes)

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
0a46ce  mov 0xfe0e,r13
0a46d2  divu r14
0a46d4  jmpr cc_V,0x0a46f8
0a46d6  mov r5,0xfe0e
0a46da  mov 0xfe0e,r12
0a46de  divlu r14
0a46e0  mov r4,0xfe0e
0a46e4  sub r14,0xfe0c
0a46e8  cmp r14,0xfe0c
0a46ec  jmpr cc_UGT,0x0a46f2
0a46ee  add r4,#0x1
0a46f0  jmpr cc_C,0x0a46f4
0a46f2  LAB_0a46f2: rets
0a46f4  LAB_0a46f4: add r5,#0x1
0a46f6  jmpr cc_NC,0x0a46f2
0a46f8  LAB_0a46f8: mov r4,#0xffff
0a46fc  mov r5,#0xffff
0a4700  rets
*/
