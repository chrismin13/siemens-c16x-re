// FUN_0bfb22 @ 0bfb22  (16 bytes)

void FUN_0bfb22(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    *(undefined1 *)(uint3)((short)&DAT_00e794 + uVar1) = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}


/* ---- disassembly ----
0bfb22  mov r12,#0x0
0bfb24  LAB_0bfb24: movb RL4,#0x0
0bfb26  movb [r12+#0xe794],RL4
0bfb2a  add r12,#0x1
0bfb2c  cmp r12,#0x4
0bfb2e  jmpr cc_C,0x0bfb24
0bfb30  rets
*/
