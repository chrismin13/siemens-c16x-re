// sys_wdm_errcnt_inc @ 09a3a6  (32 bytes)

/* error counter [R12] += R13 while < R14; at the limit sys_wdm_error_reset(R15) */

void sys_wdm_errcnt_inc(ushort param_1,char param_2,byte param_3,undefined1 param_4)

{
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) < param_3) {
    *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) + param_2;
  }
  if (param_3 <= *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000)) {
    sys_wdm_error_reset(param_4);
  }
  return;
}


/* ---- disassembly ----
09a3a6  mov r1,r14
09a3a8  movb RL2,[r12]
09a3aa  cmpb RL2,RL1
09a3ac  jmpr cc_NC,0x09a3b6
09a3ae  mov r2,r13
09a3b0  movb RL3,[r12]
09a3b2  addb RL3,RL2
09a3b4  movb [r12],RL3
09a3b6  LAB_09a3b6: movb RL2,[r12]
09a3b8  cmpb RL2,RL1
09a3ba  jmpr cc_C,0x09a3c4
09a3bc  mov r1,r15
09a3be  movbz r12,RL1
09a3c0  calls 0x09a2fa
09a3c4  LAB_09a3c4: rets
*/
