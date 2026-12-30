// lib_mul_s16_u16_shrn_sat @ 098ece  (84 bytes)

/* s16 a * u16 b >> n (n=RL14) toward zero, saturated */

undefined4 lib_mul_s16_u16_shrn_sat(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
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
098ece  jnb r12.0xf,0x098efc
098ed2  neg r12
098ed4  mulu r12,r13
098ed6  mov r5,0xfe0c
098eda  shr r5,r14
098edc  jmpr cc_NE,0x098ef6
098ede  mov r4,0xfe0e
098ee2  shr r4,r14
098ee4  jmpr cc_N,0x098ef6
098ee6  neg r14
098ee8  mov r5,0xfe0c
098eec  shl r5,r14
098eee  jmpr cc_N,0x098ef6
098ef0  or r4,r5
098ef2  neg r4
098ef4  rets
098ef6  LAB_098ef6: mov r4,#0x8000
098efa  rets
098efc  LAB_098efc: mulu r12,r13
098efe  mov r5,0xfe0c
098f02  shr r5,r14
098f04  jmpr cc_NE,0x098f1c
098f06  mov r4,0xfe0e
098f0a  shr r4,r14
098f0c  jmpr cc_N,0x098f1c
098f0e  neg r14
098f10  mov r5,0xfe0c
098f14  shl r5,r14
098f16  jmpr cc_N,0x098f1c
098f18  or r4,r5
098f1a  rets
098f1c  LAB_098f1c: mov r4,#0x7fff
098f20  rets
*/
