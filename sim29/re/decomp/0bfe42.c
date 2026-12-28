// FUN_0bfe42 @ 0bfe42  (32 bytes)

void FUN_0bfe42(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    *(undefined1 *)(uint3)((short)&DAT_00e22a + uVar1) = 0xc;
    *(undefined1 *)(uint3)((short)&DAT_00e22e + uVar1) = 0xc;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  FUN_0e68b6(0xc,0xc);
  return;
}


/* ---- disassembly ----
0bfe42  mov [-r0],r9
0bfe44  mov r9,#0x0
0bfe46  LAB_0bfe46: movb RL4,#0xc
0bfe48  movb [r9+#0xe22a],RL4
0bfe4c  movb [r9+#0xe22e],RL4
0bfe50  add r9,#0x1
0bfe52  cmp r9,#0x4
0bfe54  jmpr cc_C,0x0bfe46
0bfe56  mov r12,#0xc
0bfe58  mov r13,#0xc
0bfe5a  calls 0x0e68b6
0bfe5e  mov r9,[r0+]
0bfe60  rets
*/
