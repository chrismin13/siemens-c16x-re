// lib_lerp_s16 @ 0a4352  (56 bytes)

/* s16 a + (b-a)*f/65536 (f=R14 u16), rounded; moves at least 1 LSB toward b when (b-a)*f != 0; PT1
   step y=lerp(y,x,k) */

short lib_lerp_s16(short param_1,short param_2,ushort param_3)

{
  int iVar1;
  short sVar2;
  
  if (param_2 < param_1) {
    iVar1 = (uint)(ushort)-(param_2 - param_1) * (uint)param_3;
    sVar2 = (short)((uint)iVar1 >> 0x10);
    if (iVar1 != 0) {
      if (sVar2 != 0) {
        return (param_1 - sVar2) - (ushort)CARRY2((ushort)iVar1,(ushort)iVar1);
      }
      param_1 = param_1 + -1;
    }
  }
  else {
    iVar1 = (uint)(ushort)(param_2 - param_1) * (uint)param_3;
    sVar2 = (short)((uint)iVar1 >> 0x10);
    if (iVar1 != 0) {
      if (sVar2 == 0) {
        return param_1 + 1;
      }
      return param_1 + sVar2 + (ushort)CARRY2((ushort)iVar1,(ushort)iVar1);
    }
  }
  return param_1;
}


/* ---- disassembly ----
0a4352  mov r4,r12
0a4354  sub r13,r12
0a4356  jmpr cc_SGE,0x0a4372
0a4358  neg r13
0a435a  mulu r13,r14
0a435c  jmpr cc_EQ,0x0a4366
0a435e  cmp 0xfe0c,#0x0
0a4362  jmpr cc_NE,0x0a4368
0a4364  sub r4,#0x1
0a4366  LAB_0a4366: rets
0a4368  LAB_0a4368: add 0xfe0e,0xfe0e
0a436c  subc r4,0xfe0c
0a4370  rets
0a4372  LAB_0a4372: mulu r13,r14
0a4374  jmpr cc_EQ,0x0a4366
0a4376  cmp 0xfe0c,#0x0
0a437a  jmpr cc_NE,0x0a4380
0a437c  add r4,#0x1
0a437e  rets
0a4380  LAB_0a4380: add 0xfe0e,0xfe0e
0a4384  addc r4,0xfe0c
0a4388  rets
*/
