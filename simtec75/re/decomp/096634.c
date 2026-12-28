// sys_time32_read @ 096634  (52 bytes)

/* read 32-bit timestamp: T1 low word + overflow count F956 (overflow pending corrected via
   T1IC.IR); writes to [R12]=T1, [R12+2]=high */

void sys_time32_read(ushort param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = T1;
  sVar2 = v_t1_ovf;
  if (T1 < 0) {
    if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
      sVar2 = v_t1_ovf + -1;
    }
  }
  else {
    __atomic(2);
    if ((T1IC & 0x80) != 0) {
      sVar2 = v_t1_ovf + 1;
    }
  }
  *(short *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) = sVar2;
  *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) = sVar1;
  return;
}


/* ---- disassembly ----
096634  mov r4,0xfe52
096638  jmpr cc_N,0x096648
09663a  atomic #0x2
09663c  mov r5,0xf956
096640  jnb 0xff9e.0x7,0x096660
096644  add r5,#0x1
096646  jmpr cc_UC,0x096660
096648  LAB_096648: mov r5,0xf956
09664c  cmp 0xff1e,0xfe52
096650  jmpr cc_NN,0x096660
096652  atomic #0x2
096654  jnb 0xff9e.0x7,0x09665a
096658  jmpr cc_UC,0x096660
09665a  LAB_09665a: mov r5,0xf956
09665e  sub r5,#0x1
096660  LAB_096660: mov [r12+#0x2],r5
096664  mov [r12],r4
096666  rets
*/
