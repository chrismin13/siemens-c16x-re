// misf_muldiv_s16 @ 0cad2a  (10 bytes)

/* helper called by misf_wheel_adapt_update: signed (R12 * R13) / R14 */

undefined2 misf_muldiv_s16(short param_1,short param_2,short param_3)

{
  return (short)(((int)param_1 * (int)param_2) / (int)param_3);
}


/* ---- disassembly ----
0cad2a  mul r12,r13
0cad2c  divl r14
0cad2e  mov r4,0xfe0e
0cad32  rets
*/
