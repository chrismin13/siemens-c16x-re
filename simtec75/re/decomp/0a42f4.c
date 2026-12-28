// lib_add_u16_s16_sat_u16 @ 0a42f4  (20 bytes)

/* u16 a + s16 b -> u16, clamp 0..0xFFFF */

short lib_add_u16_s16_sat_u16(short param_1,ushort param_2)

{
  ushort in_r4;
  
  if ((bool)((byte)(param_2 >> 0xf) ^ (byte)((PSW & 2) >> 1))) {
    return (short)(in_r4 & 0x7fff | (param_2 >> 0xf ^ 1) << 0xf) >> 0xf;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
0a42f4  add r12,r13
0a42f6  bcmp r13.0xf,0xff10.0x1
0a42fa  jmpr cc_N,0x0a4300
0a42fc  mov r4,r12
0a42fe  rets
0a4300  LAB_0a4300: bmovn r4.0xf,r13.0xf
0a4304  ashr r4,#0xf
0a4306  rets
*/
