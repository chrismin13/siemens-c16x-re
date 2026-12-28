// lib_add_sat_u8 @ 0a42ce  (24 bytes)

/* u8 a + u8 b, clamp 255 */

ushort lib_add_sat_u8(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  uVar1 = (param_1 & 0xff) + (param_2 & 0xff);
  if ((uVar1 & 0x100) != 0) {
    return 0xff;
  }
  return uVar1;
}


/* ---- disassembly ----
0a42ce  mov r4,r12
0a42d0  movbz r12,RL4
0a42d2  mov r4,r13
0a42d4  movbz r13,RL4
0a42d6  add r12,r13
0a42d8  jb r12.0x8,0x0a42e0
0a42dc  mov r4,r12
0a42de  rets
0a42e0  LAB_0a42e0: movb RL4,#0xff
0a42e4  rets
*/
