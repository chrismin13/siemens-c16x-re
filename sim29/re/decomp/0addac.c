// FUN_0addac @ 0addac  (64 bytes)

void FUN_0addac(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  do {
    uVar1 = uVar2 * 10 + 0x631c;
    *(ushort *)(uint3)*(ushort *)(uint3)uVar1 = *(ushort *)(uint3)*(ushort *)(uint3)uVar1 & 0xffdf;
    *(ushort *)(uint3)*(ushort *)(uint3)uVar1 = *(ushort *)(uint3)*(ushort *)(uint3)uVar1 & 0xfbff;
    *(ushort *)(uint3)*(ushort *)(uint3)uVar1 = *(ushort *)(uint3)*(ushort *)(uint3)uVar1 & 0xfdff;
    *(undefined1 *)(uint3)(*(short *)(uint3)uVar1 + 2) = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x7f);
  return;
}


/* ---- disassembly ----
0addac  mov r12,#0x0
0addae  LAB_0addae: mov r13,#0x631c
0addb2  mov r4,r12
0addb4  shl r4,#0x2
0addb6  add r4,r12
0addb8  shl r4,#0x1
0addba  add r13,r4
0addbc  mov r4,[r13]
0addbe  mov r5,[r4]
0addc0  and r5,#0xffdf
0addc4  mov [r4],r5
0addc6  mov r4,[r13]
0addc8  mov r5,[r4]
0addca  and r5,#0xfbff
0addce  mov [r4],r5
0addd0  mov r4,[r13]
0addd2  mov r5,[r4]
0addd4  and r5,#0xfdff
0addd8  mov [r4],r5
0addda  movb RL4,#0x0
0adddc  mov r5,[r13]
0addde  movb [r5+#0x2],RL4
0adde2  add r12,#0x1
0adde4  cmp r12,#0x7f
0adde8  jmpr cc_C,0x0addae
0addea  rets
*/
