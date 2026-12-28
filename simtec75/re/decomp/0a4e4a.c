// lib_sub_u16_s16_sat_s16 @ 0a4e4a  (28 bytes)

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
0a4e4a  bcmp r12.0xf,r13.0xf
0a4e4e  jmpr cc_C,0x0a4e60
0a4e50  jmpr cc_N,0x0a4e58
0a4e52  sub r12,r13
0a4e54  mov r4,r12
0a4e56  rets
0a4e58  LAB_0a4e58: sub r12,r13
0a4e5a  jmpr cc_N,0x0a4e60
0a4e5c  mov r4,r12
0a4e5e  rets
0a4e60  LAB_0a4e60: mov r4,#0x7fff
0a4e64  rets
*/
