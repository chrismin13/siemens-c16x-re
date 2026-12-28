// lib_bitset_u32 @ 0ae07a  (24 bytes)

/* u32 (R13:R12) with bit n (R14, 0..31) set -> R5:R4 */

undefined4 lib_bitset_u32(ushort param_1,ushort param_2,ushort param_3)

{
  if (0xf < param_3) {
    return CONCAT22(param_2 | 1 << param_3,param_1);
  }
  return CONCAT22(param_2,param_1 | 1 << param_3);
}


/* ---- disassembly ----
0ae07a  mov r5,r13
0ae07c  mov r4,r12
0ae07e  mov r12,#0x1
0ae080  cmp r14,#0xf
0ae084  jmpr cc_UGT,0x0ae08c
0ae086  shl r12,r14
0ae088  or r4,r12
0ae08a  rets
0ae08c  LAB_0ae08c: shl r12,r14
0ae08e  or r5,r12
0ae090  rets
*/
