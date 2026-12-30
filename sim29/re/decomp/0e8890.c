// sys_time32_read @ 0e8890  (52 bytes)

/* Reads atomic 32-bit timestamp (T1 + overflow counter v_t1_ovf 0xF7C6 with T1IC.IR correction)
   into [R12..R12+3] (exact 1.0000 match to S75 096634) */

void sys_time32_read(ushort param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  short sVar4;
  
  sVar1 = T1;
  if (sVar1 < 0) {
    sVar4 = v_sys_t1_ovf;
    sVar2 = T1;
    if (-1 - sVar2 < 0) {
      __atomic(2);
      uVar3 = T1IC;
      if ((uVar3 & 0x80) == 0) {
        sVar4 = v_sys_t1_ovf;
        sVar4 = sVar4 + -1;
      }
    }
  }
  else {
    __atomic(2);
    sVar4 = v_sys_t1_ovf;
    uVar3 = T1IC;
    if ((uVar3 & 0x80) != 0) {
      sVar4 = sVar4 + 1;
    }
  }
  *(short *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = sVar4;
  *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) = sVar1;
  return;
}


/* ---- disassembly ----
0e8890  mov r4,0xfe52
0e8894  jmpr cc_N,0x0e88a4
0e8896  atomic #0x2
0e8898  mov r5,0xf7c6
0e889c  jnb 0xff9e.0x7,0x0e88bc
0e88a0  add r5,#0x1
0e88a2  jmpr cc_UC,0x0e88bc
0e88a4  LAB_0e88a4: mov r5,0xf7c6
0e88a8  cmp 0xff1e,0xfe52
0e88ac  jmpr cc_NN,0x0e88bc
0e88ae  atomic #0x2
0e88b0  jnb 0xff9e.0x7,0x0e88b6
0e88b4  jmpr cc_UC,0x0e88bc
0e88b6  LAB_0e88b6: mov r5,0xf7c6
0e88ba  sub r5,#0x1
0e88bc  LAB_0e88bc: mov [r12+#0x2],r5
0e88c0  mov [r12],r4
0e88c2  rets
*/
