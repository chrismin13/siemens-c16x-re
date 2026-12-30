// lib_add_u8_s8_sat_u8 @ 098516  (22 bytes)

/* u8 a + s8 b -> u8, clamp 0..255 */

ushort lib_add_u8_s8_sat_u8(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 + param_2;
  if ((short)uVar1 < 0) {
    return 0;
  }
  if ((uVar1 & 0x100) != 0) {
    return 0xff;
  }
  return uVar1;
}


/* ---- disassembly ----
098516  add r12,r13
098518  jmpr cc_N,0x098528
09851a  jb r12.0x8,0x098522
09851e  mov r4,r12
098520  rets
098522  LAB_098522: movb RL4,#0xff
098526  rets
098528  LAB_098528: movb RL4,#0x0
09852a  rets
*/
