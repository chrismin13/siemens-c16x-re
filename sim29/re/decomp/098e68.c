// lib_mul_u16_shrn_sat_b @ 098e68  (38 bytes)

/* u16 a * u16 b >> n (n=RL14), clamp 0xFFFF; fast path when product < 65536 */

uint lib_mul_u16_shrn_sat_b(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  uint uVar2;
  undefined2 in_r5;
  ushort uVar3;
  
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
098e68  mulu r12,r13
098e6a  mov r4,0xfe0e
098e6e  jmpr cc_NV,0x098e8a
098e70  mov r5,0xfe0c
098e74  mov r3,r5
098e76  shr r5,r14
098e78  jmpr cc_NE,0x098e84
098e7a  shr r4,r14
098e7c  neg r14
098e7e  shl r3,r14
098e80  or r4,r3
098e82  rets
098e84  LAB_098e84: mov r4,#0xffff
098e88  rets
098e8a  LAB_098e8a: shr r4,r14
098e8c  rets
*/
