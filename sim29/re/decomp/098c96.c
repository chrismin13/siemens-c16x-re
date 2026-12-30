// lib_mul_u8_u16_shr8_sat @ 098c96  (16 bytes)

/* u8 a * u16 b >> 8 -> u8, clamp 255 */

undefined1 lib_mul_u8_u16_shr8_sat(ushort param_1,ushort param_2)

{
  undefined1 uVar1;
  
  uVar1 = DAT_00fe0f;
  if (0xffff < (uint)param_1 * (uint)param_2) {
    return 0xff;
  }
  return uVar1;
}


/* ---- disassembly ----
098c96  mulu r12,r13
098c98  movb RL4,0xfe0f
098c9c  jmpr cc_V,0x098ca0
098c9e  rets
098ca0  LAB_098ca0: movb RL4,#0xff
098ca4  rets
*/
