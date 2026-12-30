// lib_sub_u16_sat_s16 @ 098ffa  (28 bytes)

/* u16 a - u16 b -> s16, clamp 0x8000..0x7FFF */

short lib_sub_u16_sat_s16(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = param_1 - param_2;
  if (-1 < sVar1) {
    if (param_1 < param_2) {
      return -0x8000;
    }
    return sVar1;
  }
  if (param_1 >= param_2) {
    return 0x7fff;
  }
  return sVar1;
}


/* ---- disassembly ----
098ffa  sub r12,r13
098ffc  jmpr cc_N,0x09900a
098ffe  jmpr cc_C,0x099004
099000  mov r4,r12
099002  rets
099004  LAB_099004: mov r4,#0x8000
099008  rets
09900a  LAB_09900a: jmpr cc_NC,0x099010
09900c  mov r4,r12
09900e  rets
099010  LAB_099010: mov r4,#0x7fff
099014  rets
*/
