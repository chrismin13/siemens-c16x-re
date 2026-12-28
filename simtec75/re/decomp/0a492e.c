// lib_mul_q14_sat @ 0a492e  (34 bytes)

/* s16 a * s16 b / 16384 toward zero (Q14), saturated */

short lib_mul_q14_sat(short param_1,short param_2)

{
  short sVar1;
  int iVar2;
  
  iVar2 = ((int)param_1 * (int)param_2) / 0x4000;
  sVar1 = (short)iVar2;
  if (iVar2 == sVar1) {
    return sVar1;
  }
  if ((bool)((byte)((byte)((ushort)param_1 >> 8) ^ (byte)((ushort)param_2 >> 8)) >> 7)) {
    return -0x8000;
  }
  return 0x7fff;
}


/* ---- disassembly ----
0a492e  mov r5,#0x4000
0a4932  mul r12,r13
0a4934  divl r5
0a4936  jmpr cc_V,0x0a493e
0a4938  mov r4,0xfe0e
0a493c  rets
0a493e  LAB_0a493e: bcmp r12.0xf,r13.0xf
0a4942  jmpr cc_N,0x0a494a
0a4944  mov r4,#0x7fff
0a4948  rets
0a494a  LAB_0a494a: mov r4,#0x8000
0a494e  rets
*/
