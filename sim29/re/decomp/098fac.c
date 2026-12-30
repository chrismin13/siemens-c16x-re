// lib_u16_to_u8_sat @ 098fac  (14 bytes)

/* u16 -> u8, clamp 255 */

undefined2 lib_u16_to_u8_sat(undefined2 param_1)

{
  char cVar1;
  
  cVar1 = (char)((ushort)param_1 >> 8);
  if (cVar1 != '\0') {
    return CONCAT11(cVar1,0xff);
  }
  return param_1;
}


/* ---- disassembly ----
098fac  mov r4,r12
098fae  cmpb RH4,#0x0
098fb0  jmpr cc_NE,0x098fb4
098fb2  rets
098fb4  LAB_098fb4: movb RL4,#0xff
098fb8  rets
*/
