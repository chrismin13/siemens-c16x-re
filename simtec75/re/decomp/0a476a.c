// lib_clamp_u8 @ 0a476a  (32 bytes)

/* clamp u8 x to [lo, hi]; hi tested first */

byte lib_clamp_u8(byte param_1,byte param_2,byte param_3)

{
  if (param_3 <= param_1) {
    return param_3;
  }
  if (param_1 < param_2) {
    return param_2;
  }
  return param_1;
}


/* ---- disassembly ----
0a476a  mov r4,r12
0a476c  movbz r12,RL4
0a476e  mov r4,r13
0a4770  movbz r13,RL4
0a4772  mov r4,r14
0a4774  movbz r14,RL4
0a4776  cmp r12,r14
0a4778  jmpr cc_NC,0x0a4782
0a477a  cmp r12,r13
0a477c  jmpr cc_C,0x0a4786
0a477e  mov r4,r12
0a4780  rets
0a4782  LAB_0a4782: mov r4,r14
0a4784  rets
0a4786  LAB_0a4786: mov r4,r13
0a4788  rets
*/
