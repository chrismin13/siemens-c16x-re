// lib_s16_to_s8_sat @ 098f5c  (22 bytes)

/* s16 -> s8, clamp -128..127 */

short lib_s16_to_s8_sat(short param_1)

{
  ushort uVar1;
  
  if ((param_1 >> 7 != 0) && (uVar1 = (param_1 >> 7) + 1, uVar1 != 0)) {
    return (uVar1 >> 0xf) + 0x7f;
  }
  return param_1;
}


/* ---- disassembly ----
098f5c  mov r4,r12
098f5e  ashr r12,#0x7
098f60  jmpr cc_EQ,0x098f66
098f62  add r12,#0x1
098f64  jmpr cc_NE,0x098f68
098f66  LAB_098f66: rets
098f68  LAB_098f68: mov r4,#0x7f
098f6c  shl r12,#0x1
098f6e  addc r4,#0x0
098f70  rets
*/
