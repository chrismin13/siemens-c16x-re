// lib_muldiv_u16_rnd_sat @ 0a461a  (38 bytes)

/* round(u16 a * u16 b / u16 c) -> u16, clamp 0xFFFF */

short lib_muldiv_u16_rnd_sat(ushort param_1,ushort param_2,ushort param_3)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  short sVar4;
  
  uVar3 = (ushort)((uint)param_1 * (uint)param_2 >> 0x10);
  if ((uVar3 < param_3) &&
     ((uVar2 = (uint)param_1 * (uint)param_2 & 0xffff | (uint)uVar3 << 0x10,
      sVar4 = (short)(uVar2 / param_3), uVar3 = (ushort)(uVar2 % (uint)param_3),
      uVar3 < param_3 - uVar3 || (bVar1 = sVar4 != -1, sVar4 = sVar4 + 1, bVar1)))) {
    return sVar4;
  }
  return -1;
}


/* ---- disassembly ----
0a461a  mulu r12,r13
0a461c  mov r5,0xfe0c
0a4620  cmp r14,r5
0a4622  jmpr cc_ULE,0x0a463a
0a4624  divlu r14
0a4626  mov r4,0xfe0e
0a462a  sub r14,0xfe0c
0a462e  cmp r14,0xfe0c
0a4632  jmpr cc_UGT,0x0a4638
0a4634  add r4,#0x1
0a4636  jmpr cc_C,0x0a463a
0a4638  LAB_0a4638: rets
0a463a  LAB_0a463a: mov r4,#0xffff
0a463e  rets
*/
