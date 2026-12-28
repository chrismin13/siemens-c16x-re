// lib_div_u32_u16_rnd_sat @ 0a4528  (40 bytes)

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
0a4528  cmp r14,r13
0a452a  jmpr cc_ULE,0x0a454a
0a452c  mov 0xfe0e,r12
0a4530  mov 0xfe0c,r13
0a4534  divlu r14
0a4536  mov r4,0xfe0e
0a453a  sub r14,0xfe0c
0a453e  cmp r14,0xfe0c
0a4542  jmpr cc_UGT,0x0a4548
0a4544  add r4,#0x1
0a4546  jmpr cc_C,0x0a454a
0a4548  LAB_0a4548: rets
0a454a  LAB_0a454a: mov r4,#0xffff
0a454e  rets
*/
