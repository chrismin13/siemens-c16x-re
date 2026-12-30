// lib_mul_s16_u8_shr7_sat @ 098ab8  (64 bytes)

/* s16 a * u8 b >> 7 toward zero, saturated (128 = x1.0) */

ushort lib_mul_s16_u8_shr7_sat(ushort param_1,ushort param_2)

{
  ushort uVar1;
  
  if ((param_1 & 0x8000) != 0) {
    uVar1 = (short)((uint)-param_1 * (uint)param_2 >> 0x10) << 9;
    if ((uVar1 & 0x8000) != 0) {
      return 0x8000;
    }
    return -((ushort)((uint)-param_1 * (uint)param_2) >> 7 | uVar1);
  }
  uVar1 = (short)((uint)param_2 * (uint)param_1 >> 0x10) << 9;
  if ((uVar1 & 0x8000) != 0) {
    return 0x7fff;
  }
  return (ushort)((uint)param_2 * (uint)param_1) >> 7 | uVar1;
}


/* ---- disassembly ----
098ab8  jnb r12.0xf,0x098adc
098abc  neg r12
098abe  mulu r12,r13
098ac0  mov r5,0xfe0c
098ac4  mov r4,0xfe0e
098ac8  shr r4,#0x7
098aca  shl r5,#0x9
098acc  or r4,r5
098ace  jb r4.0xf,0x098ad6
098ad2  neg r4
098ad4  rets
098ad6  LAB_098ad6: mov r4,#0x8000
098ada  rets
098adc  LAB_098adc: mulu r13,r12
098ade  mov r5,0xfe0c
098ae2  mov r4,0xfe0e
098ae6  shr r4,#0x7
098ae8  shl r5,#0x9
098aea  or r4,r5
098aec  jb r4.0xf,0x098af2
098af0  rets
098af2  LAB_098af2: mov r4,#0x7fff
098af6  rets
*/
