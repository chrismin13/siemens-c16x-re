// lib_pt1_hl32_u16 @ 09861a  (42 bytes)

/* PT1 with 32-bit unsigned state (R13:R12, hi=u16 value, lo=frac), x=R14, k=R15; x==hi -> lo=0x8000
    */

int lib_pt1_hl32_u16(ushort param_1,ushort param_2,ushort param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = param_3 - param_2;
  if (uVar1 != 0 && param_2 <= param_3) {
    return (uint)param_4 * (uint)uVar1 + CONCAT22(param_2,param_1);
  }
  if (uVar1 == 0) {
    return CONCAT22(param_2,0x8000);
  }
  uVar2 = (ushort)((uint)param_4 * (uint)-uVar1);
  return CONCAT22((param_2 - (short)((uint)param_4 * (uint)-uVar1 >> 0x10)) -
                  (ushort)(param_1 < uVar2),param_1 - uVar2);
}


/* ---- disassembly ----
09861a  mov r4,r12
09861c  mov r5,r13
09861e  sub r14,r13
098620  jmpr cc_ULE,0x09862e
098622  mulu r15,r14
098624  add r4,0xfe0e
098628  addc r5,0xfe0c
09862c  rets
09862e  LAB_09862e: jmpr cc_EQ,0x09863e
098630  neg r14
098632  mulu r15,r14
098634  sub r4,0xfe0e
098638  subc r5,0xfe0c
09863c  rets
09863e  LAB_09863e: mov r4,#0x8000
098642  rets
*/
