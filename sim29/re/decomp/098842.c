// lib_div_shl8_sat_u8 @ 098842  (30 bytes)

/* round(u16 a * 256 / u16 b) -> u8, clamp 255 */

char lib_div_shl8_sat_u8(ushort param_1,ushort param_2)

{
  bool bVar1;
  uint uVar2;
  byte bVar3;
  
  uVar2 = ((uint)param_1 << 0x10) / (uint)param_2;
  if ((param_2 != 0 && uVar2 < 0x10000) &&
     (bVar1 = 1 < ((ushort)uVar2 & 0x80), bVar3 = (byte)(uVar2 >> 8), !CARRY1(bVar3,bVar1))) {
    return bVar3 + bVar1;
  }
  return -1;
}


/* ---- disassembly ----
098842  mov 0xfe0c,r12
098846  mov 0xfe0e,#0x0
09884a  divlu r13
09884c  jmpr cc_V,0x09885a
09884e  mov r4,0xfe0e
098852  shr r4,#0x8
098854  addcb RL4,#0x0
098856  jmpr cc_C,0x09885a
098858  rets
09885a  LAB_09885a: movb RL4,#0xff
09885e  rets
*/
