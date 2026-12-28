// lib_mul_s8_u8_shr8 @ 0a4884  (32 bytes)

/* s8 a * u8 b >> 8 toward zero -> s8 */

char lib_mul_s8_u8_shr8(char param_1)

{
  if (((short)param_1 & 0x80U) == 0) {
    return DAT_00fe0f;
  }
  return -DAT_00fe0f;
}


/* ---- disassembly ----
0a4884  mov r4,r12
0a4886  movbs r12,RL4
0a4888  mov r4,r13
0a488a  movbz r13,RL4
0a488c  jnb r12.0x7,0x0a489c
0a4890  neg r12
0a4892  mulu r12,r13
0a4894  movb RL4,0xfe0f
0a4898  negb RL4
0a489a  rets
0a489c  LAB_0a489c: mulu r12,r13
0a489e  movb RL4,0xfe0f
0a48a2  rets
*/
