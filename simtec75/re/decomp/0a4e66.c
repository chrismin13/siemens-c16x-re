// lib_sub_u16_sat_s16 @ 0a4e66  (28 bytes)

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
0a4e66  sub r12,r13
0a4e68  jmpr cc_N,0x0a4e76
0a4e6a  jmpr cc_C,0x0a4e70
0a4e6c  mov r4,r12
0a4e6e  rets
0a4e70  LAB_0a4e70: mov r4,#0x8000
0a4e74  rets
0a4e76  LAB_0a4e76: jmpr cc_NC,0x0a4e7c
0a4e78  mov r4,r12
0a4e7a  rets
0a4e7c  LAB_0a4e7c: mov r4,#0x7fff
0a4e80  rets
*/
