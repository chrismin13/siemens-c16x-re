// lib_lerp_u16 @ 098580  (56 bytes)

/* u16 a + round((b-a)*f/65536), at least 1 LSB toward b when (b-a)*f != 0; blend and PT1 step */

ushort lib_lerp_u16(ushort param_1,ushort param_2,ushort param_3)

{
  int iVar1;
  short sVar2;
  
  if (param_2 < param_1) {
    iVar1 = (uint)-(param_2 - param_1) * (uint)param_3;
    sVar2 = (short)((uint)iVar1 >> 0x10);
    if (iVar1 != 0) {
      if (sVar2 != 0) {
        return (param_1 - sVar2) - (ushort)CARRY2((ushort)iVar1,(ushort)iVar1);
      }
      param_1 = param_1 - 1;
    }
  }
  else {
    iVar1 = (uint)(param_2 - param_1) * (uint)param_3;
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
098580  mov r4,r12
098582  sub r13,r12
098584  jmpr cc_NC,0x0985a0
098586  neg r13
098588  mulu r13,r14
09858a  jmpr cc_EQ,0x098594
09858c  cmp 0xfe0c,#0x0
098590  jmpr cc_NE,0x098596
098592  sub r4,#0x1
098594  LAB_098594: rets
098596  LAB_098596: add 0xfe0e,0xfe0e
09859a  subc r4,0xfe0c
09859e  rets
0985a0  LAB_0985a0: mulu r13,r14
0985a2  jmpr cc_EQ,0x098594
0985a4  cmp 0xfe0c,#0x0
0985a8  jmpr cc_NE,0x0985ae
0985aa  add r4,#0x1
0985ac  rets
0985ae  LAB_0985ae: add 0xfe0e,0xfe0e
0985b2  addc r4,0xfe0c
0985b6  rets
*/
