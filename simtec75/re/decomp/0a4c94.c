// lib_u16_to_u8_sat @ 0a4c94  (14 bytes)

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
0a4c94  mov r4,r12
0a4c96  cmpb RH4,#0x0
0a4c98  jmpr cc_NE,0x0a4c9c
0a4c9a  rets
0a4c9c  LAB_0a4c9c: movb RL4,#0xff
0a4ca0  rets
*/
