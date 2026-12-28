// nvm_is_erased @ 0e05bc  (36 bytes)

/* return 0 if the R14 bytes at page R13 : R12 are all 0xFFFF, else the number of bytes left when
   the first non-0xFFFF word was found (0x0e05c0). Helper of nvm_sector_scan (0e0600) and
   nvm_sector_mark_erased (0e09d0) */

short nvm_is_erased(ushort param_1,ushort param_2,short param_3)

{
  short sVar1;
  
  sVar1 = *(short *)((uint3)param_1 + (uint3)param_2 * 0x4000);
  for (; (sVar1 == -1 && (param_3 != 0)); param_3 = param_3 + -2) {
    param_1 = param_1 + 2;
    sVar1 = *(short *)((uint3)param_1 + (uint3)param_2 * 0x4000);
  }
  return param_3;
}


/* ---- disassembly ----
0e05bc  extp r13, #0x1
0e05be  mov r15,[r12]
0e05c0  cmp r15,#0xffff
0e05c4  jmpr cc_NE,0x0e05dc
0e05c6  cmp r14,#0x0
0e05c8  jmpr cc_EQ,0x0e05dc
0e05ca  LAB_0e05ca: add r12,#0x2
0e05cc  sub r14,#0x2
0e05ce  extp r13, #0x1
0e05d0  mov r15,[r12]
0e05d2  cmp r15,#0xffff
0e05d6  jmpr cc_NE,0x0e05dc
0e05d8  cmp r14,#0x0
0e05da  jmpr cc_NE,0x0e05ca
0e05dc  LAB_0e05dc: mov r4,r14
0e05de  rets
*/
