// lib_mul_u32_u16_sat @ 0a4b96  (36 bytes)

/* u32 (R13:R12) * u16 R14 -> u32 R5:R4, clamp 0xFFFFFFFF */

undefined4 lib_mul_u32_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = (ushort)((uint)param_2 * (uint)param_3);
  if ((short)((uint)param_2 * (uint)param_3 >> 0x10) == 0) {
    uVar2 = (ushort)((uint)param_1 * (uint)param_3 >> 0x10);
    if (!CARRY2(uVar1,uVar2)) {
      return CONCAT22(uVar1 + uVar2,(short)((uint)param_1 * (uint)param_3));
    }
  }
  return 0xffffffff;
}


/* ---- disassembly ----
0a4b96  mulu r13,r14
0a4b98  cmp 0xfe0c,#0x0
0a4b9c  jmpr cc_NE,0x0a4bb0
0a4b9e  mov r5,0xfe0e
0a4ba2  mulu r12,r14
0a4ba4  add r5,0xfe0c
0a4ba8  jmpr cc_C,0x0a4bb0
0a4baa  mov r4,0xfe0e
0a4bae  rets
0a4bb0  LAB_0a4bb0: mov r5,#0xffff
0a4bb4  mov r4,#0xffff
0a4bb8  rets
*/
