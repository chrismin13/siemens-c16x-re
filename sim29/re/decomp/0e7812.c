// sys_wdm_err_count @ 0e7812  (50 bytes)

/* Increments error counter byte [R12] by R13 toward threshold R14; at threshold calls
   sys_wdm_fault_reset 0e7796 with fault code R15 */

void sys_wdm_err_count(ushort param_1,undefined2 param_2,byte param_3,undefined1 param_4)

{
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) < param_3) {
    *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) + (char)param_2;
  }
  if (param_3 <= *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000)) {
    sys_wdm_fault_reset(param_4,param_2);
  }
  return;
}


/* ---- disassembly ----
0e7812  mov [-r0],r15
0e7814  mov [-r0],r13
0e7816  mov [-r0],r9
0e7818  mov [-r0],r6
0e781a  mov r6,r14
0e781c  mov r9,r12
0e781e  movb RL4,[r9]
0e7820  cmpb RL4,RL6
0e7822  jmpr cc_NC,0x0e782c
0e7824  mov r4,r13
0e7826  movb RL5,[r9]
0e7828  addb RL5,RL4
0e782a  movb [r9],RL5
0e782c  LAB_0e782c: movb RL4,[r9]
0e782e  cmpb RL4,RL6
0e7830  jmpr cc_C,0x0e783c
0e7832  movb RL4,[r0+#0x6]
0e7836  movbz r12,RL4
0e7838  calls 0x0e7796
0e783c  LAB_0e783c: mov r6,[r0+]
0e783e  mov r9,[r0+]
0e7840  add r0,#0x4
0e7842  rets
*/
