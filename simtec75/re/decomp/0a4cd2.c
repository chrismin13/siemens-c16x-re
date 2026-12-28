// lib_shr_u32_to_u16_sat @ 0a4cd2  (38 bytes)

/* u32 (R13:R12) >> (n & 15) -> u16, clamp 0xFFFF */

uint lib_shr_u32_to_u16_sat(ushort param_1,ushort param_2,ushort param_3)

{
  ushort in_r5;
  
  param_3 = param_3 & 0xf;
  if (param_3 == 0) {
    if (param_2 == 0) {
      return CONCAT22(in_r5,param_1);
    }
  }
  else {
    in_r5 = param_2 >> param_3;
    if (in_r5 == 0) {
      return (uint)(param_1 >> param_3 | param_2 << -param_3);
    }
  }
  return CONCAT22(in_r5,0xffff);
}


/* ---- disassembly ----
0a4cd2  and r14,#0xf
0a4cd6  jmpr cc_EQ,0x0a4cf0
0a4cd8  mov r5,r13
0a4cda  shr r5,r14
0a4cdc  jmpr cc_NE,0x0a4cea
0a4cde  mov r4,r12
0a4ce0  shr r4,r14
0a4ce2  neg r14
0a4ce4  shl r13,r14
0a4ce6  or r4,r13
0a4ce8  rets
0a4cea  LAB_0a4cea: mov r4,#0xffff
0a4cee  rets
0a4cf0  LAB_0a4cf0: or r13,r13
0a4cf2  jmpr cc_NE,0x0a4cea
0a4cf4  mov r4,r12
0a4cf6  rets
*/
