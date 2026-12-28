// lib_min_s16 @ 0a4830  (12 bytes)

/* signed min(a,b) */

short lib_min_s16(short param_1,short param_2)

{
  if (param_1 <= param_2) {
    return param_1;
  }
  return param_2;
}


/* ---- disassembly ----
0a4830  cmp r12,r13
0a4832  jmpr cc_SLE,0x0a4838
0a4834  mov r4,r13
0a4836  rets
0a4838  LAB_0a4838: mov r4,r12
0a483a  rets
*/
