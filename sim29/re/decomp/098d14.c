// lib_mul_s16_shr8_sat @ 098d14  (32 bytes)

/* s16 a * s16 b >> 8 (arithmetic, floor), saturated */

uint lib_mul_s16_shr8_sat(short param_1,short param_2)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  
  sVar2 = (short)((int)param_1 * (int)param_2 >> 0x17);
  if ((sVar2 != 0) && (uVar1 = sVar2 + 1, uVar1 != 0)) {
    return CONCAT22(uVar1 * 2,(uVar1 >> 0xf) + 0x7fff);
  }
  uVar3 = DAT_00fe0f;
  return (uint)CONCAT11((char)((uint)((int)param_1 * (int)param_2) >> 0x10),uVar3);
}


/* ---- disassembly ----
098d14  mul r12,r13
098d16  mov r5,0xfe0c
098d1a  movb RH4,RL5
098d1c  ashr r5,#0x7
098d1e  jmpr cc_EQ,0x098d24
098d20  add r5,#0x1
098d22  jmpr cc_NE,0x098d2a
098d24  LAB_098d24: movb RL4,0xfe0f
098d28  rets
098d2a  LAB_098d2a: mov r4,#0x7fff
098d2e  shl r5,#0x1
098d30  addc r4,#0x0
098d32  rets
*/
