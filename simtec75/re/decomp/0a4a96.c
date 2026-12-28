// lib_mul_s16_u16_s32 @ 0a4a96  (38 bytes)

/* s16 a * u16 b -> s32 R5:R4 */

int lib_mul_s16_u16_s32(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if ((param_1 & 0x8000) == 0) {
    return (uint)param_1 * (uint)param_2;
  }
  uVar1 = ~(ushort)((uint)-param_1 * (uint)param_2);
  return CONCAT22(~(ushort)((uint)-param_1 * (uint)param_2 >> 0x10) + (ushort)(0xfffe < uVar1),
                  uVar1 + 1);
}


/* ---- disassembly ----
0a4a96  jnb r12.0xf,0x0a4ab0
0a4a9a  neg r12
0a4a9c  mulu r12,r13
0a4a9e  mov r5,0xfe0c
0a4aa2  mov r4,0xfe0e
0a4aa6  cpl r4
0a4aa8  cpl r5
0a4aaa  add r4,#0x1
0a4aac  addc r5,#0x0
0a4aae  rets
0a4ab0  LAB_0a4ab0: mulu r12,r13
0a4ab2  mov r5,0xfe0c
0a4ab6  mov r4,0xfe0e
0a4aba  rets
*/
