// lib_mul_u16_u8_shr7_sat @ 098e08  (26 bytes)

/* u16 a * u8 b >> 7 (via shl #1 then >>8), clamp 0xFFFF (128 = x1.0) */

undefined2 lib_mul_u16_u8_shr7_sat(ushort param_1,short param_2)

{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = (uint)param_1 * (uint)(ushort)(param_2 << 1);
  if ((char)((uint)iVar1 >> 0x18) != '\0') {
    return 0xffff;
  }
  uVar2 = DAT_00fe0f;
  return CONCAT11((char)((uint)iVar1 >> 0x10),uVar2);
}


/* ---- disassembly ----
098e08  shl r13,#0x1
098e0a  mulu r12,r13
098e0c  mov r4,0xfe0c
098e10  movb RH4,RH4
098e12  jmpr cc_NE,0x098e1c
098e14  movb RH4,RL4
098e16  movb RL4,0xfe0f
098e1a  rets
098e1c  LAB_098e1c: mov r4,#0xffff
098e20  rets
*/
