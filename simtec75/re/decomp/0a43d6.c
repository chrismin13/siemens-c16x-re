// lib_pt1_hl32 @ 0a43d6  (42 bytes)

/* PT1 with 32-bit state: state=R13:R12 (hi=s16 value, lo=fraction), x=R14, k=R15: state +=
   (x-hi)*k; x==hi -> lo=0x8000; returns R5:R4 */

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
0a43d6  mov r4,r12
0a43d8  mov r5,r13
0a43da  sub r14,r13
0a43dc  jmpr cc_SLE,0x0a43ea
0a43de  mulu r15,r14
0a43e0  add r4,0xfe0e
0a43e4  addc r5,0xfe0c
0a43e8  rets
0a43ea  LAB_0a43ea: jmpr cc_EQ,0x0a43fa
0a43ec  neg r14
0a43ee  mulu r15,r14
0a43f0  sub r4,0xfe0e
0a43f4  subc r5,0xfe0c
0a43f8  rets
0a43fa  LAB_0a43fa: mov r4,#0x8000
0a43fe  rets
*/
