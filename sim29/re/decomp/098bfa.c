// lib_mul_s16_u16_s32 @ 098bfa  (38 bytes)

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
098bfa  jnb r12.0xf,0x098c14
098bfe  neg r12
098c00  mulu r12,r13
098c02  mov r5,0xfe0c
098c06  mov r4,0xfe0e
098c0a  cpl r4
098c0c  cpl r5
098c0e  add r4,#0x1
098c10  addc r5,#0x0
098c12  rets
098c14  LAB_098c14: mulu r12,r13
098c16  mov r5,0xfe0c
098c1a  mov r4,0xfe0e
098c1e  rets
*/
