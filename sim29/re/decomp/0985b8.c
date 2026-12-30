// lib_pt1_hl32 @ 0985b8  (42 bytes)

/* PT1 with 32-bit state (R13:R12, hi=s16 value, lo=frac), x=R14, k=R15; x==hi -> lo=0x8000 */

int lib_pt1_hl32(ushort param_1,short param_2,short param_3,ushort param_4)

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
0985b8  mov r4,r12
0985ba  mov r5,r13
0985bc  sub r14,r13
0985be  jmpr cc_SLE,0x0985cc
0985c0  mulu r15,r14
0985c2  add r4,0xfe0e
0985c6  addc r5,0xfe0c
0985ca  rets
0985cc  LAB_0985cc: jmpr cc_EQ,0x0985dc
0985ce  neg r14
0985d0  mulu r15,r14
0985d2  sub r4,0xfe0e
0985d6  subc r5,0xfe0c
0985da  rets
0985dc  LAB_0985dc: mov r4,#0x8000
0985e0  rets
*/
