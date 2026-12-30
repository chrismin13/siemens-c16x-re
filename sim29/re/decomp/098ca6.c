// lib_mul_q15_sat @ 098ca6  (52 bytes)

/* s16 a * s16 b >> 15 toward zero (Q15), clamp 0x7FFF */

uint lib_mul_q15_sat(short param_1,short param_2)

{
  ushort uVar1;
  short sVar3;
  ushort uVar4;
  undefined2 in_r5;
  uint uVar2;
  
  uVar2 = (int)param_1 * (int)param_2;
  uVar1 = (ushort)uVar2;
  sVar3 = (short)(uVar2 >> 0x10);
  if ((int)uVar2 < 0) {
    uVar4 = sVar3 << 1 | uVar1 >> 0xf;
    if ((uVar2 & 0x7fff) != 0) {
      uVar4 = uVar4 + 1;
    }
    return CONCAT22(uVar1,uVar4) & 0x7fffffff;
  }
  uVar4 = sVar3 << 1;
  if (-1 < (short)uVar4) {
    return CONCAT22(uVar1,uVar4 | uVar1 >> 0xf);
  }
  return CONCAT22(in_r5,0x7fff);
}


/* ---- disassembly ----
098ca6  mul r12,r13
098ca8  jmpr cc_N,0x098cc2
098caa  mov r4,0xfe0c
098cae  shl r4,#0x1
098cb0  jmpr cc_N,0x098cbc
098cb2  mov r5,0xfe0e
098cb6  bmov r4.0x0,r5.0xf
098cba  rets
098cbc  LAB_098cbc: mov r4,#0x7fff
098cc0  rets
098cc2  LAB_098cc2: mov r4,0xfe0c
098cc6  shl r4,#0x1
098cc8  mov r5,0xfe0e
098ccc  bmov r4.0x0,r5.0xf
098cd0  and r5,#0x7fff
098cd4  jmpr cc_EQ,0x098cd8
098cd6  add r4,#0x1
098cd8  LAB_098cd8: rets
*/
