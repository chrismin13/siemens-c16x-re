// lib_mul_s16_u16_sat @ 098c28  (56 bytes)

/* s16 a * u16 b -> s16 saturated (no shift) */

short lib_mul_s16_u16_sat(ushort param_1,ushort param_2)

{
  uint uVar1;
  
  if ((param_1 & 0x8000) == 0) {
    uVar1 = (uint)param_1 * (uint)param_2;
    if (((short)(uVar1 >> 0x10) == 0) && ((uVar1 & 0x8000) == 0)) {
      return (short)uVar1;
    }
    return 0x7fff;
  }
  uVar1 = (uint)-param_1 * (uint)param_2;
  if (((short)(uVar1 >> 0x10) == 0) && ((uVar1 & 0x8000) == 0)) {
    return -(short)uVar1;
  }
  return -0x8000;
}


/* ---- disassembly ----
098c28  jb r12.0xf,0x098c44
098c2c  mulu r12,r13
098c2e  cmp 0xfe0c,#0x0
098c32  jmpr cc_NE,0x098c3e
098c34  mov r4,0xfe0e
098c38  jb r4.0xf,0x098c3e
098c3c  rets
098c3e  LAB_098c3e: mov r4,#0x7fff
098c42  rets
098c44  LAB_098c44: neg r12
098c46  mulu r12,r13
098c48  cmp 0xfe0c,#0x0
098c4c  jmpr cc_NE,0x098c5a
098c4e  mov r4,0xfe0e
098c52  jb r4.0xf,0x098c5a
098c56  neg r4
098c58  rets
098c5a  LAB_098c5a: mov r4,#0x8000
098c5e  rets
*/
