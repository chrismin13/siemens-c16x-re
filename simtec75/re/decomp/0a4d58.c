// lib_mul_s16_u16_shrn_sat @ 0a4d58  (88 bytes)

/* s16 a * u16 b >> n (n=RL14) toward zero, saturated */

undefined4 lib_mul_s16_u16_shrn_sat(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  param_3 = param_3 & 0xff;
  if ((param_1 & 0x8000) != 0) {
    uVar2 = (ushort)((uint)-param_1 * (uint)param_2 >> 0x10);
    uVar3 = uVar2 >> param_3;
    if (((uVar3 == 0) &&
        (uVar1 = (ushort)((uint)-param_1 * (uint)param_2) >> param_3, -1 < (short)uVar1)) &&
       (uVar3 = uVar2 << -param_3, -1 < (short)uVar3)) {
      return CONCAT22(uVar3,-(uVar1 | uVar3));
    }
    return CONCAT22(uVar3,0x8000);
  }
  uVar2 = (ushort)((uint)param_1 * (uint)param_2 >> 0x10);
  uVar3 = uVar2 >> param_3;
  if (((uVar3 == 0) &&
      (uVar1 = (ushort)((uint)param_1 * (uint)param_2) >> param_3, -1 < (short)uVar1)) &&
     (uVar3 = uVar2 << -param_3, -1 < (short)uVar3)) {
    return CONCAT22(uVar3,uVar1 | uVar3);
  }
  return CONCAT22(uVar3,0x7fff);
}


/* ---- disassembly ----
0a4d58  mov r4,r14
0a4d5a  movbz r14,RL4
0a4d5c  jnb r12.0xf,0x0a4d8a
0a4d60  neg r12
0a4d62  mulu r12,r13
0a4d64  mov r5,0xfe0c
0a4d68  shr r5,r14
0a4d6a  jmpr cc_NE,0x0a4d84
0a4d6c  mov r4,0xfe0e
0a4d70  shr r4,r14
0a4d72  jmpr cc_N,0x0a4d84
0a4d74  neg r14
0a4d76  mov r5,0xfe0c
0a4d7a  shl r5,r14
0a4d7c  jmpr cc_N,0x0a4d84
0a4d7e  or r4,r5
0a4d80  neg r4
0a4d82  rets
0a4d84  LAB_0a4d84: mov r4,#0x8000
0a4d88  rets
0a4d8a  LAB_0a4d8a: mulu r12,r13
0a4d8c  mov r5,0xfe0c
0a4d90  shr r5,r14
0a4d92  jmpr cc_NE,0x0a4daa
0a4d94  mov r4,0xfe0e
0a4d98  shr r4,r14
0a4d9a  jmpr cc_N,0x0a4daa
0a4d9c  neg r14
0a4d9e  mov r5,0xfe0c
0a4da2  shl r5,r14
0a4da4  jmpr cc_N,0x0a4daa
0a4da6  or r4,r5
0a4da8  rets
0a4daa  LAB_0a4daa: mov r4,#0x7fff
0a4dae  rets
*/
