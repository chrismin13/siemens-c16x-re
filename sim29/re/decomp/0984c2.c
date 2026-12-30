// lib_add_sat_s8 @ 0984c2  (28 bytes)

/* s8 a + s8 b, clamp -128..127 */

ushort lib_add_sat_s8(short param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_1 + param_2;
  if (!(bool)((byte)(uVar1 >> 8) & 1 ^ (byte)((uVar1 & 0x80) >> 7))) {
    return uVar1;
  }
  if ((uVar1 & 0x80) != 0) {
    return 0x7f;
  }
  return 0x80;
}


/* ---- disassembly ----
0984c2  add r12,r13
0984c4  bcmp r12.0x8,r12.0x7
0984c8  jmpr cc_N,0x0984ce
0984ca  mov r4,r12
0984cc  rets
0984ce  LAB_0984ce: jb r12.0x7,0x0984d8
0984d2  movb RL4,#0x80
0984d6  rets
0984d8  LAB_0984d8: movb RL4,#0x7f
0984dc  rets
*/
