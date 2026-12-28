// FUN_09f31c @ 09f31c  (46 bytes)

undefined1 FUN_09f31c(undefined1 param_1,undefined1 param_2,undefined2 param_3,undefined2 param_4)

{
  undefined1 uVar1;
  
  uVar1 = FUN_09fc80(param_1,param_2,param_3,param_4);
  return uVar1;
}


/* ---- disassembly ----
09f31c  mov [-r0],r15
09f31e  mov [-r0],r14
09f320  mov [-r0],r13
09f322  mov [-r0],r12
09f324  mov [-r0],r6
09f326  movb RL4,[r0+#0x2]
09f32a  movbz r12,RL4
09f32c  movb RL5,[r0+#0x4]
09f330  movbz r13,RL5
09f332  mov r14,[r0+#0x6]
09f336  mov r15,[r0+#0x8]
09f33a  calls 0x09fc80
09f33e  movb RL6,RL4
09f340  movb RL4,RL6
09f342  mov r6,[r0+]
09f344  add r0,#0x8
09f348  rets
*/
