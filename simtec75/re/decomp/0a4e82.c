// lib_absdiff_u8 @ 0a4e82  (18 bytes)

/* abs(u8 a - u8 b) -> u8 */

short lib_absdiff_u8(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = (param_1 & 0xff) - (param_2 & 0xff);
  if (sVar1 < 0) {
    sVar1 = -sVar1;
  }
  return sVar1;
}


/* ---- disassembly ----
0a4e82  mov r4,r12
0a4e84  movbz r12,RL4
0a4e86  mov r4,r13
0a4e88  movbz r13,RL4
0a4e8a  sub r12,r13
0a4e8c  jmpr cc_NN,0x0a4e90
0a4e8e  neg r12
0a4e90  LAB_0a4e90: mov r4,r12
0a4e92  rets
*/
