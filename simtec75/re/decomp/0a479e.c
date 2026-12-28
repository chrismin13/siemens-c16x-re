// lib_ratelim_dn_u16 @ 0a479e  (20 bytes)

/* u16 max(target R12, prev R13 - step R14): limits falling rate only */

ushort lib_ratelim_dn_u16(ushort param_1,ushort param_2,ushort param_3)

{
  if ((param_1 < param_2) && (param_3 < param_2 - param_1)) {
    return param_2 - param_3;
  }
  return param_1;
}


/* ---- disassembly ----
0a479e  cmp r13,r12
0a47a0  jmpr cc_UGT,0x0a47a6
0a47a2  LAB_0a47a2: mov r4,r12
0a47a4  rets
0a47a6  LAB_0a47a6: mov r4,r13
0a47a8  sub r13,r12
0a47aa  cmp r13,r14
0a47ac  jmpr cc_ULE,0x0a47a2
0a47ae  sub r4,r14
0a47b0  rets
*/
