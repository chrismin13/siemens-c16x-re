// lib_mul_s16_u16_sat @ 0a49da  (56 bytes)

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
0a49da  jb r12.0xf,0x0a49f6
0a49de  mulu r12,r13
0a49e0  cmp 0xfe0c,#0x0
0a49e4  jmpr cc_NE,0x0a49f0
0a49e6  mov r4,0xfe0e
0a49ea  jb r4.0xf,0x0a49f0
0a49ee  rets
0a49f0  LAB_0a49f0: mov r4,#0x7fff
0a49f4  rets
0a49f6  LAB_0a49f6: neg r12
0a49f8  mulu r12,r13
0a49fa  cmp 0xfe0c,#0x0
0a49fe  jmpr cc_NE,0x0a4a0c
0a4a00  mov r4,0xfe0e
0a4a04  jb r4.0xf,0x0a4a0c
0a4a08  neg r4
0a4a0a  rets
0a4a0c  LAB_0a4a0c: mov r4,#0x8000
0a4a10  rets
*/
