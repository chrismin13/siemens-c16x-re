// lib_mul_q14_sat @ 098b44  (34 bytes)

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
098b44  mov r5,#0x4000
098b48  mul r12,r13
098b4a  divl r5
098b4c  jmpr cc_V,0x098b54
098b4e  mov r4,0xfe0e
098b52  rets
098b54  LAB_098b54: bcmp r12.0xf,r13.0xf
098b58  jmpr cc_N,0x098b60
098b5a  mov r4,#0x7fff
098b5e  rets
098b60  LAB_098b60: mov r4,#0x8000
098b64  rets
*/
