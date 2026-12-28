// lib_mul_q15_sat @ 0a48fa  (52 bytes)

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
0a48fa  mul r12,r13
0a48fc  jmpr cc_N,0x0a4916
0a48fe  mov r4,0xfe0c
0a4902  shl r4,#0x1
0a4904  jmpr cc_N,0x0a4910
0a4906  mov r5,0xfe0e
0a490a  bmov r4.0x0,r5.0xf
0a490e  rets
0a4910  LAB_0a4910: mov r4,#0x7fff
0a4914  rets
0a4916  LAB_0a4916: mov r4,0xfe0c
0a491a  shl r4,#0x1
0a491c  mov r5,0xfe0e
0a4920  bmov r4.0x0,r5.0xf
0a4924  and r5,#0x7fff
0a4928  jmpr cc_EQ,0x0a492c
0a492a  add r4,#0x1
0a492c  LAB_0a492c: rets
*/
