// lib_sub_u16_s16_sat_s16 @ 0990c6  (28 bytes)

/* u16 a - s16 b -> s16, clamp high 0x7FFF */

short lib_sub_u16_s16_sat_s16(short param_1,short param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = (byte)((ushort)param_1 >> 8);
  bVar2 = (byte)((ushort)param_2 >> 8);
  if (!(bool)((bVar1 & bVar2) >> 7)) {
    if (!(bool)((bVar1 ^ bVar2) >> 7)) {
      return param_1 - param_2;
    }
    if (-1 < param_1 - param_2) {
      return param_1 - param_2;
    }
  }
  return 0x7fff;
}


/* ---- disassembly ----
0990c6  bcmp r12.0xf,r13.0xf
0990ca  jmpr cc_C,0x0990dc
0990cc  jmpr cc_N,0x0990d4
0990ce  sub r12,r13
0990d0  mov r4,r12
0990d2  rets
0990d4  LAB_0990d4: sub r12,r13
0990d6  jmpr cc_N,0x0990dc
0990d8  mov r4,r12
0990da  rets
0990dc  LAB_0990dc: mov r4,#0x7fff
0990e0  rets
*/
