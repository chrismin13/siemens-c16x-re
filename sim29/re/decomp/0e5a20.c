// FUN_0e5a20 @ 0e5a20  (32 bytes)

ushort FUN_0e5a20(short param_1)

{
  ushort uVar1;
  
  uVar1 = C1CSR;
  if ((uVar1 & 0x8000) == 0) {
    *(undefined1 *)(uint3)(param_1 + 2) = 1;
  }
  else {
    *(undefined1 *)(uint3)(param_1 + 2) = 3;
  }
  return uVar1 & 0x8000;
}


/* ---- disassembly ----
0e5a20  mov r13,#0xef00
0e5a24  mov r4,[r13]
0e5a26  and r4,#0x8000
0e5a2a  cmp r4,#0x0
0e5a2c  jmpr cc_EQ,0x0e5a36
0e5a2e  movb RL4,#0x3
0e5a30  movb [r12+#0x2],RL4
0e5a34  jmpr cc_UC,0x0e5a3c
0e5a36  LAB_0e5a36: movb RL4,#0x1
0e5a38  movb [r12+#0x2],RL4
0e5a3c  LAB_0e5a3c: movb RL4,#0x0
0e5a3e  rets
*/
