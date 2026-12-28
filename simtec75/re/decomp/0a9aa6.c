// ccp_far_to_near @ 0a9aa6  (66 bytes)

/* convert a 24-bit address to a 16-bit DPP0-3 near address (0 if no DPP maps that page), used by
   WRITE_DAQ */

ushort ccp_far_to_near(ushort param_1,short param_2)

{
  ushort uVar1;
  
  uVar1 = param_2 << 2 | param_1 >> 0xe;
  param_1 = param_1 & 0x3fff;
  if (uVar1 != DPP0) {
    if (uVar1 == DPP1) {
      param_1 = param_1 | 0x4000;
    }
    else if (uVar1 == DPP2) {
      param_1 = param_1 | 0x8000;
    }
    else if (uVar1 == DPP3) {
      param_1 = param_1 | 0xc000;
    }
    else {
      param_1 = 0;
    }
  }
  return param_1;
}


/* ---- disassembly ----
0a9aa6  mov [-r0],r13
0a9aa8  mov [-r0],r12
0a9aaa  shl r13,#0x2
0a9aac  mov r14,r12
0a9aae  and r14,#0xc000
0a9ab2  rol r14,#0x2
0a9ab4  or r13,r14
0a9ab6  and r12,#0x3fff
0a9aba  cmp r13,0xfe00
0a9abe  jmpr cc_EQ,0x0a9ae2
0a9ac0  cmp r13,0xfe02
0a9ac4  jmpr cc_EQ,0x0a9adc
0a9ac6  cmp r13,0xfe04
0a9aca  jmpr cc_EQ,0x0a9ad8
0a9acc  cmp r13,0xfe06
0a9ad0  jmpr cc_NE,0x0a9ae0
0a9ad2  or r12,#0xc000
0a9ad6  jmpr cc_UC,0x0a9ae2
0a9ad8  LAB_0a9ad8: bset r12.0xf
0a9ada  jmpr cc_UC,0x0a9ae2
0a9adc  LAB_0a9adc: bset r12.0xe
0a9ade  jmpr cc_UC,0x0a9ae2
0a9ae0  LAB_0a9ae0: mov r12,#0x0
0a9ae2  LAB_0a9ae2: mov r4,r12
0a9ae4  add r0,#0x4
0a9ae6  rets
*/
