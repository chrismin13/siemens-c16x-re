// lib_div_shl8_sat_u8 @ 0a44e6  (30 bytes)

/* round(u16 a * 256 / u16 b) -> u8, clamp 255 (b=0 -> 255) */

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
0a44e6  mov 0xfe0c,r12
0a44ea  mov 0xfe0e,#0x0
0a44ee  divlu r13
0a44f0  jmpr cc_V,0x0a44fe
0a44f2  mov r4,0xfe0e
0a44f6  shr r4,#0x8
0a44f8  addcb RL4,#0x0
0a44fa  jmpr cc_C,0x0a44fe
0a44fc  rets
0a44fe  LAB_0a44fe: movb RL4,#0xff
0a4502  rets
*/
