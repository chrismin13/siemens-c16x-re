// lib_muldiv_u16_rnd_sat @ 098794  (38 bytes)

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
098794  mulu r12,r13
098796  mov r5,0xfe0c
09879a  cmp r14,r5
09879c  jmpr cc_ULE,0x0987b4
09879e  divlu r14
0987a0  mov r4,0xfe0e
0987a4  sub r14,0xfe0c
0987a8  cmp r14,0xfe0c
0987ac  jmpr cc_UGT,0x0987b2
0987ae  add r4,#0x1
0987b0  jmpr cc_C,0x0987b4
0987b2  LAB_0987b2: rets
0987b4  LAB_0987b4: mov r4,#0xffff
0987b8  rets
*/
