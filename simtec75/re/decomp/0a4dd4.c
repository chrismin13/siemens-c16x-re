// lib_shl_sat_u16 @ 0a4dd4  (24 bytes)

/* u16 x << n (n=RL13), clamp 0xFFFF */

short lib_shl_sat_u16(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = -(param_2 & 0xff);
  if ((sVar1 != 0) && (param_1 >> sVar1 != 0)) {
    return -1;
  }
  return param_1 << (param_2 & 0xff);
}


/* ---- disassembly ----
0a4dd4  mov r4,r13
0a4dd6  movbz r13,RL4
0a4dd8  mov r4,r12
0a4dda  shl r4,r13
0a4ddc  neg r13
0a4dde  jmpr cc_EQ,0x0a4de4
0a4de0  shr r12,r13
0a4de2  jmpr cc_NE,0x0a4de6
0a4de4  LAB_0a4de4: rets
0a4de6  LAB_0a4de6: mov r4,#0xffff
0a4dea  rets
*/
