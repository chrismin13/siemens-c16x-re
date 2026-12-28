// lib_add_u8_s8_sat_u8 @ 0a42b0  (30 bytes)

/* u8 a + s8 b -> u8, clamp 0..255 */

ushort lib_add_u8_s8_sat_u8(ushort param_1,char param_2)

{
  ushort uVar1;
  
  uVar1 = (param_1 & 0xff) + (short)param_2;
  if ((short)uVar1 < 0) {
    return 0;
  }
  if ((uVar1 & 0x100) != 0) {
    return 0xff;
  }
  return uVar1;
}


/* ---- disassembly ----
0a42b0  mov r4,r12
0a42b2  movbz r12,RL4
0a42b4  mov r4,r13
0a42b6  movbs r13,RL4
0a42b8  add r12,r13
0a42ba  jmpr cc_N,0x0a42ca
0a42bc  jb r12.0x8,0x0a42c4
0a42c0  mov r4,r12
0a42c2  rets
0a42c4  LAB_0a42c4: movb RL4,#0xff
0a42c8  rets
0a42ca  LAB_0a42ca: movb RL4,#0x0
0a42cc  rets
*/
