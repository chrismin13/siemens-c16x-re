// lib_lerp_u16 @ 0a438a  (56 bytes)

/* u16 a + (b-a)*f/65536 (f=R14), rounded; at least 1 LSB toward b when (b-a)*f != 0; blend and PT1
   step */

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
0a438a  mov r4,r12
0a438c  sub r13,r12
0a438e  jmpr cc_NC,0x0a43aa
0a4390  neg r13
0a4392  mulu r13,r14
0a4394  jmpr cc_EQ,0x0a439e
0a4396  cmp 0xfe0c,#0x0
0a439a  jmpr cc_NE,0x0a43a0
0a439c  sub r4,#0x1
0a439e  LAB_0a439e: rets
0a43a0  LAB_0a43a0: add 0xfe0e,0xfe0e
0a43a4  subc r4,0xfe0c
0a43a8  rets
0a43aa  LAB_0a43aa: mulu r13,r14
0a43ac  jmpr cc_EQ,0x0a439e
0a43ae  cmp 0xfe0c,#0x0
0a43b2  jmpr cc_NE,0x0a43b8
0a43b4  add r4,#0x1
0a43b6  rets
0a43b8  LAB_0a43b8: add 0xfe0e,0xfe0e
0a43bc  addc r4,0xfe0c
0a43c0  rets
*/
