// lib_sub_u16_s16_sat_u16 @ 0a4eda  (28 bytes)

/* u16 a - s16 b -> u16, clamp 0..0xFFFF */

short lib_sub_u16_s16_sat_u16(ushort param_1,ushort param_2)

{
  if ((param_2 & 0x8000) == 0) {
    if (param_1 < param_2) {
      return 0;
    }
    return param_1 - param_2;
  }
  if (param_1 >= param_2) {
    return -1;
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
0a4eda  sub r12,r13
0a4edc  jb r13.0xf,0x0a4ee6
0a4ee0  jmpr cc_C,0x0a4eec
0a4ee2  mov r4,r12
0a4ee4  rets
0a4ee6  LAB_0a4ee6: jmpr cc_NC,0x0a4ef0
0a4ee8  mov r4,r12
0a4eea  rets
0a4eec  LAB_0a4eec: mov r4,#0x0
0a4eee  rets
0a4ef0  LAB_0a4ef0: mov r4,#0xffff
0a4ef4  rets
*/
