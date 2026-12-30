// lib_sub_u8_sat_s8 @ 0990aa  (28 bytes)

/* u8 a - u8 b -> s8, clamp -128..127 */

ushort lib_sub_u8_sat_s8(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 - param_2;
  if (!(bool)((byte)(uVar1 >> 8) & 1 ^ (byte)((uVar1 & 0x80) >> 7))) {
    return uVar1;
  }
  if ((uVar1 & 0x100) != 0) {
    return 0x80;
  }
  return 0x7f;
}


/* ---- disassembly ----
0990aa  sub r12,r13
0990ac  bcmp r12.0x8,r12.0x7
0990b0  jmpr cc_N,0x0990b6
0990b2  mov r4,r12
0990b4  rets
0990b6  LAB_0990b6: jb r12.0x8,0x0990c0
0990ba  movb RL4,#0x7f
0990be  rets
0990c0  LAB_0990c0: movb RL4,#0x80
0990c4  rets
*/
