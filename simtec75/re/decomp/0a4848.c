// lib_max_s16 @ 0a4848  (12 bytes)

/* signed max(a,b) */

short lib_max_s16(short param_1,short param_2)

{
  if (param_1 <= param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
0a4848  cmp r12,r13
0a484a  jmpr cc_SLE,0x0a4850
0a484c  mov r4,r12
0a484e  rets
0a4850  LAB_0a4850: mov r4,r13
0a4852  rets
*/
