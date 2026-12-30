// lib_mul_u16_shrn_sat @ 098cda  (34 bytes)

/* u16 a * u16 b >> n (n=R14 word), clamp 0xFFFF */

undefined4 lib_mul_u16_shrn_sat(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (ushort)((uint)param_1 * (uint)param_2 >> 0x10);
  uVar2 = uVar1 >> param_3;
  if (uVar2 != 0) {
    return CONCAT22(uVar2,0xffff);
  }
  uVar1 = uVar1 << -param_3;
  return CONCAT22(uVar1,(ushort)((uint)param_1 * (uint)param_2) >> param_3 | uVar1);
}


/* ---- disassembly ----
098cda  mulu r12,r13
098cdc  mov r5,0xfe0c
098ce0  shr r5,r14
098ce2  jmpr cc_NE,0x098cf6
098ce4  mov r5,0xfe0c
098ce8  mov r4,0xfe0e
098cec  shr r4,r14
098cee  neg r14
098cf0  shl r5,r14
098cf2  or r4,r5
098cf4  rets
098cf6  LAB_098cf6: mov r4,#0xffff
098cfa  rets
*/
