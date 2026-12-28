// lib_mul_u16_shrn_sat_b @ 0a4d2e  (42 bytes)

/* u16 a * u16 b >> n (n=RL14), clamp 0xFFFF; fast path when product < 65536 */

uint lib_mul_u16_shrn_sat_b(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  uint uVar2;
  undefined2 in_r5;
  ushort uVar3;
  
  param_3 = param_3 & 0xff;
  uVar2 = (uint)param_1 * (uint)param_2;
  uVar3 = (ushort)(uVar2 >> 0x10);
  if (uVar2 < 0x10000) {
    return CONCAT22(in_r5,(ushort)uVar2 >> param_3);
  }
  uVar1 = uVar3 >> param_3;
  if (uVar1 != 0) {
    return CONCAT22(uVar1,0xffff);
  }
  return (uint)((ushort)uVar2 >> param_3 | uVar3 << -param_3);
}


/* ---- disassembly ----
0a4d2e  mov r4,r14
0a4d30  movbz r14,RL4
0a4d32  mulu r12,r13
0a4d34  mov r4,0xfe0e
0a4d38  jmpr cc_NV,0x0a4d54
0a4d3a  mov r5,0xfe0c
0a4d3e  mov r3,r5
0a4d40  shr r5,r14
0a4d42  jmpr cc_NE,0x0a4d4e
0a4d44  shr r4,r14
0a4d46  neg r14
0a4d48  shl r3,r14
0a4d4a  or r4,r3
0a4d4c  rets
0a4d4e  LAB_0a4d4e: mov r4,#0xffff
0a4d52  rets
0a4d54  LAB_0a4d54: shr r4,r14
0a4d56  rets
*/
