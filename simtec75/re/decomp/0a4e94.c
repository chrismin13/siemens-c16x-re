// lib_sub_sat_u8 @ 0a4e94  (20 bytes)

/* u8 a - u8 b, clamp 0 */

char lib_sub_sat_u8(byte param_1,byte param_2)

{
  if (param_1 < param_2) {
    return '\0';
  }
  return param_1 - param_2;
}


/* ---- disassembly ----
0a4e94  mov r4,r12
0a4e96  movbz r12,RL4
0a4e98  mov r4,r13
0a4e9a  movbz r13,RL4
0a4e9c  sub r12,r13
0a4e9e  jmpr cc_C,0x0a4ea4
0a4ea0  mov r4,r12
0a4ea2  rets
0a4ea4  LAB_0a4ea4: movb RL4,#0x0
0a4ea6  rets
*/
