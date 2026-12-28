// lib_s16_to_s8_sat @ 0a4d0e  (22 bytes)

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
0a4d0e  mov r4,r12
0a4d10  ashr r12,#0x7
0a4d12  jmpr cc_EQ,0x0a4d18
0a4d14  add r12,#0x1
0a4d16  jmpr cc_NE,0x0a4d1a
0a4d18  LAB_0a4d18: rets
0a4d1a  LAB_0a4d1a: mov r4,#0x7f
0a4d1e  shl r12,#0x1
0a4d20  addc r4,#0x0
0a4d22  rets
*/
