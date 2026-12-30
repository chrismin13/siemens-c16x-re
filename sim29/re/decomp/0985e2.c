// lib_lerp_s16 @ 0985e2  (56 bytes)

/* s16 a + round((b-a)*f/65536), at least 1 LSB toward b when (b-a)*f != 0; PT1 step */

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
0985e2  mov r4,r12
0985e4  sub r13,r12
0985e6  jmpr cc_SGE,0x098602
0985e8  neg r13
0985ea  mulu r13,r14
0985ec  jmpr cc_EQ,0x0985f6
0985ee  cmp 0xfe0c,#0x0
0985f2  jmpr cc_NE,0x0985f8
0985f4  sub r4,#0x1
0985f6  LAB_0985f6: rets
0985f8  LAB_0985f8: add 0xfe0e,0xfe0e
0985fc  subc r4,0xfe0c
098600  rets
098602  LAB_098602: mulu r13,r14
098604  jmpr cc_EQ,0x0985f6
098606  cmp 0xfe0c,#0x0
09860a  jmpr cc_NE,0x098610
09860c  add r4,#0x1
09860e  rets
098610  LAB_098610: add 0xfe0e,0xfe0e
098614  addc r4,0xfe0c
098618  rets
*/
